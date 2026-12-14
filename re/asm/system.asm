.8086
CURSE_CODE segment byte public 'CODE'
assume cs:CURSE_CODE, ds:CURSE_DATA
include code.def
include rnc.inc
include controls.inc
include sprites.inc
include video.inc
include text.inc
include sound.inc
include dsp.inc
include actions.inc
include joyirq.inc
include adlib.inc
include scores.inc
CURSE_CODE ends
CURSE_DATA segment para public 'DATA'
include data.def
CURSE_DATA ends
end
