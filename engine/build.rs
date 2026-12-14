//! Lower the verified CURSE assembly into a closed game program. Code references
//! become statement indices. Original offsets remain only for data and callbacks.
//! Neither TASM nor CURSE.EXE is needed to compile the player.
use serde_json::Value;
use std::{collections::BTreeMap, env, fmt::Write, fs, path::Path};

type Symbols = BTreeMap<String, u16>;
const REG: [&str; 13] = [
    "", "ax", "bx", "cx", "dx", "si", "di", "bp", "sp", "cs", "ds", "es", "ss",
];

fn register(s: &str) -> Option<u8> {
    if s.is_empty() {
        return None;
    }
    if let Some(i) = REG.iter().position(|&r| r == s) {
        return Some(i as u8);
    }
    let i = ["al", "bl", "cl", "dl", "ah", "bh", "ch", "dh"]
        .iter()
        .position(|&r| r == s)?;
    Some((i % 4 + 1 + (1 + i / 4) * 16) as u8)
}

fn number(s: &str, symbols: &Symbols) -> u16 {
    if let Some(n) = symbols.get(s) {
        return *n;
    }
    if let Some(hex) = s.strip_suffix('h') {
        u16::from_str_radix(hex, 16).unwrap()
    } else {
        s.parse().unwrap_or_else(|_| panic!("unknown value: {s}"))
    }
}

#[derive(Default)]
struct Source {
    labels: Symbols,
    data: Symbols,
    lines: Vec<String>,
}
impl Source {
    fn read(&mut self, file: &str) {
        let path = Path::new("../re/asm").join(file);
        for raw in fs::read_to_string(&path).unwrap().lines() {
            let line = raw.split(';').next().unwrap().trim().to_lowercase();
            if line.is_empty() {
                continue;
            }
            let words: Vec<_> = line.split_whitespace().collect();
            let op = words[0];
            if op == "include" {
                if !words[1].ends_with(".def") {
                    self.read(words[1]);
                }
            } else if op.ends_with(':') || words.get(1) == Some(&"proc") {
                self.labels
                    .insert(op.trim_end_matches(':').into(), self.lines.len() as u16);
            } else if words.get(1) == Some(&"equ") {
                let v = words[2]
                    .parse::<i32>()
                    .map(|n| n as u16)
                    .unwrap_or_else(|_| number(words[2], &self.data));
                self.data.insert(op.into(), v);
            } else if !matches!(
                op,
                ".8086"
                    | "public"
                    | "assume"
                    | "end"
                    | "smart"
                    | "nosmart"
                    | "db"
                    | "dw"
                    | "rept"
                    | "endm"
            ) && !matches!(
                words.get(1),
                Some(&("segment" | "ends" | "endp" | "label" | "dd" | "="))
            ) {
                self.lines.push(line);
            }
        }
    }

