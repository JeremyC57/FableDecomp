# Kit P3_CSC_1: the last stand-in binders of CChangingStateComponent ChangeState / Initialise and CTCInventoryBase ProcessButtonAHeld / XHeld

PLAN6 producer P3 (lane B), coordinator focus items 1 and 2 (STATE.md 2026-12-18): the CChangingStateComponent binders 0x0054A990,
0x00547360, 0x00555220, 0x00546690 and the CTCInventoryBase binders 0x00574647, 0x0057469F. The committed hport first pass refused every
binder here as member_call_shape (its brebind does not rewrite a qualified base call `Base::M(...)`), so the ports are by hand, in the
form brebind writes. Hand edits proven and assembled by `respell_batch.py prep / build`. Kit input: `logs/P3_CSC_1.tsv`. Edits: `logs/edits.patch`.
Built at a37790d255: 6 rows proven, 6 renames, 6 table lines, 0 left; tracker check matches (4 moves).
Gated at a37790d255 (gd_gate BASE a37790d255): `KIT_P3_CSC_1_GATES_PASS`, 117 s (`logs/gate_P3_CSC_1.log`).

## Rows
Each binder's qualified base call on a row-local stand-in (`?M@C@@QAE...`, global scope, non-virtual) now calls the PDB member through the
shared header, in the hport binder form `reinterpret_cast<Q*>(this)->Q::M(...)` (a qualified call: the same direct `call rel32`, ecx = this).
The stand-in member declaration is dropped from the row's local model; the local model itself (retail offsets) stays. Every object is
equal to HEAD's except the callee symbol (objeq_rename). No row gains a header warning (HDR_AS_HEAD.txt lists the rows that already had one).
- **0x0054A990 NUISystem::CSlider::ChangeState** (binder of 0x0052CF40). Includes engine/NUISystem_CChangingStateComponent.h. The row keeps
  its local C2DVector / CRGBColour copies (its CRGBColour copy constructor shapes the bytes), so the include sits under the scoped rename of
  the 2026-12-18 coordinator ruling (`#define C2DVector C2DVectorHdr`, `#define CRGBColour CRGBColourHdr`, `#undef` right after the
  include). Inside namespace NUISystem the row's references to its own global models are now written `::CChangingStateComponent`,
  `::CComponent`, `::CObserver` (the base, the PAcceptButton member and the two CManager observer parameters, all reached only through
  virtual calls or member offsets), so they do not resolve to the header's NUISystem classes. No new row-local class.
- **0x00555220 NUISystem::CScrollableList::Update** (binder of 0x0052C7E0). Same form as 0x0054A990 (scoped rename; `::` on the base, the
  two arrow members and the AddObserver parameter). No move: 0x0052C7E0 keeps one other binder, the CTable::Update forwarder 0x00550C50
  (see Not in this kit). Its table line is still a delete (every binder of the QAE spelling is respelt).
- **0x00547360 CSwappingStateComponent::Initialise** and **0x00546690 CZoomingComponent::Initialise** (binders of 0x0052C730; the second
  called it as the made-up InitialiseBase stand-in). Global-scope rows: the header include needs no rename.
- **0x00574647 / 0x0057469F CTCInventoryExperience::ProcessButtonAHeld / ProcessButtonXHeld** (binders of 0x005BC65B / 0x005BC68E).
  Include engine/NInventory_CTCInventoryBase.h under the prelude of the landed sibling 0x0056E5EC (NF482 class port: CCHARSTRING,
  CWIDESTRING, CTCBASE, CTCINVENTORYBASE, CTCINVENTORYBASE_VTABLE, CTHING). The row keeps its local retail-offset model (its local
  CInventoryDefPointer has the no-null-test release the bytes need); a full class port onto the shared base, as 0x0056E5EC did, is later
  header-port work.

## Names and evidence
All four decided spellings are in Ego_r.pdb and FableWin.pdb (DECISIONS.tsv, basis pdb); each is the landed self of its address. The binder
tests are standalone replicas that do not include the sources; they are unchanged. RESIDUAL_OK.tsv answers the text hits of the deleted
spellings from the object census; ten P3_NUIFWD / P3_INVFWD rows whose sources changed since the last census got fresh census-cache entries
(the residual-binder census driver, run on those rows only) so the check could read them.

## Tracker moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
4: 0x0052CF40, 0x0052C730, 0x005BC65B, 0x005BC68E split_fixable -> agree_pdb. TABLE_CHANGES.tsv: 6 deletes of the old stand-in spellings.

## T3 lines this answers
nf302 0x005BC65B / 0x005BC68E (binders 0x00574647 / 0x0057469F; 0x0056E5EC was ported by NF482), nf315 0x0052CF40 (binder 0x0054A990),
nf384 0x00547360 (binders of 0x0052C730). The coordinator strikes them at landing.

## Not in this kit
- 0x00550C50 NUISystem::CTable::Update (the last other binder of 0x0052C7E0) ports by the P3_NUIFWD forwarder recipe on
  engine/NUISystem_CTable.h (the real class on CChangingStateComponent; built and proven: leafeq, 10 includers equal, 6 moves with it).
  The gate stopped at step 3 `c32book.py flags`: header includer 0x00551340 has a one-line catalog block in build_candidates.ps1
  (`Address = '00551340'; Module = ...`, one of 56 such blocks), which c32book's catalog_block regex (newline after the address) does
  not read, so it reports "no catalog entry". It follows as its own kit once the tool reads that form or the block is reflowed.

## Landing
- Queue subject: land: P3_CSC_1, the last stand-in binders of NUISystem::CChangingStateComponent ChangeState and Initialise and of NInventory::CTCInventoryBase ProcessButtonAHeld and ProcessButtonXHeld call the PDB members through their shared headers, 6 rows, 4 tracker moves (PLAN6 kit P3_CSC_1)
- Body: Six binder rows (CSlider::ChangeState, CScrollableList::Update, CSwappingStateComponent and CZoomingComponent Initialise, CTCInventoryExperience ProcessButtonAHeld and ProcessButtonXHeld) called row-local global stand-ins; each now includes the class's shared header and calls the PDB member in the hport cast form, object-equal except the callee. Two NUISystem rows include the header under the scoped C2DVector / CRGBColour rename. Built at a37790d255: 4 split_fixable -> agree_pdb.
