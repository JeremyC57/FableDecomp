# runs/uEV (agent BEH35, 2026-12-07): the CEventSoldItem / CEventReceivedItem family (dtors, deleting dtors, the CEventReceivedItem ctor) -- READY PENDING RULING (vtgate2: the beh34-ruling-1 CEventBase ??_G copy); one unit; stands on HEAD alone

| address | change | grade (overlay = HEADERS/) |
|---|---|---|
| 0x00811040 | port + respell `??1CEventSoldItem@NEntityEvents@@QAE@XZ` (row-local non-virtual model) -> `??1CEventSoldItem@NEntityEvents@@UAE@XZ` (Ego_r 0x00807160 + FableWin 0x025A93E0) on NEntityEvents_CEventSoldItem.h `_VIRTUALS` (unchanged header), NEntityEvents_CEventHitBase.h (COLLISION CEventBase), CIntelligentPointer.h, CThing.h (Kill 0x004C9B80), ThingAlive.h | RELOCATION_MATCH PASS strict (new test) |
| 0x00811E90 | respell `?ScalarDeletingDestructor@CEventSoldItem@@QAEPAXI@Z` (stand-in) -> `??_GCEventSoldItem@NEntityEvents@@UAEPAXI@Z` (Ego_r 0x00526210; FableWin spells the slot ??_E): thin row including the landed ctor 0x0084AF30 (NF422 pattern) | RELOCATION_MATCH PASS strict (HEAD test, registered `PASS_00811e90`) |
| 0x0084AE80 | port + respell `??0CEventReceivedItem@NEntityEvents@@QAE@PAX0_N@Z` (stand-in) -> `??0CEventReceivedItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z` (Ego_r 0x005260A0 + FableWin 0x01DC68F0; bound so by 0x00844BC0): the uES recipe on NEntityEvents_CEventReceivedItem.h (add-only neutral `FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM` + `_VIRTUALS`) | RELOCATION_MATCH PASS strict (new test) |
| 0x00810FE0 | port + respell `??1CEventReceivedItem@NEntityEvents@@QAE@XZ` -> `...@@UAE@XZ` (Ego_r 0x00807100 + FableWin 0x025A9250), the 0x00811040 twin | RELOCATION_MATCH PASS strict (new test) |
| 0x00811E70 | respell `?CEventReceivedItem_scalar_deleting_destructor@@YIPAXPAUCEventReceivedItem@@HI@Z` (made-up) -> `??_GCEventReceivedItem@NEntityEvents@@UAEPAXI@Z`: thin row including the 0x0084AE80 ctor of THIS run (Ego_r 0x00526100 + FableWin 0x01DC69C0 spell the slot ??_E: VC7.1 emits ??_G with a weak ??_E alias; the landed ??_G rows 0x0069EED0 / 0x0084B150 / 0x0084B3E0 whose PDB sets give ??_E use ??_G and count agree_pdb) | RELOCATION_MATCH PASS strict (HEAD test, registered `CLandscapeBackgroundPatch_00811e70_TEST PASS`), graded on a shadow FABLE_ROOT holding the run's 0x0084AE80 (tools/gsubfr.sh) |

**Landing note:** 0x00811E70's source is `#include "../src/compiled/00/84/NEntityEventsCEventReceivedItem_CEventReceivedItem_0084ae80.cpp"`; it compiles to retail only
with this run's 0x0084AE80 written (the HEAD stand-in ctor emits no CEventReceivedItem vtable: NOLEAF). land_scripted must write 0x0084AE80 before it grades
0x00811E70 (rows.txt order puts the ctor first). If it grades before writing, land uEV without 0x00811E70 first and that row after (a one-row follow-up).
Checks: pk NEQ=0 on all five (EQ 1-2, NOADDR 6-9). vtgate2: the CEventSoldItem / CEventReceivedItem / CIntelligentPointer<CThing> vftables OK on every
row; **GATE2 BAD on all five for the CEventBase vftable copy** each TU emits (slot 0 `??_GCEventBase@NEntityEvents@@UAEPAXI@Z`, /O2 `add esp,4` v the /Os
`pop ecx` copy retail kept at 0x0057A502): the exact finding beh34 ruling 1 waived for 0x0084AF30; logs/symeq_CEventBase_G.txt shows the copy symeq-identical
(c25e82a3fbc6) in all five objects and in the HEAD objects of the landed 0x00669300 and 0x0084AF30, so the run adds no copy the build lacks (RULINGS_NEEDED).
Relocation symbols (logs/relocs.txt): the vftables are existing reloc_bindings lines; the ??_G rows call this run's dtor selves (`??1...UAE`); operator delete landed.
No TABLE_CHANGES: no reloc_bindings line has one of these rows as witness besides the vftable lines the ported dtors still emit (logs/relocdiff.txt: the
dtors `same 5`; the stand-in ctor / ??_G HEAD symbols carry no line witnessed by them). SLOT_TABLE_CHANGES_ok.tsv: one NF501 slot add
(`?GetType@CEventReceivedItem@NEntityEvents@@UBE?AW4EEventType@2@XZ` -> 0x00811CE0, the landed self's own spelling, witness 0x0084AE80), as uES did for 0x00811CF0.
hdrcheck2: NEntityEvents_CEventReceivedItem.h CHANGED, default / PASS26 / _VIRTUALS `=same`, only the new neutral macro differs; includer proof 1 / 1 SAME
(0x00844BC0). The header is in neither lane's set (BRIEF_DEF28 = DEF27's list); NEntityEvents_CEventSoldItem.h (granted) is used unchanged.
land_check pre (no-claim): PASS (no T3 line names these rows).
EXPECTED_MOVES (trksim2 with the slot line): 0x00810FE0 / 0x00811040 / 0x00811E70 / 0x00811E90 agree_unverified -> agree_pdb; 0x0084AE80 split_fixable -> agree_pdb.
