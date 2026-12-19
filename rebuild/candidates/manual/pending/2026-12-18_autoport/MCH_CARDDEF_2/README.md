# MCH_CARDDEF_2: CRegionScriptDef::operator= gets its real address; 0x007D79C0 respelled CCardDef::operator= (missing-code kit)

Main's ruling (2026-12-19) on a one-name-one-address clash: `??4CRegionScriptDef@@QAEAAV0@ABV0@@Z` was landed at 0x007D79C0, but the real
CRegionScriptDef::operator= is 0x00F29F70.

| Address | Change | Grade (local) |
|---|---|---|
| 0x00F29F70 | new row CRegionScriptDef::operator= (Option S thin row of the CScriptDef::operator= 0x00F2A250 TU) | RELOCATION_MATCH |
| 0x007D79C0 | respelled CCardDef::operator= `??4CCardDef@@QAEAAV0@ABV0@@Z`; same bytes, now the implicit operator= on engine/CCardDef.h (pick-any); source and test renamed to CCardDef_operator_007d79c0 | RELOCATION_MATCH |

## Evidence
- 0x00F29F70: FableWin S_GPROC32 `??4CRegionScriptDef` (register_defs.obj). Its only reference is the tail jump of the landed CRegionScriptDef::Copy 0x00F29F60,
  and reloc_bindings.tsv already binds the spelling here. It copies the four longs +0x3C..+0x48 (RandomVillagerMax, RandomGuardMax, RandomBanditMax, RegionDangerLevel).
  The thin row includes the 0x00F2A250 TU, which defines FABLE_RETAIL_CREGIONSCRIPTDEF_IMPLICIT_ASSIGN and the inline CRegionScriptDef Copy / Alloc block;
  the Copy row's own TU declares operator= out of line and does not emit it.
- 0x007D79C0: the FableWin CCardDef trio is ~CCardDef 0x007D7950 / operator= 0x007D79C0 / CCardDef() 0x007D7A00 (labels_chunk660). Ego_r CCardDef is
  72 bytes: the parent def base plus exactly two longs, CardName and CardVal. Nothing references it.

## Vtables
- VT_ACCEPT.tsv: the thin row's object carries the parent's no-RTTI ??_7CRegionScriptDef / ??_7CScriptDef. vtnortti reads every slot OK (logs/).

## Binders of the old spelling (item 4 of the ruling)
- None at 0x007D79C0. reloc_bindings.tsv's one `??4CRegionScriptDef` line already binds 0x00F29F70 (from 0x00F29F60), and no landed source calls
  0x007D79C0. Two landed sources only mention the address in comments: CCardDef_CCardDef_007d7950.cpp line 10 ("the implicit operator=
  0x007D79C0") and CFrontEndDef_operator_00432e60.cpp line 9 ("as in the landed 0x007D79C0"). Both still read correctly.

## Headers
- No header changes. Both operator= rows are now the class's implicit assignment on the shared headers (engine/CCardDef.h), with the def opt-ins of NUISystem::CUIDef::operator= 0x00631720. An internal helper takes the operator's
  address, so the TU emits it as a pick-any COMDAT; this is the existing 0x0067C490 pattern.

## Caller row 0x004FA1A8 (owner swap; main's ruling 2026-12-19, option A: a declaration edit, no rule 3 slot)
MC4_CARDDEF_1 stopped at the strong-definition pre-check: the landed vector<CCardDef>::resize row 0x004FA1A8 (a size-mode TU) carried a 33-byte implicit
`??4CCardDef` copy referenced from its own `__copy` copy, against the 63-byte home 0x007D79C0. This kit adds one line to that row,
`#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE` (the existing declaration-only erase(first, last) opt-in of stlport/fable_containers.h; chunk 773
precedent, row 0x00671600; 145 landed rows define it), with its evidence comment. The strict header policy of the regrade also asks for a header port: the row's local
CDefString / CCardDef models (and its `#pragma pack` around them) give way to the shared engine/CDefString.h and engine/CCardDef.h with the def opt-ins
of the home 0x007D79C0; every comment line of the landed row is kept.
- Retail: resize calls erase 0x004FA1F0 out of line (call at 0x004FA1C9) and never calls CCardDef::operator=; erase calls __copy_ptrs 0x004FA22C, which
  expands the assignment (call 0x00431ED0 CParentDefClassBase::operator=, then the two longs).
- Row grade: RELOCATION_MATCH, 72 bytes, as before; test unchanged.
- Link items of the 0x004FA1A8 object before: pick-any `?erase@?$vector@VCCardDef@@...` (52 bytes, pk NEQ against its home 0x004FA1F0, leaf-referenced),
  `??$__copy@PAVCCardDef@@PAV1@H@std@@...` (50), `??4CCardDef@@QAEAAV0@ABV0@@Z` (33 against the 63-byte home), `??$__destroy_aux@PAVCCardDef@@...` (26),
  `??$_Destroy@PAVCCardDef@@...` (24), and the unreferenced __copy_ptrs / __destroy / _Destroy<CCardDef> / tag constructors.
- After: none of those. The object defines the leaf and the unreferenced one-line begin / end / size only; the erase call is an external bound to
  0x004FA1F0 (the reloc_bindings.tsv line `?erase@?$vector@VCCardDef@@... 004fa1f0 004fa1a8` already exists).
- No home changes selection or body. No other landed row relies on this object's copies: no `emitter:` or PK_DEBT line names 0x004FA1A8.
- 0x0067C490 (in MC4's first build of this kit) is not here: its rename landed with MC4_MISC_1.

## Landing
- Base commit: see logs/GATED_AT.txt.
- Queue subject: `land: MCH_CARDDEF_2, CRegionScriptDef::operator= lands at its real address 0x00F29F70, 0x007D79C0 is respelled CCardDef::operator=, and vector<CCardDef>::resize calls erase out of line as retail does (missing-code kit MCH_CARDDEF_2)`
- Body: `The landed 0x007D79C0 carried ??4CRegionScriptDef, but it is the operator= of the FableWin CCardDef trio (between ~CCardDef and the ctor; parent base plus CardName / CardVal). The real CRegionScriptDef::operator= is 0x00F29F70, the tail jump of the landed Copy, now an Option S thin row of the 0x00F2A250 TU. The size-mode caller row 0x004FA1A8 defines the existing declaration-only erase opt-in, so its object no longer carries a different 33-byte copy of CCardDef::operator= (same 72 bytes, test unchanged). Built by MC4, finished by MCH.`
