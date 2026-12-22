# ACTIVESCRIPT
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 00cb9840 `CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase>, ..>::LowerBound`: already its self, unchanged; 00cb7bc0 and 00cb8170 bind it.

## Rows
- 00cb88b0 CScriptBase::OnScriptedEntityDeactivated: in B4's B_STRONG_13 (p9_b4/k_s13), recipe sr/SR3/recipes/00cb88b0.cpp. Do not build it again. Its copy of the home is IDENTICAL (read).
- 00cb8960 CScriptBase::OnScriptedEntityActivated: recipe sr/SR3/recipes/00cb8960.cpp. It graded in SR3's own tree, but does not compile on the landed headers (screen SRC_FAIL): two opt-ins were left out of B_STRONG_HDR_1.

## Needed in the second header kit
- FABLE_RETAIL_CENTITYSCRIPTBINDINGBASE_PUBLIC_CREATE: wider access of CEntityScriptBindingBase::CreateActiveEntityScript. The PDBs have the method protected (MAE, read), so the honest form is a friend declaration for CScriptBase, not a public one.
- FABLE_RETAIL_CVECTORMAP_FIND_LAST_LOCAL in engine/CVectorMap.h.

## Homes that must take their names with 00cb8960
- 00cba190 `CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> >::LowerBound`
- 00cbc850 `std::vector<std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > >::_M_insert_overflow` (claimed B4)
- 00cbdef0 `std::sort<..>` over the same pair; its binders 00cbdfd0 and 00cbe010 follow.
- 009e6530 is called as `CCharString::operator<`, its self is FastCompare; both are PDB names. 35 landed rows already bind operator< there (read), so this row adds nothing new and need not wait for it.
Full spellings in rows.tsv (`callee home`).

## Settled
- Follow-up from 00cb88b0: 00f359f0 is `CSpawnedFuncBase::SetFuncAsPaused(bool)` in the PDB; its self is a placeholder. Free, no claim.
- 004afb00 004afa60 004b26b0 bind the two callers right.

STATUS: WAITS (00cb88b0: B_STRONG_13; 00cb8960: second header kit, then the three home respells)
