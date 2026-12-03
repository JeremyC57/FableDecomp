# park50 continuation landing (2026-12-03): new row 0x00DA71E0 GuardChatter, on 0x00E241B0 ~CIsThingAlive ported onto its header

Hand-back: `pending/2026-12-03_park50_continuation/PRED/` (porter P50PRED; account B held 0x00DA71E0 in park50). Rulings RT-P50PRED-1
and RT-P50PRED-2 confirmed by the coordinator (`RULINGS_TAKEN_P50PRED.md` there).

## Rows

- 0x00E241B0 `NScript::CIsThingAlive::~CIsThingAlive` (owner, self unchanged): HEAD defined it out of line over a row-local
  CScriptThing / CCountedPointer model as a NoDuplicates COMDAT, so every script row that emits the inline destructor pick-any formed an
  LNK2005 pair with it. It is now the header's inline destructor (engine/CIsThingAlive.h opt-in FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50)
  over the engine CScriptThing and CCountedPointer models, emitted by an anonymous-namespace qualified-call harness (the SFX 0x00884B60
  form). Leaf identical (84 bytes, 5 relocation pairs); COMDAT NoDuplicates -> Any. The test now runs on the engine headers.
- 0x00DA71E0 `NScript::CQ_MinionClifftopChaseScript::GuardChatter` (NEW, 1,549 bytes, /d2inlS64): RELOCATION_MATCH strict, test PASS
  (2,250 scenarios). Its member bodies live in add-only header blocks under FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29 (CTimer.h,
  CScriptThing.h, CIsThingAlive.h, CQ_MinionClifftopChaseScript.h) and the new engine/EAIStateGroupType.h.

## Gates

Unit (land_all): lander 1 landed; tracker 0 moves; pk 0 leaf-referenced NEQ (two NOADDR n/n copies, R524-1); witness nothing to
reproduce. NEW row: vland strict RELOCATION_MATCH PASS at the landed HEAD, then landed; tracker 0 moves (0x00DA71E0 was already agree_pdb
through binder 0x00DA6D50). Definer link (porter): unit set 0 duplicates, planted control 1 of 1. Header closure: no landed source
defines either new macro; stratified objeq sample OBJ EQUAL. Purity genuine.

## Debt and follow-ups

- `??_GCIsThingAlive` 46 v 45 in 0x00DA71E0's object (NOADDR n/n; compiler-generated; R-LINKORDER-1 debt, PRED/DEBT.tsv).
- Five landed rows declare a row-local empty `enum EAIStateGroupType {}` (0x00939180, 0x0090C670, 0x0091D8C0, 0x00917380, 0x00929650);
  none includes the new header (PRED/FOLLOWUPS.tsv).
- The witness stage derived 13 slot-witness table adds for CScriptThing's vftable (PRED/SLOT_TABLE_CHANGES_derived.tsv); not applied
  in this landing, as before.
