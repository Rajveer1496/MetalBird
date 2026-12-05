target extended-remote :4242
load
set $sp = *(unsigned*)0x08000000
layout asm
layout regs