    // Arg(displacement, first register, second register, segment). Segment 0
    // selects a scalar, register zero is the constant zero.
    fn arg(&self, input: &str) -> String {
        if input.is_empty() {
            return scalar(0);
        }
        let s = input
            .trim_start_matches("byte ptr ")
            .trim_start_matches("word ptr ")
            .trim_start_matches("dword ptr ")
            .trim_start_matches("offset ");
        if let Some(reg) = register(s) {
            return format!("Arg(0,{reg},0,0)");
        }
        if s.starts_with("seg ") || s == "curse_data" {
            return scalar(0x1f31);
        }
        let mut segment = 0;
        let mut disp = 0u16;
        let mut regs = vec![];
        let expr = if let Some((prefix, inner)) = s.split_once('[') {
            segment = if prefix.is_empty() {
                if inner.starts_with("bp") {
                    12
                } else {
                    10
                }
            } else {
                register(prefix.trim_end_matches(':')).unwrap()
            };
            inner.strip_suffix(']').unwrap()
        } else {
            s
        };
        let mut sign = 1i32;
        for term in expr
            .replace('-', " - ")
            .split_whitespace()
            .collect::<Vec<_>>()
            .join(" ")
            .replace(" * ", "*")
            .split_whitespace()
        {
            match term {
                "+" => sign = 1,
                "-" => sign = -1,
                _ => {
                    if let Some(r) = register(term) {
                        regs.push(r)
                    } else {
                        let n = term
                            .split('*')
                            .map(|x| number(x, &self.data) as i32)
                            .product::<i32>();
                        disp = disp.wrapping_add((sign * n) as u16);
                    }
                }
            }
        }
        assert!(regs.len() <= 2);
        regs.resize(2, 0);
        format!("Arg({disp},{},{},{segment})", regs[0], regs[1])
    }
    fn compile(&self, pc: u16, line: &str) -> String {
        let (mut op, args) = line.split_once(' ').unwrap_or((line, ""));
        let (first, second) = args.split_once(',').unwrap_or((args, ""));
        let a = first.trim();
        let b = second.trim();
        let byte = |s: &str| s.starts_with("byte ptr ") || register(s).is_some_and(|x| x >= 16);
        let mut narrow = byte(a) || byte(b);
        let (left, right) = if op.starts_with('j') || op.starts_with("loop") || op == "call" {
            let target = a
                .trim_start_matches("short ")
                .trim_start_matches("near ptr ")
                .trim_end_matches(" - 10000h");
            if target.starts_with("dword ptr ") {
                op = "iret";
                (scalar(0), scalar(0))
            } else if target.contains('[') || register(target).is_some() {
                op = if op == "call" { "callback" } else { "dispatch" };
                (self.arg(target), scalar(0))
            } else {
                let id = if target == "$+2" {
                    pc + 1
                } else {
                    *self
                        .labels
                        .get(target)
                        .unwrap_or_else(|| panic!("missing label: {line}"))
                };
                (scalar(id), scalar(0))
            }
        } else if op == "rep" {
            op = match args.trim() {
                "movsb" => "copy8",
                "movsw" => "copy16",
                "stosb" => "fill8",
                "stosw" => "fill16",
                "movs byte ptr es:[di], byte ptr es:[si]" => "copyes",
                s => panic!("unsupported string: {s}"),
            };
            (scalar(0), scalar(0))
        } else {
            if matches!(op, "shl" | "shr" | "sar" | "rcl" | "rcr" | "rol" | "ror") {
                narrow = byte(a)
            }
            (self.arg(a), self.arg(b))
        };
        op = match op {
            "jz" => "je",
            "jnz" => "jne",
            "jc" => "jb",
            s => s,
        };
        format!("I({}, {narrow}, {left}, {right}),\n", op.to_uppercase())
    }
}
fn scalar(n: u16) -> String {
    format!("Arg({n},0,0,0)")
}
fn hex(v: &Value) -> u16 {
    u16::from_str_radix(v.as_str().unwrap(), 16).unwrap()
}
fn main() {
    for file in ["asm", "symbols.json", "manifest.json"] {
        println!("cargo:rerun-if-changed=../re/{file}")
    }
    let read = |name: &str| -> Value {
        serde_json::from_slice(&fs::read(format!("../re/{name}.json")).unwrap()).unwrap()
    };
    let manifest = read("manifest");
    let bindings = read("symbols");
    let mut source = Source::default();
    for (name, info) in bindings["bindings"].as_object().unwrap() {
        source
            .data
            .insert(name.to_lowercase(), hex(&info["offset"]));
    }
    for file in ["core.asm", "system.asm", "logic.asm"] {
        source.read(file)
    }
    let mut rust = String::from("use Op::*;\nstatic PROGRAM:&[I]=&[\n");
    for (pc, line) in source.lines.iter().enumerate() {
        rust.push_str(&source.compile(pc as u16, line))
    }
    rust.push_str("];\n");
    let mut count = 0;
    rust.push_str("pub(super) static DATA_RANGES:&[(usize,usize)]=&[");
    for key in ["routines", "blocks"] {
        for item in manifest[key].as_array().unwrap() {
            if item["kind"] == "code" {
                count += item["instructions"].as_u64().unwrap() as usize;
            } else {
                let start = hex(&item["segment"]) as u64 * 16 + hex(&item["offset"]) as u64;
                write!(
                    rust,
                    "({start},{}),",
                    start + item["length"].as_u64().unwrap()
                )
                .unwrap()
            }
        }
    }
    assert_eq!(source.lines.len(), count);
    rust.push_str("];\nfn resolve(target:u16)->Option<u16>{Some(match target {\n");

    for (name, &pc) in &source.labels {
        if let Some(&offset) = source.data.get(name) {
            writeln!(rust, "{offset}=>{pc},").unwrap();
        }
    }
    rust.push_str("_=>return None,})}\n");
    writeln!(
        rust,
        "#[cfg(test)] pub(super) const LOC_0AE5:u16={};",
        source.labels["loc_0ae5"]
    )
    .unwrap();
    for name in [
        "startup",
        "reset_opl",
        "measure_timer",
        "write_opl",
        "advance_adlib_song",
        "detect_dsp_irq",
        "restore_dsp_irq",
        "play_sample",
        "loc_eb33",
        "loc_061d",
        "loc_051e",
        "loc_e4a3",
        "loc_e74b",
        "play_intro",
        "load_room",
        "composite_page",
    ] {
        writeln!(
            rust,
            "pub(super) const {}:u16={};",
            name.to_uppercase(),
            source.labels[name]
        )
        .unwrap();
    }
    writeln!(
        rust,
        "pub(super) const RELEASE:&str={};",
        manifest["sha256"]
    )
    .unwrap();
    fs::write(
        Path::new(&env::var("OUT_DIR").unwrap()).join("program.rs"),
        rust,
    )
    .unwrap();
}
