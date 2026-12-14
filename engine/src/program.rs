//! Semantics of the operations emitted by build.rs. The instruction graph
//! is immutable. No host code, executable decoder or DOS installation is used.
use super::*;

#[derive(Clone, Copy, Debug)]
#[allow(clippy::upper_case_acronyms)]
enum Op {
    ADC,
    ADD,
    AND,
    CALL,
    CALLBACK,
    CBW,
    CLC,
    CLD,
    CLI,
    CMP,
    CMPSW,
    COPY16,
    COPY8,
    COPYES,
    CWD,
    DEC,
    DISPATCH,
    DIV,
    FILL16,
    FILL8,
    IDIV,
    IMUL,
    IN,
    INC,
    INT,
    IRET,
    JA,
    JAE,
    JB,
    JBE,
    JCXZ,
    JE,
    JG,
    JGE,
    JL,
    JLE,
    JMP,
    JNE,
    JS,
    LDS,
    LEA,
    LES,
    LODSB,
    LODSW,
    LOOP,
    LOOPE,
    LOOPNE,
    MOV,
    MOVSB,
    MOVSW,
    MUL,
    NEG,
    NOT,
    OR,
    OUT,
    POP,
    POPF,
    PUSH,
    PUSHF,
    RCL,
    RCR,
    RET,
    ROL,
    ROR,
    SAR,
    SBB,
    SHL,
    SHR,
    STC,
    STD,
    STI,
    STOSB,
    STOSW,
    SUB,
    TEST,
    XCHG,
    XLAT,
    XOR,
}
#[derive(Clone, Copy)]
struct Arg(u16, u8, u8, u8);
#[derive(Clone, Copy)]
struct I(Op, bool, Arg, Arg);
include!(concat!(env!("OUT_DIR"), "/program.rs"));
pub(super) fn valid(pc: u16) -> bool {
    (pc as usize) < PROGRAM.len()
}

#[derive(Default, Copy, Clone, Serialize, Deserialize)]
pub(super) struct Flags {
    pub c: bool,
    z: bool,
    s: bool,
    o: bool,
    d: bool,
}
impl Flags {
    fn bits(self) -> u16 {
        self.c as u16
            | (self.z as u16) << 6
            | (self.s as u16) << 7
            | (self.d as u16) << 10
            | (self.o as u16) << 11
    }
    fn unpack(n: u16) -> Self {
        Self {
            c: n & 1 != 0,
            z: n & 64 != 0,
            s: n & 128 != 0,
            d: n & 1024 != 0,
            o: n & 2048 != 0,
        }
    }
    fn result(&mut self, v: u16, byte: bool) -> u16 {
        let v = if byte { v & 255 } else { v };
        self.z = v == 0;
        self.s = v & if byte { 128 } else { 32768 } != 0;
        v
    }
    fn arithmetic(&mut self, op: Op, x: u16, y: u16, byte: bool) -> u16 {
        let sign = if byte { 128 } else { 32768 };
        let carry = matches!(op, ADC | SBB) && self.c;
        let sub = matches!(op, SUB | SBB | CMP | NEG | DEC | CMPSW);
        let v = if sub {
            x.wrapping_sub(y).wrapping_sub(carry as u16)
        } else {
            x.wrapping_add(y).wrapping_add(carry as u16)
        };
        self.o = (x ^ v) & (if sub { x ^ y } else { !(x ^ y) }) & sign != 0;
        if !matches!(op, INC | DEC) {
            self.c = if sub {
                (x as u32) < y as u32 + carry as u32
            } else {
                x as u32 + y as u32 + carry as u32 >= 2 * sign as u32
            };
        }
        self.result(v, byte)
    }
    fn shift(&mut self, op: Op, mut x: u16, y: u16, byte: bool) -> u16 {
        let high = if byte { 128 } else { 32768 };
        for _ in 0..(y & 31) {
            let old = x;
            let c = self.c;
            if matches!(op, SHL | ROL | RCL) {
                self.c = x & high != 0;
                x = (x << 1)
                    | match op {
                        ROL => self.c as u16,
                        RCL => c as u16,
                        _ => 0,
                    };
                if byte {
                    x &= 255
                }
                self.o = (x & high != 0) ^ self.c;
            } else {
                self.c = x & 1 != 0;
                x = (x >> 1)
                    | match op {
                        ROR if self.c => high,
                        RCR if c => high,
                        SAR => old & high,
                        _ => 0,
                    };
                self.o = if matches!(op, ROR | RCR) {
                    (x ^ (x << 1)) & high != 0
                } else {
                    matches!(op, SHR) && old & high != 0
                };
            }
            if matches!(op, SHL | SHR | SAR) {
                self.result(x, byte);
            }
        }
        x
    }
}

