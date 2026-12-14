.8086
CURSE_CODE segment byte public 'CODE'
assume cs:CURSE_CODE, ds:CURSE_DATA
include code.def
CURSE_CODE ends
CURSE_DATA segment para public 'DATA'
include data.def
include data.inc
CURSE_DATA ends
CURSE_STACK segment para stack 'STACK'
    dw 200h dup (?)
CURSE_STACK ends
end
