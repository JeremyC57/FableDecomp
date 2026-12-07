# runs/sv: the CTCInventoryStats vftable slots 9 / 12 / 30 / 33 / 77 and NHeroInformationScreens::CBase::Copy

Six rows. Four are full ports onto the shared headers and pass strict headers + strict leaf. Two are narrow respells that fail strict headers
exactly as at HEAD. All six grade RELOCATION_MATCH / MATCH with the test PASS (evidence/GRADES.txt). No header changed. The run makes the
selves of 0x005CD2FE's primary vftable PDB-spelt, so runs/sd's vtmi can pass. It lands first.

| row | what | self old -> new | kind |
|---|---|---|---|
| 0x005D8797 | `CTCInventoryStats::OnItemSelected(long, bool&)`: `*handled = false` (slot 33) | `_Clear@8` -> FableWin `?OnItemSelected@CTCInventoryStats@@UAEXJAA_N@Z` (one PDB) | port, strict |
| 0x005CDC1C | `CTCInventoryStats::Copy(const CTCBase&)` (slot 12) | `?Copy@CTCInventoryStats@@UAEXPBUCTCInventoryBase@@@Z` -> Ego_r + FableWin `UAEXABVCTCBase@@@Z` | port, strict |
| 0x005CCF86 | `CTCInventoryStats::OpenInventory()` (slot 30) | `QAEXXZ` -> Ego_r + FableWin `UAEXXZ` | port, strict |
| 0x005CDCCB | `CTCInventoryStats::FrameUpdate()` (slot 9) | `?FrameUpdate@CTCInventoryStats@NInventory@@QAEXXZ` -> Ego_r + FableWin `?FrameUpdate@CTCInventoryStats@@UAEXXZ` | narrow port |
| 0x005CD074 | `CTCInventoryStats::ConstructScreen(CComponent*)` (slot 77) | NInventory-scoped QAE -> Ego_r + FableWin `?ConstructScreen@CTCInventoryStats@@UAEPAVCComponent@NUISystem@@PAV23@@Z` | narrow port |
| 0x0066E7A6 | `NHeroInformationScreens::CBase::Copy(const CBase&)`: `ret 4` | shared placeholder `?Hook@T@@QAEXH@Z` -> Ego_r + FableWin `?Copy@CBase@NHeroInformationScreens@@QAEXABV12@@Z` | respell, strict |

- **Ports.** 0x005CDC1C / 0x005CCF86 / 0x005D8797 use engine/CTCInventoryStats.h on the complete-method NInventory_CTCInventoryBase.h set
  of ~CTCInventoryBase 0x005C00A0, plus `FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE`, which avoids the `_PDEF` redeclaration.
  - **Copy:** the screen base is reached through a pointer conversion inside the branch. This gives retail's null-checked
    `neg ; sbb ; and` with the argument load after `mov ebx,ecx`. Declared outside the branch, the load was hoisted. CBase::Copy comes from
    NHeroInformationScreens_CBase.h ORIGINAL_MEMBERS_PASS22.
  - **OpenInventory:** the 0x0058578B corners form (`C2DBoxF _CORNERS_FORCEINLINE`, CInventoryDef MeshAreaTLPos / MeshAreaBRPos).
    engine/C2DVector.h must come before C2DBoxF.h: otherwise cl gives C2511 and clang does not catch it.
- **Narrow ports (0x005CDCCB, 0x005CD074).** The row-local class leaves namespace NInventory, and the method is declared virtual; the vptr
  takes the +0x00 word that `_pad00[4]` held. The leaf disassembly, every relocation and every pick-any copy are identical to the HEAD object.
  Each fails strict headers exactly as at HEAD (HEADER_POLICY), in no new way.
- **0x0066E7A6.** Retail's only two references to it are the calls at 0x005CDC4B (Stats Copy) and 0x005F3DF2 (Abilities Copy), each on the
  +0x130 screen-base subobject. Both PDBs carry the public non-virtual `Copy(const CBase&)`.
- **pk vs HEAD** (evidence/pk_new_*.tsv): no new NEQ. The NEQ copies of 0x005CDC1C (HasTC / LowerBound, F44-1), 0x005CDCCB and 0x005CD074 are
  byte-identical to the HEAD object's (symeq, evidence/NEQ_COPIES_vs_HEAD.txt).
- **relsym:** one problem, `?v00@CActionParam@NUISystem@@UAEXXZ` UNDEF in 0x005CD074. It is identical at HEAD (the narrow model's inline
  CActionParamState vftable), as is that object's vtmi BAD on the CActionParam / CActionParamState tables.
- **TABLE_CHANGES:** two deletes, the old models' made-up binders `?Copy@CBase@NHeroInformationScreens@@UAEXPBV12@@Z` (0066e7a6, witness 005cdc1c)
  and `?OpenInventory@CTCInventoryBase_Stats@@QAEXXZ` (005bd4ea, witness 005ccf86). The census finds no other landed object referencing either.
- relabel: 0x005CD074 to class CTCInventoryStats; 0x0066E7A6 to NHeroInformationScreens::CBase::Copy.
- **T3:** none keyed here. nf302's 0x005BD4EA line names binder 005ccf86 in its text (no 0x prefix, so it holds nothing). Its 005c2f27
  binder remains.
- land_check pre (stock) stops only at the DEF45 claim line; lcrest PASS.
