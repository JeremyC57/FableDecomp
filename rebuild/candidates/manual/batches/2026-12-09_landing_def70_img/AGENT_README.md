# run img (agent DEF70, 2026-12-09): 0x0055FC90 CTCHeroOnlineScoreboard::GetCachedImage -- self respell + full header port (D-DEF64-2; T3 nf311 line 0x005698A0)

HAND_TABLE_CHANGES is empty. Base wt_T1B2 at 1778ef2e76. One row, 0055fc90 (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, T3 nf311 0x005698A0 names this
row as the binder: resolved, T3_PULL.tsv; the claim line shown is a closed 2026-11-20 one). Catalog flag /GS unchanged.

Self: `?GetCachedImage@CTCHeroOnlineScoreboard@@QAE?AUCTexturePointer@@ABVCWideString@@J@Z` (made-up return type, public) ->
`?GetCachedImage@CTCHeroOnlineScoreboard@@AAE?AV?$CCountedPointer@VCTexture@@@@ABVCWideString@@J@Z` (Ego_r.pdb 0x005D8B70 + FableWin.pdb 0x022E4320; the spelling the
landed binder 0x0055FEC0 already binds). 560 bytes, byte-equal before and after.

## What changed in the row
Every row-local model is gone (CWideString / CCharString, CAFile, C2DExtentsI, CPixelFormat, CSurface, CTexture, SCountBlock, CTexturePointer, SPictureNode, CPictureMap,
the class itself, and the two same-TU stand-in bodies). The row is now on engine/CTCHeroOnlineScoreboard.h (`_MEMBERS`), engine/CCountedPointer.h, stlport/fable_map.h,
engine/CTexture.h (`_SIZED`), CSurface.h (`_COPYFROMMEMORY`, `_BITMAP`), CPixelFormat.h, CAFile.h, C2DExtentsI.h, fable_script_text.h.
- find<long> 0x00566F00 and Reset 0x005669C0 are the header bodies kept out of line (FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE,
  FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE); operator[] 0x005698A0 is declared only (FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY).
- The directory callee was a made-up free `GetSaveDir`: 0x0041A5B0 is `NResourceDirectoryNames::GetScoreboardImageCacheDir` (Ego_r.pdb 0x0042BE10 + FableWin.pdb
  0x01913780, the spelling landed row 0x0055E850 binds). It is declared in the row (one bodiless namespace declaration, as 0x0055E850 does): no shared header declares it yet.
- The file-name buffer is `wchar_t[262]` (frame 0x23C; 260 gives 0x238 and swaps two temporaries' slots); `CPixelFormat format(8, 8, 8, 8)` is the header's inline
  four-long constructor (no -1 store before Initialise).

## Header change (HEADERS/engine/CCountedPointer.h, add-only)
Two scaffolding opt-ins in the existing NF225 `_SIZE_BODY` block (its umbrella `#if` gains the two macro names; nothing else moves):
`FABLE_RETAIL_CCOUNTEDPOINTER_CTEXTURE_SHAREDATA_SIZE_BODY` and `FABLE_RETAIL_CCOUNTEDPOINTER_CTEXTURE_ASSIGN_SIZE_BODY` -- explicit specializations of the header's
own default ShareData / operator= bodies for CCountedPointer<CTexture> under `optimize("s", on)` (Fidelity: scaffolding, not retail).
Why: the row expands operator= at both sites (as retail does) and VC7.1 still emits each expanded inline as a pick-any COMDAT. Without the opt-ins the copies of
ShareData (67 v retail 38 bytes at 0x0042913A), operator= (72 v 23 at 0x00429A62) and ReleaseData (53 v 53, different order, at 0x0041BB30) differ from their owners,
and the post check holds the row (NF532-4, 3 holds: first gate pass, not kept). With them, and FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA for ReleaseData (the owner
0x0041BB30's own define, no pragma), all three copies are byte-equal with equal relocation targets.
The three conditions of the 2026-11-20 size-pragma rule:
- the row's own body grades the same with the macros removed (measured: EQ 560 / 560 both ways) and only those COMDATs change;
- the owner rows set the same pragma themselves: 0x00429A62 (`#pragma optimize("s",on)`, Leaf `??4?$CCountedPointer@VCTexture@@@@QAEAAV0@ABV0@@Z`) and 0x0042913A
  (`#pragma optimize("s",on)`);
- the block already ends with `optimize("", on)`; the row carries no row-head optimize pragma.
Ownership of 0x0042913A by address: retail 0x00429A62 calls 0x0042913A, which calls 0x0041BB30 = ReleaseData<CTexture>; the table already binds
`?ShareData@?$CCountedPointer@VCTexture@@...` there (witness 00429a62). Its self_symbols line is still the stand-in `?ShareData@CCPtr@@QAEXPAXPAJ@Z` (flag, RN70-1).
Includer proof (evidence/PPID_includers.txt, PPID_diff_recheck.txt): 17,806 landed sources / tests include the header; 17,795 preprocess identically; 11 differ only in
the include-tree path that `__FILE__` expands to inside header assert macros (each re-run with the path normalised: same); the run row is the positive control (DIFF).
The 17,795 "same" lines were dropped from the evidence file to keep it under the land_check size screen (count and md5 of the list kept).

## Table (TABLE_CHANGES.tsv)
3 deletes of made-up binder lines (`??ACPictureMap@@...` 005698a0, `?Reset@CTexturePointer@@...` 005669c0, `?find@CPictureMap@@...` 00566f00; all witness 0055fc90) and
2 adds (the std::map operator[] spelling = the Leaf of landed row 0x005698A0; the tree find<long> spelling = the self of 0x00566F00; both witness 0055fc90).
The made-up `?GetSaveDir@@YI?AVCWideString@@XZ` line at 0x0041A5B0 stays: its witness is another row (0055ea80).

## Gates (evidence/)
- Non-strict RELOCATION_MATCH PASS at head, new, after. Strict: HEADER_POLICY -> RELOCATION_MATCH PASS (6 SHARED_HEADER_AVAILABLE warnings gone; one RELOC_NAME label
  warning for 0x005698A0's catalog label).
- relsym 0 problems (HEAD had 1); pk (main tables + run): 10 EQ, 0 NEQ (HEAD: 1 EQ, 2 NEQ -- the two stand-in bodies); postsim 0 holds; purity genuine; passchk 0 bad;
  ppcheck same; vtgate2 / vtmi OK; land_check pre PASS and rest PASS (REL=nf311); witness: 2 table lines and leaves reproduced, 0 rows with a missing pair
  (the first pass had 1 missing pair: the tree find<long> add line, now in TABLE_CHANGES.tsv).
- Tracker (main, fresh before): 0055fc90 split_fixable -> agree_pdb; 00566f00 split_unknown -> agree_std; 005698a0 split_fixable -> agree_pdb.
- Test unchanged (a self-contained model of the old body).

## Inferred, not proven
- The buffer size 262 (any size from 261 to 262 gives the frame; 262 is CFrontEndManager::GetProfileNames' size).
- That retail's source used `CPixelFormat(8,8,8,8)` rather than a default-constructed object (the default constructor's -1 store is absent in retail).
- That find / Reset were visible bodies (the `_NOINLINE` opt-ins) rather than opaque calls: only the visible-body form was compiled; it matches.

## Not clean / flags
- 0x005669C0's self is still the stand-in `?Reset@CCountedPointer_0041bd80@@QAEXPAX@Z` (witness other-spelling pair); 0x0042913A's self is a stand-in (above).
- `??_7CSurface@@6B@` 0x0122F84C has no self line (witness no_self pair; as at HEAD).
