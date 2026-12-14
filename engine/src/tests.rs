use super::*;
use std::fs;
use std::path::Path;

#[test]
fn rejects_missing_or_wrong_release() {
    assert!(Game::new(Assets::new()).is_err());
    let files = Assets::from([("CURSE.EXE".into(), vec![0; 111606])]);
    assert!(Game::new(files).is_err());
}

#[test]
fn vga_write_masks_and_latched_copy() {
    let mut device = video::Video::new();
    device.out(0x3c4, 2);
    for plane in 0..4 {
        device.out(0x3c5, 1 << plane);
        device.write(100, plane + 1);
    }
    device.out(0x3c5, 15);
    device.out(0x3ce, 5);
    device.out(0x3cf, 1);
    device.read(100);
    device.write(200, 0);
    device.out(0x3ce, 4);
    for plane in 0..4 {
        device.out(0x3cf, plane);
        assert_eq!(device.read(200), plane + 1);
    }
}

#[test]
#[ignore = "requires the local DOS installation"]
fn load_every_entrance() {
    let root = Path::new(env!("CARGO_MANIFEST_DIR")).join("../game");
    let mut files = Assets::new();
    for name in include_str!("../data-files.txt").lines() {
        files.insert(name.into(), fs::read(root.join("DATA").join(name)).unwrap());
    }
    files.insert(
        "CURSE.EXE".into(),
        fs::read(root.join("CURSE.EXE")).unwrap(),
    );
    let mut game = Game::new(files).unwrap();
    for _ in 0..250 {
        game.tick().unwrap();
        if game.stage() == Stage::Room {
            break;
        }
        if game.stage() == Stage::Title {
            game.key(28, true)
        }
        if matches!(game.stage(), Stage::Logo | Stage::Intro) {
            game.key(1, true)
        }
    }
    assert_eq!(game.stage(), Stage::Room);
    game.release();
    for _ in 0..70 {
        game.tick().unwrap()
    }
    let cell = game.snapshot();
    let mut layouts = std::collections::BTreeSet::new();
    let mut pixels = vec![0; 320 * 200 * 4];
    // Isolate each entrance by starting from the same dungeon state. Enter
    // through the game's normal room change branch with BL = entrance ID.
    for entrance in 0..126 {
        game.restore(&cell).unwrap();
        let s = &mut game.state;
        let layout = s.word(DATA + 0x7482 + 2 * entrance);
        s.r[DS] = (DATA >> 4) as u16;
        s.r[BX] = entrance as u16;
        s.r[SP] = 0x400;
        s.pc = program::LOC_0AE5;
        let mut visible = false;
        for _ in 0..120 {
            game.tick()
                .unwrap_or_else(|e| panic!("entrance {entrance}: {e}"));
            if game.stage() != Stage::Room {
                break;
            }
            if game.room() == layout && game.step_index() == program::LOC_EB33 {
                game.render(&mut pixels);
                if pixels
                    .as_chunks::<4>()
                    .0
                    .iter()
                    .any(|rgb| rgb[0] != 0 || rgb[1] != 0 || rgb[2] != 0)
                {
                    visible = true;
                    break;
                }
            }
        }
        assert!(
            visible,
            "entrance {entrance} layout {layout}, stage {:?}, room {}, step {}",
            game.stage(),
            game.room(),
            game.step_index()
        );
        layouts.insert(layout);
    }
    assert_eq!(layouts.len(), 75);
}