impl State {
    #[inline]
    fn offset(&self, a: Arg) -> u16 {
        a.0.wrapping_add(self.r[a.1 as usize])
            .wrapping_add(self.r[a.2 as usize])
    }
    #[inline]
    fn addr(&self, a: Arg) -> usize {
        linear(self.r[a.3 as usize], self.offset(a))
    }
    #[inline]
    fn mem(&mut self, p: usize, byte: bool) -> u16 {
        let lo = self.read(p);
        if byte {
            lo as u16
        } else {
            u16::from_le_bytes([lo, self.read(p + 1)])
        }
    }
    #[inline]
    fn put(&mut self, p: usize, v: u16, byte: bool) {
        self.write(p, v as u8);
        if !byte {
            self.write(p + 1, (v >> 8) as u8)
        }
    }
    #[inline]
    fn get(&mut self, a: Arg, byte: bool) -> u16 {
        if a.3 != 0 {
            return self.mem(self.addr(a), byte);
        }
        let r = self.r[(a.1 & 15) as usize];
        let val = if a.1 == 0 {
            a.0
        } else if a.1 >= 32 {
            r >> 8
        } else {
            r
        };
        if byte || a.1 >= 16 {
            val & 255
        } else {
            val
        }
    }
    #[inline]
    fn set(&mut self, a: Arg, v: u16, byte: bool) {
        if a.3 != 0 {
            self.put(self.addr(a), v, byte);
            return;
        }
        let r = &mut self.r[(a.1 & 15) as usize];
        *r = match a.1 >> 4 {
            1 => (*r & 0xff00) | (v & 255),
            2 => (*r & 255) | (v << 8),
            _ => v,
        };
    }
    fn push(&mut self, v: u16) {
        self.r[SP] = self.r[SP].wrapping_sub(2);
        self.put(linear(self.r[SS], self.r[SP]), v, false)
    }
    fn pop(&mut self) -> u16 {
        let v = self.mem(linear(self.r[SS], self.r[SP]), false);
        self.r[SP] = self.r[SP].wrapping_add(2);
        v
    }
    fn string(&mut self, op: Op) {
        let byte = matches!(op, COPY8 | COPYES | FILL8 | MOVSB | STOSB | LODSB);
        let repeat = matches!(op, COPY8 | COPY16 | COPYES | FILL8 | FILL16);
        let n = if repeat {
            std::mem::take(&mut self.r[CX])
        } else {
            1
        };
        let delta: u16 = if byte { 1 } else { 2 };
        let delta = if self.flags.d {
            delta.wrapping_neg()
        } else {
            delta
        };
        let source = if matches!(op, COPYES) { ES } else { DS };
        for _ in 0..n {
            let fill = matches!(op, STOSB | STOSW | FILL8 | FILL16);
            let dst = linear(self.r[ES], self.r[DI]);
            let src = linear(self.r[source], self.r[SI]);
            let mut word = if fill {
                self.r[AX]
            } else {
                self.read(src) as u16
            };
            if !fill {
                self.r[SI] = self.r[SI].wrapping_add(delta)
            }
            if matches!(op, MOVSB | MOVSW | COPYES | COPY8 | COPY16) {
                // A VGA read latches all four planes for the following write.
                self.write(dst, word as u8);
                if !byte {
                    let hi = self.read(src + 1);
                    self.write(dst + 1, hi);
                }
            } else if fill {
                self.put(dst, word, byte)
            } else {
                if !byte {
                    word |= (self.read(src + 1) as u16) << 8
                }
                if matches!(op, CMPSW) {
                    let other = self.mem(dst, false);
                    self.flags.arithmetic(CMPSW, word, other, false);
                } else {
                    self.r[AX] = if byte {
                        self.r[AX] & 0xff00 | word
                    } else {
                        word
                    };
                    continue;
                }
            }
            self.r[DI] = self.r[DI].wrapping_add(delta)
        }
    }
}

