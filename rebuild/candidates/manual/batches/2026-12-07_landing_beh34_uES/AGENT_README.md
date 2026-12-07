# runs/uES (agent BEH34, 2026-12-07): 0x0084AF30 CEventSoldItem ctor ported + respelt; the new shared NEntityEvents_CEventSoldItem.h; 0x00849380 moved onto it -- READY PENDING RULING (vtgate2 GATE2 BAD on one pick-any copy; one unit; stands on HEAD alone)

| address | change | grade (overlay = HEADERS/) |
|---|---|---|
| 0x0084AF30 | port + self respell: `??0CEventSoldItem@NEntityEvents@@QAE@PAX0_N@Z` (void* parameters, row-local CEventBase / CBaseIntelligentPointer / CIntelligentPointer / `__declspec(novtable)` models) -> `??0CEventSoldItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z` (Ego_r 0x005261A0 + FableWin 0x01DDDA50) on the new engine/NEntityEvents_CEventSoldItem.h (`_VIRTUALS` opt-in), NEntityEvents_CEventHitBase.h (CEventBase under the existing `FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION`: inline `WorldFrame(0)` ctor, inline empty virtual dtor, retail slot order dtor / GetType / OnAdd / GetLifeTime / IsReadyToDie), CIntelligentPointer.h, CThing.h | RELOCATION_MATCH PASS strict headers + strict leaf (new test) |
| 0x00849380 | the row-local `NEntityEvents::CEventSoldItem` declaration (BEH33 uSH) replaced by `#include "engine/NEntityEvents_CEventSoldItem.h"` (the same shape: ctor + three protected members; `_VIRTUALS` not defined); self unchanged | RELOCATION_MATCH PASS strict = HEAD; object identical to HEAD (logs/objsec_00849380.txt: ALL_EQ, 41 text sections) |

Why the new header: landing beh33 ruling 1 ("a new NEntityEvents_CEventSoldItem.h comes with the second row that needs the class"); 0x0084AF30 is that row.
It is outside both lanes' sets (BRIEF_DEF28 = DEF27 = DEF26's set: CDefClassBase.h, CSubDefClassBase.h, *Def.h, C2DVector.h, COpinionReactionManager.h,
CReactionFrequencyTraitsArray.h, CSmallVector.h, CThingComponentSet.h); hdrcheck2 NEW, 0 includers (logs/hdrcheck2.txt). Modelled on the CEventReceivedItem twin
header. The vtable slot list (vtdump 0x01272378: 0x00811E90 ??_E, 0x00811CF0 GetType, then CEventBase's 0x0057A4FC / 0x00810E60 / 0x0057A4FF) is why the ctor row
defines `_VIRTUALS` (`virtual ~CEventSoldItem()` both PDBs UAE; `GetType() const` FableWin only: one PDB set, used as proven).
Why COLLISION and not PASS26: under `_BASE_ORIGINAL_PASS26` (+ `_VILLAGER_INTERACTION_EVENT` for the inline ctor) ~CEventBase is out of line, and the
CEventBase ??_G this TU emits calls it (NEQ vs retail 0x0057A502, which inlines the empty dtor); COLLISION's inline dtor gives the retail body.

Checks: pk 0x0084AF30 EQ=1 NEQ=0 NOADDR=7, 0x00849380 EQ=5 NEQ=0 NOADDR=35 (= HEAD). Relocation symbols (logs/relocs.txt): the two `??` of the ctor are
existing reloc_bindings lines (`??_7CEventSoldItem@NEntityEvents@@6B@` 0x01272378 w 0x00811040; `??_7?$CIntelligentPointer@VCThing@@@@6B@` 0x01238C6C w 0x0077F5C0);
0x00849380's are HEAD's. **vtgate2: GATE2 BAD on 0x0084AF30 for one pick-any copy** (logs/vtgate2.txt): the CEventSoldItem vftable is OK 5/5 (our ??_E
bytes EQ retail 0x00811E90) and the CIntelligentPointer<CThing> vftable OK; the CEventBase vftable this TU also emits (the inline base ctor references it)
has slot 0 `??_GCEventBase@NEntityEvents@@UAEPAXI@Z` 31 bytes v retail 0x0057A502 29 bytes: the same body with `add esp,4` where retail has `pop ecx`
(retail kept an /Os copy). The copy is symeq-identical (c25e82a3fbc6) to the copies the landed rows 0x00669300 (CEventDied ctor) and 0x007C1000 emit
(logs/symeq_CEventBase_G.txt): the NF532-4 identity waiver is asked in RULINGS_NEEDED. pk_all lists this copy as NOADDR (pickany, no address bound to
`??_GCEventBase@NEntityEvents@@UAEPAXI@Z`; retail 0x0057A502 has no bound spelling of it), so pk does not judge it either way. HEAD avoided it with `__declspec(novtable)` on a row-local base.
land_check pre (no-claim): PASS (no T3 line names either row).
Tables: no TABLE_CHANGES (no reloc_bindings line has 0x0084AF30 as witness; the two HEAD-only symbols, `??_7CIntelligentPointer@@6B@` and
`?SetPItem@CBaseIntelligentPointer@@QAEXPAX@Z`, keep their other witnesses 0x006F8560 / 0x006E1080; relocdiff HEAD v new: those two out, the shared
`??_7?$CIntelligentPointer@VCThing@@@@6B@` / `?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z` in, 2 same). SLOT_TABLE_CHANGES_ok.tsv (slotderive +
slotscreen): one NF501 slot add that would apply, `?GetType@CEventSoldItem@NEntityEvents@@UBE?AW4EEventType@2@XZ` -> 0x00811CF0 (the landed self's own spelling).
The 0x00849380 binding now agrees with the self. No relabel (catalog name already right).
EXPECTED_MOVES (trksim2 with the slot line): 0x0084AF30 split_fixable -> agree_pdb (no other move).
Leads (NAME_FIXES): 0x00811040 self `??1CEventSoldItem@NEntityEvents@@QAE@XZ` (PDB `UAE`, virtual); 0x00811E90 self `?ScalarDeletingDestructor@CEventSoldItem@@QAEPAXI@Z`
(PDB `??_GCEventSoldItem@NEntityEvents@@UAEPAXI@Z` Ego_r, `??_E...` FableWin); twin 0x0084AE80 `??0CEventReceivedItem@NEntityEvents@@QAE@PAX0_N@Z` stand-in (PDB `...@AAVCThing@@0_N@Z`).
