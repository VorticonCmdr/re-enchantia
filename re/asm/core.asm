.8086
CURSE_CODE segment byte public 'CODE'
assume cs:CURSE_CODE, ds:CURSE_DATA
include code.def
include boot.inc
include engine.inc
include movement.inc
include rooms.inc
include collide.inc
include intro.inc
include puzzles.inc
include scene.inc
include cues.inc
include actors.inc
CURSE_CODE ends
CURSE_DATA segment para public 'DATA'
include data.def
CURSE_DATA ends
end startup