impl Game {
    pub(super) fn advance_music(&mut self) {
        let s = &mut self.state;
        let saved = (s.pc, s.r, s.flags);
        s.push(u16::MAX);
        s.pc = ADVANCE_ADLIB_SONG;
        self.run(50_000);
        let s = &mut self.state;
        if s.pc != u16::MAX {
            self.error = Some("Music tick exceeded its budget".into())
        }
        (s.pc, s.r, s.flags) = saved;
    }
    fn call(&mut self, pc: u16) {
        match pc {
            // Replace hardware detection and DMA with Rust device services.
            DETECT_DSP_IRQ | RESTORE_DSP_IRQ => self.state.flags.c = false,
            PLAY_SAMPLE => self.play_sample(),
            WRITE_OPL => self.write_opl(),
            MEASURE_TIMER => self.state.r[BX] = 128,
            _ => {
                let s = &mut self.state;
                match pc {
                    RESET_OPL => s.sound.music = true,
                    PLAY_INTRO => s.stage = Stage::Intro,
                    LOAD_ROOM | COMPOSITE_PAGE => s.stage = Stage::Room,
                    _ => (),
                }
                s.push(s.pc);
                s.pc = pc;
            }
        }
    }
    pub(super) fn run(&mut self, budget: usize) {
        for _ in 0..budget {
            let s = &mut self.state;
            if s.pc == u16::MAX || s.stage == Stage::Ended || self.error.is_some() {
                return;
            }
            match s.pc {
                LOC_E4A3 => s.naming = true,
                LOC_E74B => s.naming = false,
                LOC_051E => s.stage = Stage::Logo,
                LOC_061D => {
                    s.stage = Stage::Title;
                    if s.ram[DATA + 0x988c] == 255 && s.buttons == 0 {
                        return;
                    }
                }
                LOC_EB33 if s.ram[CODE + 0x275] < 5 => return,
                _ => (),
            }
            let Some(&I(op, byte, a, b)) = PROGRAM.get(s.pc as usize) else {
                self.error = Some(format!("Invalid game step {}", s.pc));
                return;
            };
            s.pc += 1;
            match op {
                MOV => {
                    let v = s.get(b, byte);
                    s.set(a, v, byte)
                }
                XCHG => {
                    let x = s.get(a, byte);
                    let y = s.get(b, byte);
                    s.set(a, y, byte);
                    s.set(b, x, byte)
                }
                LEA => s.set(a, s.offset(b), false),
                LDS | LES => {
                    let addr = s.addr(b);
                    let v = s.mem(addr, false);
                    s.set(a, v, false);
                    s.r[if matches!(op, LDS) { DS } else { ES }] = s.mem(addr + 2, false)
                }
                XLAT => {
                    let p = linear(s.r[DS], s.r[BX].wrapping_add(s.r[AX] & 255));
                    s.r[AX] = s.r[AX] & 0xff00 | s.read(p) as u16
                }
                CBW => s.r[AX] = s.r[AX] as i8 as i16 as u16,
                CWD => s.r[DX] = ((s.r[AX] as i16) >> 15) as u16,
                ADD | ADC | SBB | SUB | INC | DEC | CMP | NEG => {
                    let val = s.get(a, byte);
                    let (x, y) = match op {
                        INC | DEC => (val, 1),
                        NEG => (0, val),
                        _ => (val, s.get(b, byte)),
                    };
                    let v = s.flags.arithmetic(op, x, y, byte);
                    if !matches!(op, CMP) {
                        s.set(a, v, byte)
                    }
                }
                AND | OR | XOR | TEST => {
                    let x = s.get(a, byte);
                    let y = s.get(b, byte);
                    let v = match op {
                        OR => x | y,
                        XOR => x ^ y,
                        _ => x & y,
                    };
                    s.flags.c = false;
                    s.flags.o = false;
                    s.flags.result(v, byte);
                    if !matches!(op, TEST) {
                        s.set(a, v, byte)
                    }
                }
                NOT => {
                    let v = s.get(a, byte);
                    s.set(a, !v, byte)
                }
                RCR | RCL | ROL | ROR | SHL | SHR | SAR => {
                    let x = s.get(a, byte);
                    let y = s.get(b, byte);
                    let v = s.flags.shift(op, x, y, byte);
                    s.set(a, v, byte)
                }
                MUL | IMUL => {
                    let x = s.get(a, byte);
                    let p = if byte {
                        (s.r[AX] & 255) as u32 * x as u32
                    } else if matches!(op, MUL) {
                        s.r[AX] as u32 * x as u32
                    } else {
                        (s.r[AX] as i16 as i32 * x as i16 as i32) as u32
                    };
                    s.r[AX] = p as u16;
                    if !byte {
                        s.r[DX] = (p >> 16) as u16
                    }
                    s.flags.c = if byte {
                        p > 255
                    } else if matches!(op, MUL) {
                        p > 65535
                    } else {
                        p as i32 != p as i16 as i32
                    };
                    s.flags.o = s.flags.c;
                }
                DIV | IDIV => {
                    let d = s.get(a, byte);
                    if d == 0 {
                        self.error = Some(format!("Zero divisor at game step {}", s.pc - 1));
                        return;
                    }
                    let n = (s.r[DX] as u32) << 16 | s.r[AX] as u32;
                    if byte {
                        let x = s.r[AX];
                        s.r[AX] = (x / d) & 255 | (x % d) << 8
                    } else if matches!(op, IDIV) {
                        let d = d as i16 as i64;
                        let n = n as i32 as i64;
                        s.r[AX] = (n / d) as u16;
                        s.r[DX] = (n % d) as u16
                    } else {
                        s.r[AX] = (n / d as u32) as u16;
                        s.r[DX] = (n % d as u32) as u16
                    }
                }
                PUSH => {
                    let v = s.get(a, false);
                    s.push(v)
                }
                POP => {
                    let v = s.pop();
                    s.set(a, v, false)
                }
                PUSHF => s.push(s.flags.bits()),
                POPF => s.flags = Flags::unpack(s.pop()),
                CLC | STC => s.flags.c = matches!(op, STC),
                CLD | STD => s.flags.d = matches!(op, STD),
                CLI | STI => (),
                MOVSB | MOVSW | LODSB | LODSW | STOSB | STOSW | CMPSW | COPY8 | COPY16 | COPYES
                | FILL8 | FILL16 => s.string(op),
                CALL => self.call(a.0),
                CALLBACK | DISPATCH => {
                    let target = s.get(a, false);
                    let Some(pc) = resolve(target) else {
                        self.error = Some(format!("Unknown dispatch {target:04X} at {}", s.pc - 1));
                        return;
                    };
                    if matches!(op, CALLBACK) {
                        self.call(pc)
                    } else {
                        s.pc = pc
                    }
                }
                RET | IRET => s.pc = s.pop(),
                JMP => s.pc = a.0,
                LOOP | LOOPE | LOOPNE => {
                    s.r[CX] = s.r[CX].wrapping_sub(1);
                    if s.r[CX] != 0
                        && match op {
                            LOOPE => s.flags.z,
                            LOOPNE => !s.flags.z,
                            _ => true,
                        }
                    {
                        s.pc = a.0
                    }
                }
                JA | JAE | JB | JBE | JCXZ | JE | JG | JGE | JL | JLE | JNE | JS => {
                    let f = s.flags;
                    if match op {
                        JA => !f.c && !f.z,
                        JAE => !f.c,
                        JB => f.c,
                        JBE => f.c || f.z,
                        JE => f.z,
                        JNE => !f.z,
                        JCXZ => s.r[CX] == 0,
                        JG => !f.z && f.s == f.o,
                        JGE => f.s == f.o,
                        JL => f.s != f.o,
                        JLE => f.z || f.s != f.o,
                        JS => f.s,
                        _ => unreachable!(),
                    } {
                        s.pc = a.0
                    }
                }
                INT => self.interrupt(a.0),
                IN => {
                    let port = s.get(b, false);
                    let v = if port == 0x3da {
                        if self.retrace >= 3 {
                            s.pc -= 1;
                            return;
                        }
                        self.retrace += 1;
                        if self.retrace == 2 {
                            8
                        } else {
                            0
                        }
                    } else {
                        s.video.port(port)
                    };
                    s.set(a, v as u16, true);
                }
                OUT => {
                    let port = s.get(a, false);
                    let v = s.get(b, byte);
                    s.video.out(port, v as u8);
                    if !byte {
                        s.video.out(port.wrapping_add(1), (v >> 8) as u8)
                    }
                }
            }
        }
    }
}
