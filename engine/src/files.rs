//! The game has a flat asset namespace. File handles, the DTA, and DOS memory
//! blocks belong to the session. The only writable file is CURSE.SAV.
use super::*;
use std::collections::BTreeMap;

#[derive(Default, Serialize, Deserialize)]
pub(crate) struct Storage {
    blocks: BTreeMap<u16, u16>,
    handles: BTreeMap<u16, (String, usize)>,
    pub save: Vec<u8>,
    pub changed: bool,
}
impl Storage {
    pub fn valid(&self) -> bool {
        self.handles.values().all(|(_, p)| *p <= 0x100000) && self.save.len() <= 0x100000
    }
    fn allocate(&mut self, size: u16) -> Option<u16> {
        let mut next = 0x2b62u32;
        for (&seg, &len) in &self.blocks {
            if next + size as u32 <= seg as u32 {
                break;
            }
            next = seg as u32 + len as u32 + 1;
        }
        if next + size as u32 > 0xa000 {
            return None;
        }
        self.blocks.insert(next as u16, size);
        Some(next as u16)
    }
}
impl Game {
    fn dos(&mut self) -> Result<(), u16> {
        let s = &mut self.state;
        let r = &mut s.r;
        let addr = linear(r[DS], r[DX]);
        let name = || {
            s.ram[addr..]
                .iter()
                .take(80)
                .take_while(|&&c| c != 0)
                .map(|c| c.to_ascii_uppercase() as char)
                .collect::<String>()
                .rsplit(['\\', '/'])
                .next()
                .unwrap_or("")
                .to_string()
        };
        let storage = &mut s.files;
        let count = r[CX] as usize;
        let key = r[BX];
        match r[AX] >> 8 {
            0x4a | 0x25 | 0x3b => (),
            0x35 => {
                r[ES] = 0xf000;
                r[BX] = 0x100;
            }
            0x48 => {
                r[AX] = storage.allocate(key).ok_or(8u16)?;
            }
            0x49 => {
                storage.blocks.remove(&r[ES]);
            }
            0x4e => {
                let len = self.assets.get(&name()).ok_or(2u16)?.len();
                s.ram[0xf101a..0xf101e].copy_from_slice(&(len as u32).to_le_bytes())
            }
            0x2f => {
                r[ES] = 0xf100;
                r[BX] = 0;
            }
            0x3d | 0x3c => {
                let path = name();
                if path == "CURSE.SAV" {
                    if r[AX] >> 8 == 0x3c {
                        storage.save.clear();
                    } else if storage.save.is_empty() {
                        return Err(2);
                    }
                } else if !self.assets.contains_key(&path) {
                    return Err(2);
                }
                let h = (5..128)
                    .find(|h| !storage.handles.contains_key(h))
                    .ok_or(4u16)?;
                storage.handles.insert(h, (path, 0));
                r[AX] = h;
            }
            0x3e => {
                storage.handles.remove(&key);
            }
            0x3f | 0x40 | 0x42 => {
                let (path, pos) = storage.handles.get_mut(&key).ok_or(6u16)?;
                if r[AX] >> 8 == 0x40 {
                    if path != "CURSE.SAV" || *pos + count > 0x100000 || addr + count > s.ram.len()
                    {
                        return Err(5);
                    }
                    if *pos + count > storage.save.len() {
                        storage.save.resize(*pos + count, 0)
                    }
                    storage.save[*pos..*pos + count].copy_from_slice(&s.ram[addr..addr + count]);
                    *pos += count;
                    r[AX] = count as u16;
                    storage.changed = true;
                } else {
                    let data = if path == "CURSE.SAV" {
                        &storage.save
                    } else {
                        self.assets.get(path).ok_or(2u16)?
                    };
                    if r[AX] >> 8 == 0x3f {
                        let n = count.min(data.len().saturating_sub(*pos));
                        if n > 0 {
                            s.ram
                                .get_mut(addr..addr + n)
                                .ok_or(5u16)?
                                .copy_from_slice(&data[*pos..*pos + n]);
                            *pos += n;
                        }
                        r[AX] = n as u16;
                    } else {
                        let base = match r[AX] & 255 {
                            0 => 0,
                            1 => *pos,
                            _ => data.len(),
                        };
                        let delta = ((r[CX] as i32) << 16) | r[DX] as i32;
                        let next = base as i64 + delta as i64;
                        if !(0..=0x100000).contains(&next) {
                            return Err(1);
                        }
                        *pos = next as usize;
                        r[AX] = *pos as u16;
                        r[DX] = (*pos >> 16) as u16;
                    }
                }
            }
            0x4c => s.stage = Stage::Ended,
            other => {
                self.error = Some(format!("Unknown file operation {other:02x}"));
                return Err(1);
            }
        }
        Ok(())
    }
    pub(crate) fn interrupt(&mut self, n: u16) {
        match n {
            0x10 | 0x16 => (),
            0x21 => match self.dos() {
                Ok(()) => self.state.flags.c = false,
                Err(code) => {
                    self.state.r[AX] = code;
                    self.state.flags.c = true;
                }
            },
            0x33 => {
                let s = &mut self.state;
                match s.r[AX] {
                    0 => {
                        s.r[AX] = 0xffff;
                        s.r[BX] = 2;
                    }
                    5 => {
                        s.r[AX] = s.buttons;
                        s.r[BX] = 0;
                    }
                    11 => {
                        let (x, y) = s
                            .mouse
                            .take()
                            .unwrap_or((s.word(DATA + 0x9912), s.word(DATA + 0x9914)));
                        s.r[CX] = x.wrapping_sub(s.word(DATA + 0x9912)).wrapping_mul(2);
                        s.r[DX] = y.wrapping_sub(s.word(DATA + 0x9914)).wrapping_mul(2);
                    }
                    _ => (),
                }
            }
            _ => self.error = Some(format!("Unknown service {n:02x}")),
        }
    }
}
