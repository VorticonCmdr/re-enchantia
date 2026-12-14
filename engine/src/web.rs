//! Single-session ABI. The host copies bytes through staging and consumes
//! borrowed pixel/audio views before making another call that can grow memory.
use super::*;
use std::cell::RefCell;

#[derive(Default)]
struct Host {
    assets: Assets,
    game: Option<Game>,
    staging: Vec<u8>,
    frame: Vec<u8>,
}

thread_local! { static HOST: RefCell<Host> = RefCell::default(); }

fn with_host<T>(f: impl FnOnce(&mut Host) -> T) -> T {
    HOST.with(|host| f(&mut host.borrow_mut()))
}
fn game<T>(f: impl FnOnce(&mut Game) -> T) -> T {
    with_host(|h| f(h.game.as_mut().expect("boot before accessing game")))
}
// A nonzero return value gives the length of a UTF-8 error in staging.
fn checked(f: impl FnOnce(&mut Host) -> Result<(), String>) -> usize {
    with_host(|h| match f(h) {
        Ok(()) => 0,
        Err(message) => {
            h.staging = message.into_bytes();
            h.staging.len()
        }
    })
}

#[no_mangle]
pub extern "C" fn staging(size: usize) -> *mut u8 {
    with_host(|h| {
        h.staging.resize(size, 0);
        h.staging.as_mut_ptr()
    })
}
#[no_mangle]
pub extern "C" fn add_file(name_len: usize) -> usize {
    checked(|h| {
        let (name, data) = h.staging.split_at(name_len);
        let name = std::str::from_utf8(name).map_err(|_| "Invalid filename")?;
        h.assets.insert(name.to_ascii_uppercase(), data.to_vec());
        Ok(())
    })
}
#[no_mangle]
pub extern "C" fn boot() -> usize {
    checked(|h| {
        h.game = Some(Game::new(std::mem::take(&mut h.assets))?);
        h.frame.resize(320 * 200 * 4, 0);
        Ok(())
    })
}
#[no_mangle]
pub extern "C" fn tick() -> usize {
    checked(|h| h.game.as_mut().unwrap().tick())
}
#[no_mangle]
pub extern "C" fn frame() -> *const u8 {
    with_host(|h| {
        h.game.as_ref().unwrap().render(&mut h.frame);
        h.frame.as_ptr()
    })
}
#[no_mangle]
pub extern "C" fn samples() -> *const f32 {
    game(|g| g.samples().as_ptr())
}
#[no_mangle]
pub extern "C" fn stage() -> u8 {
    game(|g| g.stage() as u8)
}
#[no_mangle]
pub extern "C" fn room() -> u16 {
    game(|g| g.room())
}
#[no_mangle]
pub extern "C" fn key(scan: u8, down: bool) {
    game(|g| g.key(scan, down))
}
#[no_mangle]
pub extern "C" fn pointer(x: u16, y: u16, buttons: u16) {
    game(|g| g.pointer(x, y, buttons))
}
#[no_mangle]
pub extern "C" fn release() {
    game(|g| g.release())
}
#[no_mangle]
pub extern "C" fn snapshot() -> usize {
    with_host(|h| {
        h.staging = h.game.as_ref().unwrap().snapshot();
        h.staging.len()
    })
}
#[no_mangle]
pub extern "C" fn restore() -> usize {
    checked(|h| h.game.as_mut().unwrap().restore(&h.staging))
}
#[no_mangle]
pub extern "C" fn take_save() -> usize {
    with_host(|h| match h.game.as_mut().unwrap().take_save() {
        Some(bytes) => {
            h.staging = bytes.to_vec();
            bytes.len()
        }
        None => 0,
    })
}
#[no_mangle]
pub extern "C" fn using_mouse() -> bool {
    game(|g| g.using_mouse())
}
#[no_mangle]
pub extern "C" fn naming() -> bool {
    game(|g| g.state.naming)
}
