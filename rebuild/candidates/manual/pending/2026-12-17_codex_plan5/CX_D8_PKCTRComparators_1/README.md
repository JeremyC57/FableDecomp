# CX_D8_PKCTRComparators_1

Base: 60b6fec959b56b9b5304715eb83f9bacd7f09e62

## Scope

Slots 0 through 3 distinguish item comparison from comparison with a probe key. The CListItem getter thunks select different keys. The pooled resource rows include the existing libpk/CPooledResource.h. Two index adapters compare driver and sample nodes.

Pass 33 g19 declined 00c24d10, 00c24d40, 00c24d60, 00c24d80, 00c24e70, 00c24ea0, 00c24ec0 and 00c24ee0 for exchanging placeholders. These now identify PKCTRKeyedList over CPooledResource and CSoundControl respectively and use GetIndexSlot. The individual getter, table and role evidence is below.

Header claims: none. No header or filename changes. All staged paths replace existing sources or tests. DECISIONS.tsv records the full decorated names checked before editing. PROOF.tsv gives the old and new self for every owner.

## Evidence

These are descriptive entries under PLAN5. No direct PDB or RTTI attribution is claimed. The basis column identifies the supporting source. LABELS.tsv carries the readable labels and DESCRIPTIVE.tsv carries the evidence classification.

| Address | Label | Basis | Reason |
| --- | --- | --- | --- |
| 00c09d20 | `PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetSecondaryKey>::IsEqual` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b1b78 and 012b1d98 slot 0 perform equality of two stored keys. Slots 11 to 15 match PKCTRList<CListItem> at 012b1bc0. CItemDispatcher::RunAllItems 00c10400 builds this list. The key getter is virtual slot 1 via 0043e430. |
| 00c09d50 | `PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetSecondaryKey>::IsLess` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b1b78 and 012b1d98 slot 1 perform unsigned ordering of two stored keys. Slots 11 to 15 match PKCTRList<CListItem> at 012b1bc0. CItemDispatcher::RunAllItems 00c10400 builds this list. The key getter is virtual slot 1 via 0043e430. |
| 00c09d70 | `PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetSecondaryKey>::IsKeyEqual` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b1b78 and 012b1d98 slot 2 perform probe equality against an item key. Slots 11 to 15 match PKCTRList<CListItem> at 012b1bc0. CItemDispatcher::RunAllItems 00c10400 builds this list. The key getter is virtual slot 1 via 0043e430. |
| 00c09d90 | `PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetSecondaryKey>::IsKeyLess` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b1b78 and 012b1d98 slot 3 perform unsigned probe ordering against an item key. Slots 11 to 15 match PKCTRList<CListItem> at 012b1bc0. CItemDispatcher::RunAllItems 00c10400 builds this list. The key getter is virtual slot 1 via 0043e430. |
| 00c0a010 | `PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetKey>::IsEqual` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b1c40 and 012b1d50 slot 0 perform equality of two stored keys. Slots 11 to 15 also match PKCTRList<CListItem> at 012b1bc0. Constructor 00c0a6d0 builds this list alongside 012b1b78. This specialization uses getter slot 0 via 0043e420. |
| 00c0a040 | `PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetKey>::IsLess` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b1c40 and 012b1d50 slot 1 perform unsigned ordering of two stored keys. Slots 11 to 15 also match PKCTRList<CListItem> at 012b1bc0. Constructor 00c0a6d0 builds this list alongside 012b1b78. This specialization uses getter slot 0 via 0043e420. |
| 00c0a060 | `PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetKey>::IsKeyEqual` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b1c40 and 012b1d50 slot 2 perform probe equality against an item key. Slots 11 to 15 also match PKCTRList<CListItem> at 012b1bc0. Constructor 00c0a6d0 builds this list alongside 012b1b78. This specialization uses getter slot 0 via 0043e420. |
| 00c0a080 | `PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetKey>::IsKeyLess` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b1c40 and 012b1d50 slot 3 perform unsigned probe ordering against an item key. Slots 11 to 15 also match PKCTRList<CListItem> at 012b1bc0. Constructor 00c0a6d0 builds this list alongside 012b1b78. This specialization uses getter slot 0 via 0043e420. |
| 00c24d10 | `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsEqual` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b3bf8 and 012b3ec8 slot 0 perform equality of two stored keys. CSoundEventSet.h models 012b3ec8 as PKCTRList<CPooledResource>. Activate 00c26560 inserts into that set. Slot 0 of CPooledResource is GetIndexSlot at 00c26740. |
| 00c24d40 | `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsLess` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b3bf8 and 012b3ec8 slot 1 perform unsigned ordering of two stored keys. CSoundEventSet.h models 012b3ec8 as PKCTRList<CPooledResource>. Activate 00c26560 inserts into that set. Slot 0 of CPooledResource is GetIndexSlot at 00c26740. |
| 00c24d60 | `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsKeyEqual` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b3bf8 and 012b3ec8 slot 2 perform probe equality against an item key. CSoundEventSet.h models 012b3ec8 as PKCTRList<CPooledResource>. Activate 00c26560 inserts into that set. Slot 0 of CPooledResource is GetIndexSlot at 00c26740. |
| 00c24d80 | `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsKeyLess` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b3bf8 and 012b3ec8 slot 3 perform unsigned probe ordering against an item key. CSoundEventSet.h models 012b3ec8 as PKCTRList<CPooledResource>. Activate 00c26560 inserts into that set. Slot 0 of CPooledResource is GetIndexSlot at 00c26740. |
| 00c24e70 | `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::IsEqual` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b3c40 and 012b3f10 slot 0 perform equality of two stored keys. CSoundEventSet.h places 012b3f10 at +0xd8. Both CSoundEvent::Initialise 00c21c20 and CSoundEventGroup::Initialise 00c29f70 insert there. CSoundControl describes their shared GetIndexSlot protocol. |
| 00c24ea0 | `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::IsLess` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b3c40 and 012b3f10 slot 1 perform unsigned ordering of two stored keys. CSoundEventSet.h places 012b3f10 at +0xd8. Both CSoundEvent::Initialise 00c21c20 and CSoundEventGroup::Initialise 00c29f70 insert there. CSoundControl describes their shared GetIndexSlot protocol. |
| 00c24ec0 | `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::IsKeyEqual` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b3c40 and 012b3f10 slot 2 perform probe equality against an item key. CSoundEventSet.h places 012b3f10 at +0xd8. Both CSoundEvent::Initialise 00c21c20 and CSoundEventGroup::Initialise 00c29f70 insert there. CSoundControl describes their shared GetIndexSlot protocol. |
| 00c24ee0 | `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::IsKeyLess` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b3c40 and 012b3f10 slot 3 perform unsigned probe ordering against an item key. CSoundEventSet.h places 012b3f10 at +0xd8. Both CSoundEvent::Initialise 00c21c20 and CSoundEventGroup::Initialise 00c29f70 insert there. CSoundControl describes their shared GetIndexSlot protocol. |
| 00c3af40 | `CDriverIndexComparator::EqualValue` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b5530 and 012b5578 slot 0 perform equality of two stored keys. CBankProcessor 00c2e0c0 builds the driver map at +0x0c via 00c3abf0. Getter 00c3ab20 returns the index field at +4 in the pointer/index pair. |
| 00c3af70 | `CDriverIndexComparator::LessValue` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b5530 and 012b5578 slot 1 perform unsigned ordering of two stored keys. CBankProcessor 00c2e0c0 builds the driver map at +0x0c via 00c3abf0. Getter 00c3ab20 returns the index field at +4 in the pointer/index pair. |
| 00c3af90 | `CDriverIndexComparator::EqualKey` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b5530 and 012b5578 slot 2 perform probe equality against an item key. CBankProcessor 00c2e0c0 builds the driver map at +0x0c via 00c3abf0. Getter 00c3ab20 returns the index field at +4 in the pointer/index pair. |
| 00c3b4d0 | `CSampleIndexComparator::EqualValue` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b5608 and 012b5650 slot 0 perform equality of two stored keys. CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. Add 00c3b0e0 inserts SSampleIndexNode. Getter 00c3b0b0 reads its +4 key. |
| 00c3b500 | `CSampleIndexComparator::LessValue` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b5608 and 012b5650 slot 1 perform unsigned ordering of two stored keys. CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. Add 00c3b0e0 inserts SSampleIndexNode. Getter 00c3b0b0 reads its +4 key. |
| 00c3b520 | `CSampleIndexComparator::EqualKey` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | 012b5608 and 012b5650 slot 2 perform probe equality against an item key. CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. Add 00c3b0e0 inserts SSampleIndexNode. Getter 00c3b0b0 reads its +4 key. |

