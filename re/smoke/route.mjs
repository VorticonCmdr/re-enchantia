import { createHash } from "node:crypto";

// Rectangles in DOSBox's 640 × 400 framebuffer. Hash the stable RGB pixels
// away from the character, cursor and animated torch or water when possible.
export const checkpoints = {
  "core-logo": [[220, 136, 120, 40], "8af9f480ea55e9b15bb728ba97f32d09cb2d4e530f99d6d057cb7109c2635476"],
  "title": [[60, 90, 100, 24], "083709d30d221430d2412a49048e511fe6710899d7b806a2a77d6d00dc9a4e70"],
  "cell": [[440, 65, 120, 32], "011e6591291570d33f4b370c0be28f8d200810bc14d579cbce01850e05e1d134"],
  "action-bar": [[328, 13, 39, 23], "f017dafc079758e4b5b958b4edd6c4fcf7684d169d97fd98b2825410b17e03e6"],
  "key-dropped": [[284, 302, 16, 14], "5a97c8ac3900c945b8b0939e60768ca9619e51dbf991e440b05121e2d1bd3229"],
  "chains-released": [[253, 196, 27, 19], "833c0cd02e4bc911a6d936ec465c803793c96df59d8d843f05d8a3689508bd87"],
  "wall-open": [[447, 259, 13, 22], "66d08eee23243f4108c7efe65658b9e814e229991a8b21e160a9cbfb29edd3e9"],
  "door-open": [[128, 186, 22, 29], "c9bcfa6da3aed4fd17561addf08e0f5bbbc5251017ca2cab4cc24d15f5daeb5d"],
  "corridor": [[440, 65, 120, 32], "ffe039a6d5fc6cc1c085acd421bb6388e815972ab2fce6aeba62d189e4cb67da"],
};

export function rgbPixels(frame) {
  if (frame.channels === 3) return frame.pixels;
  const rgb = Buffer.alloc(frame.width * frame.height * 3);
  for (let source = 0, target = 0; source < frame.pixels.length; source += 4, target += 3) {
    frame.pixels.copy(rgb, target, source, source + 3);
  }
  return rgb;
}

export function matches(frame, [[x, y, width, height], digest]) {
  if (frame?.width !== 640 || frame.height !== 400) return false;
  const pixels = rgbPixels(frame);
  const hash = createHash("sha256");
  for (let row = y; row < y + height; row++) {
    const start = (row * frame.width + x) * 3;
    hash.update(pixels.subarray(start, start + width * 3));
  }
  return hash.digest("hex") === digest;
}

export function highlightedColumn(frame) {
  if (frame?.width !== 640 || frame.height !== 400) return undefined;
  const pixels = rgbPixels(frame);
  for (let column = 0; column < 10; column++) {
    // The top edge of the selected icon flashes a saturated primary color.
    const start = (6 * frame.width + column * 64 + 6) * 3;
    const [red, green, blue] = pixels.subarray(start, start + 3);
    const high = Math.max(red, green, blue);
    if (!high || red + green + blue !== high) continue;
    let offset = start + 3;
    const end = start + 52 * 3;
    while (offset < end && pixels[offset] === red && pixels[offset + 1] === green && pixels[offset + 2] === blue) {
      offset += 3;
    }
    if (offset === end) return column;
  }
}

export async function playRoute({ see, press, choose, sleep, dungeon }) {
  await see("core-logo", 12000);
  await press("Back");
  await see("title", 45000);
  await press("Select");
  await see("cell", 100000);
  dungeon();

  await press("Keyboard");
  await press("Back");
  await see("action-bar");
  await choose(4); // Talk
  await choose(1); // Help
  await see("key-dropped", 20000);
  await sleep(750);

  await press("Back");
  await choose(1); // Get
  await choose(0); // Key
  await press("Back");
  await choose(2); // Use
  await choose(0); // Unlock
  await choose(0); // Inventory
  await choose(0); // Key
  await choose(1); // Shackles
  await see("chains-released");
  await sleep(2600);

  await press("Right", 1250);
  await press("Right", 650);
  await press("Up", 650);
  await press("Back");
  await choose(2); // Use
  await choose(2); // Push or pull
  await choose(1); // Wall
  await see("wall-open");
  await sleep(850);

  await press("Back");
  await choose(1); // Get
  await choose(0); // Paperclip
  await press("Left", 3200);
  await press("Up", 650);
  await press("Back");
  await choose(2); // Use
  await choose(0); // Unlock
  await choose(0); // Inventory
  await choose(1); // Paperclip
  await choose(1); // Cell door
  await see("door-open");
  await sleep(800);

  await press("Left", 840);
  await press("Up", 1300);
  await see("corridor");
}
