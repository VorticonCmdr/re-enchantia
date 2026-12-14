.8086
CURSE_CODE segment byte public 'CODE'
assume cs:CURSE_CODE, ds:CURSE_DATA
include code.def
include events.inc
include scripts.inc
include world.inc
include menus.inc
include saves.inc
include ui.inc
CURSE_CODE ends
CURSE_DATA segment para public 'DATA'
include data.def
CURSE_DATA ends
end
