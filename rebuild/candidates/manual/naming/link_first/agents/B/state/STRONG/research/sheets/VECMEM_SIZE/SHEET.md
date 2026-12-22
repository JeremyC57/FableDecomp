# VECMEM_SIZE: three vector members under stand-in names (004CD9D0, 0065E412, 0066ECBE) and their one caller each
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names (full symbols in rows.tsv)
- 004CD9D0 `_Vector_base<unsigned long>(n, a)` -> `_Vector_base<CCharString>(n, a)`: its only call is 0057FCEB in vector<CCharString>::vector(size_type) 0057FCDD, landed, which binds that name (read).
- 0065E412 (SValue8 stand-in) -> const `CVectorMap<unsigned long,CSoundPair>::LowerBound`: only caller CSoundMap::GetPSoundPair 0065FBA4; FableWin.pdb has the QBE overload (read); 12-byte entries fit CSoundPair (8 bytes, Ego_r.pdb).
- 0066ECBE (CTCEnemy_SetFaction stand-in) -> the fill constructor of vector<const NHeroInformationScreens::CBase*>: calls 0066EC8A, landed as that vector's sized base constructor, then 0066EC31 = fill_n, stores the finish, `ret 0Ch`; only caller 0066EAB7, the screen manager's constructor (all read).
## Rows to edit (6; recipe text and opt-ins in rows.tsv)
1. 004CD9D0: element only. 0057FCDD: base constructor declared only (form of landed 00D38F30); its size-mode copy would differ from the speed-mode home.
2. 0065E412: explicit instantiation of the shared const LowerBound under optimize("s"), count first. 0065FBA4: engine/CSoundMap.h; the body must stay visible, a declaration makes the compiler re-read the key (row comment).
3. 0066ECBE: explicit instantiation of the fill constructor. 0066EAB7: std::vector with FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE (body visible, not expanded).
## Decisions
- 0066EC31 is HELD by A. Its self says fill_n<unsigned long*,..>; the right instance is `fill_n<const CBase**, unsigned int, const CBase*>`, as landed 0066ED1D binds it (read). 0066ECBE uses that name at once; the binding line exists already.
- With FILL_N_FASTCALL the shared fill_n body is visible and may be expanded in 0066ECBE and 0066EAB7. If so, add a declaration-only specialization for this pointer type in the row (as the header does for CComponent*, 0048514C), not a header edit.
- 0066EAB7 keeps its local CManager: engine/NHeroInformationScreens_CManager.h pads the last members.
## Compare before the build (compare.tsv, 47 lines)
- The 31 rows that define `_Vector_base<unsigned long>` leave this name: nothing to compare; the binding table has no line for that spelling.
- 13 other rows already define `_Vector_base<CCharString>(n, a)` and join the home's name: 007ACEA0 007AE0C0 007AEBE0 009CD620 00A8B990 00E54CA0 00F0CA60 0121A460 0121A4F0 0121A580 01228D00 01228D40 01228D80. All are speed mode (read). Each against the home, 56 bytes. If the shared-header ones differ from the row text in the same way, take the shared instantiation for the home.
- 0065FBA4 and 0066EAB7 emit copies in size mode, like their homes.

STATUS: READY TO TRY (compile the 6 rows; comdat_cmp of the 13 `_Vector_base<CCharString>` copies)
