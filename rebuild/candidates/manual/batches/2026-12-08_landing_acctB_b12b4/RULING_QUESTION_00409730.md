# 0x00409730 CUserProfileManager::VerifySignature -- BLOCKED for a coordinator / owner ruling (B12B run 2)

Ready: v/v6.cpp grades RELOCATION_MATCH (/GS; 3 grades: v4, v5, v6). payload.json + oracle.tsv written (addmatch.py), vland
strict self-check RELOCATION_MATCH PASS, behaviour test 00409730_test.cpp PASS (checked it can fail).

## The ruling needed
The match needs FableWin's statement `if (!GUseSaveGameSignatures) return true; else { ... }` (FableWin 0x01884838: `movzx eax,
byte ptr [?GUseSaveGameSignatures@@3_NA]`; the dead `jmp 0x01884BF3` after the return is the else) with the global spelled
`const bool GUseSaveGameSignatures = true;` in the row source.
- Name: proven (FableWin.pdb ?GUseSaveGameSignatures@@3_NA, Ego_d PUB32 -- two PDB sets).
- Constness in release: INFERRED. Ego_r.pdb has no such symbol and retail never loads it, so the release build saw a constant
  (or the statement was compiled out). No source states which.
- Effect: VC7.1 folds the test, but the extra flow-graph block changes the budget inliner's site order, so the in-loop
  `return false` calls ~CDiskFileWin32 0x00401630 and cross-jumps into retail's single false block 0x00409B34.
- Both spellings match: with the `else` (FableWin's shape, used) and without it.
- Without the statement the best is the FableWin-shaped v1 at 1152 v 1078 (in-loop exit keeps an inline ~CDiskFileWin32 and
  its own epilogue; the earlier nested-if draft h0 is 1154 and contradicts FableWin's separate returns).
Question: is a release-constant spelling of a debug global named in FableWin/Ego_d an acceptable evidenced form, or an Inferred
device (then the row stays open at 1152)?

## Other points for the landing
- vland WARN RELOC_NAME: ??1CAFile@@UAE@XZ -> 0x0099A300 labelled ~CBaseClassNonCopyable. 0x0099A300 is an ICF fold (kept
  ~CBaseClassNonCopyable; fold_list.tsv already lists ~CActionBase / ~CActionTurnToFacePosition there); engine/CAFile.h's
  FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY note names 0x0099A300 as ~CAFile's folded retail body, and landed rows 0x004FBDE0 /
  0x006F92A0 use the same opt-in. A fold_list.tsv line for ??1CAFile@@UAE@XZ would clear it. (Without the opt-in, v5, the
  header-implicit ~CAFile copy is a NEQ pick-any copy instead.)
- Pick-any NEQ, not leaf-referenced: ??0?$CArray@D@@QAE@I@Z bound to 0x00410F30, but landed 0x00410F30 is vector<signed char>(n)
  (77 bytes) and the copy here is the 19-byte CArray<char>(n) wrapper -- that binding looks wrong (folded body); decide.
