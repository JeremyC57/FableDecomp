#!/bin/bash
# LF1_VIEWBASE_1 post-build (coordinator ruling 2026-12-19, option (c), as MC2_ET_1): the 3b text census of `CViewBase::GetDisplayEngine` also
# matches the real PDB name NDisplayView::CViewBase::GetDisplayEngine in comments and two test-local stubs; the object census (coff.tsv,
# census cache) shows 0 binders of ?GetDisplayEngine@CViewBase@@QAEPAXXZ outside the kit once 0x0069E8F0 is folded.
O=$1; X='?GetDisplayEngine@CViewBase@@QAEPAXXZ'
grep -qF "$X" $O/RESIDUAL_OK.tsv || printf '%s\t%s\n' "$X" "old shared stand-in of 0x00640000..0x00640030: the object census (link_probe coff.tsv D/U/R lines + census cache at HEAD) shows its only binder outside the four kit rows is 0x0069E8F0, folded into this kit (now calls ?PeekWorld@CViewBase@NDisplayView@@IBEABVCWorld@@XZ); 0 bindings remain outside the kit. The text hits are comment-only quotes of the real PDB name NDisplayView::CViewBase::GetDisplayEngine (Ego_r 0x006793D0) and two test-local stubs that bind no row symbol: tests/00/69/NDisplayViewCView3DBase_vfunc3_0069e980_test.cpp:312 and (before this kit) tests/00/69/NDisplayViewCView3DThirdPerson_GetCamera_0069e8f0_test.cpp:82" >> $O/RESIDUAL_OK.tsv
grep -qP "^delete\t\Q$X\E\t00640010\t" $O/TABLE_CHANGES.tsv || printf 'delete\t%s\t00640010\t0069e8f0\t%s\n' "$X" "LF1_VIEWBASE_1: the witness 0x0069E8F0 is folded into the kit and respelt to PeekWorld; no binder of this spelling remains (residual text hits answered in RESIDUAL_OK.tsv)" >> $O/TABLE_CHANGES.tsv
python3 - $O/LEFT.tsv <<'PY'
import sys; p=sys.argv[1]; L=open(p).read().splitlines(); open(p,'w').write('\n'.join([L[0]]+[l for l in L[1:] if 'residual text hit' not in l])+'\n')
PY
