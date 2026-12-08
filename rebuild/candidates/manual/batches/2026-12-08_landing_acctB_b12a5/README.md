# B12A run-5 landing, 2026-12-08 (Account B): 0x00CD3DA4 re-port and 0x00D6D080

**0x00CD3DA4 vector<CScriptGameResourceObjectScriptedThingBase>::resize(size_type), re-port of a landed row (nf135 remedy).** The old source
was a strong explicit specialisation of a row-local vector model; linked beside any row that instantiates the shared header's one-argument
resize it gave LNK2005 (with 0x00D6D080, and already at HEAD with 0x00CBFB7D / 0x00D347B0 / 0x00D3A050 / 0x00E16E00 / 0x00E17320). The new
source uses the shared headers (engine/CCountedPointer.h, engine/CScriptGameResourceObjectScriptedThingBase.h, stlport/fable_containers.h;
existing opt-ins only), an nf86/nf88 anonymous-namespace address helper (`Fidelity: scaffolding, not retail`) so VC7.1 emits the header's
inline resize(n) out of line, and `optimize("y",off)` / `optimize("s",on)` after the includes (end-of-TU instance mode, NF409; the same
pragmas the landed WB_Guard rows 0x00E16E00 / 0x00E17320 use). RELOCATION_MATCH + test PASS (a mutant fails), Selection Any. B12A link-tested
the new object with 0x00D6D080 (both orders) and with all eight users: no duplicate symbols.
Recheck of the users on the new tree (`recheck_strict.log`, `recheck_headerpolicy_rows.log`): 0x00CBFB7D, 0x00E16E00, 0x00E17320,
0x00D347B0 RELOCATION_MATCH PASS strict; 0x00EB6A00, 0x00D361F0, 0x00D3A050 RELOCATION_MATCH PASS (their strict HEADER_POLICY comes from
their own local models, unchanged by this landing). Debt for A: 0x00D347B0 and 0x00D3A050 emit 44-byte /O2 resize(n) copies that differ
(already so at HEAD).

**0x00D6D080 NScript::CQ_HangingTreeEvilScript::Introduction.** RELOCATION_MATCH + test PASS (strict, clean), 6 grades: the existing
FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31 opt-in plus RESIZE_VALUE_DECL_ONLY / MAP_INDEX_DECL_ONLY / TREE_MERASE_DECL_ONLY, and an add-only
`FABLE_RETAIL_CQ_HANGINGTREEEVIL_INTRODUCTION` declaration in engine/CQ_HangingTreeEvilScript.h (Ego_r + FableWin), rebuilt on the current
header (T1B1's WATCHFORMISSIONEND kept). Line 2 `// Revisit: inline-depth`. `// Pick-any:` lines: its 121-byte resize(n) copy (only in
.debug$F) differs from 0x00CD3DA4 -- not leaf-bound, bound at HEAD: debt (2026-11-21 rule); the full build keeps the first object's copy,
and address order puts 0x00CD3DA4 first -- plus the existing shared-header debt copies.
