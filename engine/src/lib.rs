//! Portable Curse of Enchantia runtime. The host supplies original files and
//! input, calls tick at 70 Hz and presents the resulting pixels and samples.
mod audio;
mod files;
mod program;
#[cfg(test)]
mod tests;
mod video;
#[cfg(target_arch = "wasm32")]
mod web;

pub use audio::{RATE, SAMPLES};
use nuked_opl3::Opl3Chip;
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use std::collections::BTreeMap;

const AX: usize = 1;
const BX: usize = 2;
const CX: usize = 3;
const DX: usize = 4;
const SI: usize = 5;
const DI: usize = 6;
const SP: usize = 8;
const CS: usize = 9;
const DS: usize = 10;
const ES: usize = 11;
const SS: usize = 12;
const CODE: usize = 0x10000;
const DATA: usize = CODE + 0xf310;
const MASK: usize = 0xfffff;
const fn linear(seg: u16, off: u16) -> usize {
    (seg as usize * 16 + off as usize) & MASK
}
pub type Assets = BTreeMap<String, Vec<u8>>;

#[derive(Copy, Clone, Debug, PartialEq, Eq, Serialize, Deserialize)]
#[repr(u8)]
pub enum Stage {
    Boot,
    Logo,
    Title,
    Intro,
    Room,
    Ended,
}

