//! Music uses the game's own score player with a Rust OPL synthesizer.
//! Digital effects use the original unsigned sample and per-cue time constant.
use super::*;
use nuked_opl3::Opl3Chip;
pub const RATE: usize = 44100;
pub const SAMPLES: usize = RATE / 70;

#[derive(Serialize, Deserialize)]
pub(crate) struct Sound {
    regs: Vec<u8>,
    sample: Vec<u8>,
    cursor: u64,
    increment: u64,
    pub music: bool,
}
impl Sound {
    pub fn new() -> Self {
        Self {
            regs: vec![0; 256],
            sample: vec![],
            cursor: 0,
            increment: 0,
            music: false,
        }
    }
    pub fn valid(&self) -> bool {
        self.regs.len() == 256 && self.sample.len() <= 65535
    }
}
impl Game {
    pub(crate) fn reset_opl(&mut self) {
        self.opl = Opl3Chip::new(RATE as u32);
        for (reg, &v) in self.state.sound.regs.iter().enumerate() {
            if v != 0 {
                self.opl.write_register(reg as u16, v)
            }
        }
    }
    pub(crate) fn play_sample(&mut self) {
        let s = &mut self.state;
        let start = linear(s.r[DS], s.r[SI]);
        let end = (start + s.r[AX] as usize).min(s.ram.len());
        let sound = &mut s.sound;
        sound.sample.clear();
        sound.sample.extend_from_slice(&s.ram[start..end]);
        sound.cursor = 0;
        sound.increment = (1_000_000u64 << 24) / ((256 - (s.r[BX] & 255) as u64) * RATE as u64);
        s.ram[CODE + 0x8351] = 1;
    }
    pub(crate) fn write_opl(&mut self) {
        let [reg, val] = self.state.r[AX].to_le_bytes();
        self.state.sound.regs[reg as usize] = val;
        self.opl.write_register(reg as u16, val);
    }
    pub(crate) fn mix(&mut self) {
        let sound = &mut self.state.sound;
        let mut stereo = [0i16; SAMPLES * 2];
        self.opl.generate_stream(&mut stereo).unwrap();
        for (sample, channels) in self.audio.iter_mut().zip(stereo.as_chunks::<2>().0.iter()) {
            let mut value = (channels[0] as f32 + channels[1] as f32) / 65536.;
            if let Some(&v) = sound.sample.get((sound.cursor >> 24) as usize) {
                value += (v as f32 - 128.) / 160.;
                sound.cursor = sound.cursor.saturating_add(sound.increment);
            } else {
                self.state.ram[CODE + 0x8351] = 0;
            }
            *sample = value.clamp(-1., 1.);
        }
    }
}
