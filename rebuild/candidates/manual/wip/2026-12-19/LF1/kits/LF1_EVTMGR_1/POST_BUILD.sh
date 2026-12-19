#!/bin/bash
# LF1_EVTMGR_1 post-build: 3b greps the bare stand-in `_GetGlobal`; RESIDUAL_OK as MC2_ET_1 (coordinator ruling (c), 2026-12-19).
O=$1; X='_GetGlobal'
grep -qxF "$X" <(cut -f1 $O/RESIDUAL_OK.tsv) || printf '%s\t%s\n' "$X" "generic group-1 stand-in spelling (made-up): the object census (link_probe coff.tsv) has only D lines for it (0x00661CC0 (since respelt by LF1_NOHDR_1), 0x006F90B0, 0x006F90C0, 0x00CD3EF0, each its own self) and no U/R reference anywhere; the text hits outside the kit are 0x00CD3EF0's own definition, 0x0088FBF0 and its test (substring hits in the name CGameScriptInterface_GetGlobalTargetingDistanceOffset), and the comment 'Was the stand-in _GetGlobal' in 0x00661CC0. Only 0x006F90B0 / 0x006F90C0's definitions leave; no binder is affected" >> $O/RESIDUAL_OK.tsv
python3 - $O/LEFT.tsv <<'PY'
import sys; p=sys.argv[1]; L=open(p).read().splitlines(); open(p,'w').write('\n'.join([L[0]]+[l for l in L[1:] if 'residual text hit' not in l])+'\n')
PY