#[derive(Serialize, Deserialize)]
struct State {
    pc: u16,
    r: [u16; 13],
    ram: Vec<u8>,
    flags: program::Flags,
    video: video::Video,
    sound: audio::Sound,
    files: files::Storage,
    mouse: Option<(u16, u16)>,
    buttons: u16,
    stage: Stage,
    naming: bool,
    ticks: u32,
}
impl State {
    fn word(&self, p: usize) -> u16 {
        u16::from_le_bytes([self.ram[p], self.ram[p + 1]])
    }
    #[inline]
    fn read(&mut self, addr: usize) -> u8 {
        if (0xa0000..0xb0000).contains(&addr) {
            self.video.read(addr - 0xa0000)
        } else {
            self.ram[addr & MASK]
        }
    }
    #[inline]
    fn write(&mut self, addr: usize, v: u8) {
        if (0xa0000..0xb0000).contains(&addr) {
            self.video.write(addr - 0xa0000, v)
        } else {
            self.ram[addr & MASK] = v
        }
    }
    fn new(exe: &[u8]) -> Result<Self, String> {
        let hash = Sha256::digest(exe);
        let hex = hash.iter().map(|x| format!("{x:02x}")).collect::<String>();
        if hex != program::RELEASE {
            return Err(
                "This player needs the supported 111,606-byte DOS release of CURSE.EXE.".into(),
            );
        }
        let mut ram = vec![0; MASK + 1];
        // Only the original data ranges are copied. The executable's machine
        // instructions never enter the program or the virtual address space.
        for &(start, end) in program::DATA_RANGES {
            ram[CODE + start..CODE + end].copy_from_slice(&exe[512 + start..512 + end]);
        }
        let mut r = [0; 13];
        r[CS] = 0x1000;
        r[DS] = 0x0ff0;
        r[ES] = r[DS];
        r[SS] = 0x2b20;
        r[SP] = 0x400;
        Ok(Self {
            pc: program::STARTUP,
            r,
            ram,
            flags: Default::default(),
            video: video::Video::new(),
            sound: audio::Sound::new(),
            files: Default::default(),
            mouse: None,
            buttons: 0,
            stage: Stage::Boot,
            naming: false,
            ticks: 0,
        })
    }
}
pub struct Game {
    state: State,
    assets: Assets,
    opl: Opl3Chip,
    audio: [f32; SAMPLES],
    error: Option<String>,
    retrace: u8,
}
impl Game {
    pub fn new(mut assets: Assets) -> Result<Self, String> {
        let exe = assets
            .remove("CURSE.EXE")
            .ok_or("Select the folder containing CURSE.EXE and DATA.")?;
        let mut state = State::new(&exe)?;
        for name in include_str!("../data-files.txt").lines() {
            if assets.get(name).is_none_or(Vec::is_empty) {
                return Err(format!("Missing DATA/{name}. Select the full game folder."));
            }
        }
        state.files.save = assets.remove("CURSE.SAV").unwrap_or_default();
        // AdLib music, Sound Blaster effects, keyboard control. Original saves
        // remain separate from host snapshots and the installation is read-only.
        assets.insert("CURSE.CFG".into(), vec![0, 0, 0, 0, 0, 0, 0, 0, 2, 3, 0, 1]);
        Ok(Self {
            state,
            assets,
            opl: Opl3Chip::new(RATE as u32),
            audio: [0.; SAMPLES],
            error: None,
            retrace: 0,
        })
    }
    pub fn stage(&self) -> Stage {
        self.state.stage
    }
    pub fn room(&self) -> u16 {
        self.state.word(DATA + 0x8082)
    }
    pub fn using_mouse(&self) -> bool {
        self.state.ram[DATA + 0x0ad5] == 1
    }
    pub fn position(&self) -> (i16, i16) {
        (
            self.state.word(DATA + 0x2c2d) as i16,
            self.state.word(DATA + 0x2c2f) as i16,
        )
    }
    pub fn step_index(&self) -> u16 {
        self.state.pc
    }
    pub fn tick(&mut self) -> Result<(), String> {
        if self.stage() == Stage::Ended {
            self.audio.fill(0.);
            return Ok(());
        }
        self.state.ticks = self.state.ticks.wrapping_add(1);
        self.state.ram[CODE + 0x275] = self.state.ram[CODE + 0x275].wrapping_add(1);
        if self.state.sound.music {
            self.advance_music();
        }
        self.retrace = 0;
        self.run(300_000);
        if let Some(err) = &self.error {
            return Err(err.clone());
        }
        self.mix();
        Ok(())
    }
    pub fn render(&self, rgba: &mut [u8]) {
        assert_eq!(rgba.len(), 320 * 200 * 4);
        self.state.video.render(rgba)
    }
    pub fn samples(&self) -> &[f32] {
        &self.audio
    }
    pub fn key(&mut self, scan: u8, down: bool) {
        if scan == 0 || scan >= 128 {
            return;
        }
        self.state.ram[DATA + 0x988c] = if down { scan } else { 0xff };
        self.state.ram[DATA + 0x988d + scan as usize] = if down { 255 } else { 0 };
    }
    pub fn pointer(&mut self, x: u16, y: u16, buttons: u16) {
        self.state.mouse = Some((x.min(319), y.min(199)));
        self.state.buttons = buttons & 3;
    }
    pub fn release(&mut self) {
        self.state.ram[DATA + 0x988c] = 255;
        self.state.ram[DATA + 0x988d..DATA + 0x990d].fill(0);
        self.state.buttons = 0;
    }
    pub fn snapshot(&self) -> Vec<u8> {
        let mut bytes = b"ENCH\x01".to_vec();
        bytes.extend(postcard::to_allocvec(&self.state).unwrap());
        bytes
    }
    pub fn restore(&mut self, bytes: &[u8]) -> Result<(), String> {
        let message = "Incompatible or damaged checkpoint";
        let saved = bytes.strip_prefix(b"ENCH\x01").ok_or(message)?;
        let mut state: State = postcard::from_bytes(saved).map_err(|_| message)?;
        if state.ram.len() != MASK + 1
            || !state.video.valid()
            || !state.sound.valid()
            || !state.files.valid()
            || state.r[0] != 0
            || !program::valid(state.pc)
        {
            return Err(message.into());
        }
        // Loading a checkpoint must never roll back newer in-game save slots.
        state.files.save = std::mem::take(&mut self.state.files.save);
        self.state = state;
        self.error = None;
        self.reset_opl();
        self.release();
        Ok(())
    }
    pub fn take_save(&mut self) -> Option<&[u8]> {
        std::mem::take(&mut self.state.files.changed).then_some(&self.state.files.save)
    }
}
