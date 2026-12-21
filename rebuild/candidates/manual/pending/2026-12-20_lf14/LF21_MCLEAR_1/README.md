# LF21_MCLEAR_1: Two vector _M_clear bodies take STLport's protected _M_clear spelling their callers bind, and the two callers that spelt it public are respelt

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_MCLEAR_1.tsv`, `logs/edits.patch`). Built at fca37aa2b9. Gated at fca37aa2b9: `KIT_LF21_MCLEAR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x004773CE `?_M_clear@?$vector@VCEngineLocalDetailLayerDef@@V?$allocator@VCEngineLocalDetailLayerDef@@@std@@@std@@IAEXXZ` (was `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z`), 0x004EB80E `?_M_clear@?$vector@VCMultiStaticMeshEntryDef@@V?$allocator@VCMultiStaticMeshEntryDef@@@std@@@std@@IAEXXZ` (was `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z`).

**Headers.** none. Explicit instantiations of stlport/fable_containers.h vector::_M_clear with the identical-copy opt-ins (the LF21_VECDTOR_1 form); two binder respells move a row-local model's _M_clear declaration under protected.

**Source list.** GEN3 AGENT_ROWS (coordinator 2026-12-21) _Vector_base::dtor rows 0x004773CE / 0x004EB80E; ruling (b) (EXTRA_RULES "vector::_M_clear access"): the protected IAE spelling, fable_containers.h declares _M_clear protected.
**Evidence per address.** 0x004773CE: binders 0x004772A7 (IAE) and 0x00479BB2 (QAE), callee __destroy_aux<CEngineLocalDetailLayerDef*> 0x00450A90. 0x004EB80E: binders 0x004EB6E7 (IAE) and 0x004EE137 (QAE), callee __destroy_aux<CMultiStaticMeshEntryDef*> 0x004DA655 (curbind, current sha). Each is a ~vector twin; its own callers place _M_clear here.
**Binder respells.** 0x00479BB2 / 0x004EE137 (_M_insert_overflow) moved `void _M_clear();` from public to the model's protected section (a member calls it), so they reference the IAE spelling; leaves unchanged (RELOCATION_MATCH before and after); no made-up binder of these two addresses is left.
**Left out.** 0x00473023 (vector<CEnvironmentThemeDef>::_M_clear): both binders (0x00472EDA ?_M_clear@CEnvironmentThemeDefVector@@QAEXXZ, 0x00477169 ?_M_clear@?$vector@VCEnvironmentThemeDef@@@std@@QAEXXZ) use made-up row-local classes (a non-std class, and a one-argument vector whose own self would need respelling), so a same-kit binder respell is a larger edit; held.
**Rows.** Both rows grade RELOCATION_MATCH (try at HEAD), no NEQ copy.
**Home changes:** none. **Header changes:** none.

**Link items cleared (4).** group 1 collision definers removed: ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z loses 0x004773CE / 0x004EB80E; their binders 0x004772A7 / 0x004EB6E7 resolve; the QAE binders 0x00479BB2 / 0x004EE137 respelt to IAE.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 004773ce split_unknown -> agree_std; 004eb80e split_unknown -> agree_std.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Two vector _M_clear bodies take STLport's protected _M_clear spelling their callers bind, and the two callers that spelt it public are respelt, 4 rows, 2 tracker moves (LF3 kit LF21_MCLEAR_1)`
- Body: `Two vector clear helpers take STLport's protected _M_clear name, which their callers already use, and the two callers that spelt it public now spell it as STLport does. Built at fca37aa2b9: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
