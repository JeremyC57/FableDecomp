D93C30 CNymph::Main state (2026-12-19): ny/body2.inc via ny/gen.py -> ny/n2.cpp; header ny/hdr/CQ_HobbeCaveScript.h (CNYMPH opt-in).
n1 (while(!HIT)) 7335 B ndiff 511; n2 (for(;;){if(HIT)break;}) 7302 v 7386 ndiff 330.
Residue: frame 0x204 v 0x208; built hoists const 1 into edi (retail edi=0, imm 1); retail keeps cond-temp flags in ebx (home [esp+0x2c]);
talk-loop: retail i/offset in memory, compare in bl, found store hoisted to preheader; built ebx=i.