## Local checks

- Checked 22 decisions against pending decisions and owner rows. No unresolved decision failures. Applied whole-token maps in scratch. Checked 44 replacement files against base and staged SHA-1 values. Placeholder, assembly, include and header regression checks passed.
- VC7.1 RTM 13.10.3077, catalog flags and retail SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8. Rechecked with includers and strict leaf, all with strict headers. 0 MATCH and 22 RELOCATION_MATCH. All 22 tests passed.
- Whole-object rename comparison passed on 22/22 owners. 0 unchanged-self owners also passed leafeq. Maps are owner-specific. Local labels were regenerated by lmap.
- Compared HEAD and staged objects with pk_all including vtable reachability. Zero gained NEQ copies. No object defines a vftable, so vtgate2 and VT_ACCEPT do not apply.
- Tracker dry run with staged files, self, binding and descriptive changes produced 22 moves via mv.py. 22 standin → agree_descriptive. No new split, loss of agreement, spelling gain or new multi-target binding.
- Header claims are empty, so no include-tree equivalence comparison is needed. All existing source includers are in OWNERS.tsv.
- Additional VC7.1 owner-only DLL link comparison with unresolved externals allowed and one object per translation unit on each side. Both links ended in LNK1169 with the same 4 LNK2005 diagnostics. No symbol or definer was gained. The following existing duplicates are unchanged.

- 00c3af70.obj repeats `?KeyAtOffset4@CUnprovenComparisonRecord_00C3AB20@@QAEABKXZ` from 00c3af40.obj
- 00c3af90.obj repeats `?KeyAtOffset4@CUnprovenComparisonRecord_00C3AB20@@QAEABKXZ` from 00c3af40.obj
- 00c3b500.obj repeats `?KeyAtOffset4@CUnprovenComparisonRecord_00C3B0B0@@QAEABKXZ` from 00c3b4d0.obj
- 00c3b520.obj repeats `?KeyAtOffset4@CUnprovenComparisonRecord_00C3B0B0@@QAEABKXZ` from 00c3b4d0.obj

These are local review results. Claude runs the shared landing gate.

## Landing

Queue subject: `land: Identify libpk keyed list and index comparisons (Codex kit CX_D8_PKCTRComparators_1)`

Body: Identify libpk keyed list and index comparisons. The 22 primary decisions account for 22 expected tracker moves. All 22 owners pass retail grading, tests and object comparison. The kit changes no shared header and adds no duplicate definition.
