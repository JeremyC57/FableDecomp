#!/bin/bash
# LF1_HITLOCS_1 post-build: 3b greps the bare mangled stand-in; RESIDUAL_OK as MC2_ET_1 (coordinator ruling (c), 2026-12-19).
O=$1; X='?DrawGetEnvironment@@YIHPBE@Z'
grep -qF "$X" $O/RESIDUAL_OK.tsv || printf '%s\t%s\n' "$X" "generic group-1 stand-in spelling (__fastcall global, made-up): the object census (link_probe coff.tsv) has only D lines for it, at 0x007AED40 0x00814BE0 0x009F16E0 0x00A0D3B0 0x00C2D900 0x00C38870/80/90 0x00C42AC0 0x00C4C010/20 (each row its own self, other collision members not in this kit) and no U/R reference anywhere; the text hits outside the kit are those other definers (0x009F16E0, 0x00A0D3B0, 0x004FB150 / 0x009CBB80 global_DrawGetEnvironment) and a comment in 0x005BC4B2. Only 0x00814BE0's definition leaves; no binder is affected" >> $O/RESIDUAL_OK.tsv
python3 - $O/LEFT.tsv <<'PY'
import sys; p=sys.argv[1]; L=open(p).read().splitlines(); open(p,'w').write('\n'.join([L[0]]+[l for l in L[1:] if 'residual text hit' not in l])+'\n')
PY
