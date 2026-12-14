//! Four independently writable planes. The game's page copies use VGA read
//! latches, while sprite runs use the sequencer's write mask.
use serde::{Deserialize, Serialize};

#[derive(Serialize, Deserialize)]
pub(crate) struct Video {
    planes: Vec<[u8; 4]>,
    palette: Vec<u8>,
    latch: [u8; 4],
    seq: [u8; 8],
    gc: [u8; 16],
    crtc: [u8; 32],
    seq_i: usize,
    gc_i: usize,
    crtc_i: usize,
    dac: usize,
}
impl Video {
    pub fn new() -> Self {
        let mut v = Self {
            planes: vec![[0; 4]; 65536],
            palette: vec![0; 768],
            latch: [0; 4],
            seq: [0; 8],
            gc: [0; 16],
            crtc: [0; 32],
            seq_i: 0,
            gc_i: 0,
            crtc_i: 0,
            dac: 0,
        };
        v.seq[2] = 15;
        v.crtc[19] = 40;
        v
    }
    pub fn valid(&self) -> bool {
        self.planes.len() == 65536
            && self.palette.len() == 768
            && self.dac < 768
            && self.seq_i < 8
            && self.gc_i < 16
            && self.crtc_i < 32
    }
    pub fn port(&self, port: u16) -> u8 {
        match port {
            0x3c5 => self.seq[self.seq_i],
            0x3cf => self.gc[self.gc_i],
            0x3d5 => self.crtc[self.crtc_i],
            _ => 0,
        }
    }
    pub fn out(&mut self, port: u16, x: u8) {
        match port {
            0x3c4 => self.seq_i = x as usize & 7,
            0x3c5 => self.seq[self.seq_i] = x,
            0x3ce => self.gc_i = x as usize & 15,
            0x3cf => self.gc[self.gc_i] = x,
            0x3d4 => self.crtc_i = x as usize & 31,
            0x3d5 => self.crtc[self.crtc_i] = x,
            0x3c8 => self.dac = x as usize * 3,
            0x3c9 => {
                let v = x & 63;
                self.palette[self.dac] = (v << 2) | (v >> 4);
                self.dac = (self.dac + 1) % 768;
            }
            _ => (),
        }
    }
    #[inline]
    pub fn read(&mut self, addr: usize) -> u8 {
        self.latch = self.planes[addr];
        self.latch[(self.gc[4] & 3) as usize]
    }
    #[inline]
    pub fn write(&mut self, addr: usize, x: u8) {
        for plane in 0..4 {
            let bit = 1 << plane;
            if self.seq[2] & bit != 0 {
                self.planes[addr][plane] = if self.gc[5] & 3 == 1 {
                    self.latch[plane]
                } else if self.gc[1] & bit != 0 {
                    if self.gc[0] & bit != 0 {
                        255
                    } else {
                        0
                    }
                } else {
                    x
                };
            }
        }
    }
    pub fn render(&self, rgba: &mut [u8]) {
        let start = u16::from_be_bytes([self.crtc[12], self.crtc[13]]) as usize;
        let pitch = self.crtc[19] as usize * 2;
        for (y, row) in rgba.as_chunks_mut::<{ 320 * 4 }>().0.iter_mut().enumerate() {
            for (x, pixels) in row.as_chunks_mut::<16>().0.iter_mut().enumerate() {
                let group = self.planes[(start + y * pitch + x) & 65535];
                for (index, out) in group.iter().zip(pixels.as_chunks_mut::<4>().0.iter_mut()) {
                    let k = *index as usize * 3;
                    out.copy_from_slice(&[
                        self.palette[k],
                        self.palette[k + 1],
                        self.palette[k + 2],
                        255,
                    ]);
                }
            }
        }
    }
}
