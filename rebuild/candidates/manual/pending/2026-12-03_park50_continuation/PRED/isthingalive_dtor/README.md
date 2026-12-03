# Unit isthingalive_dtor (P50PRED, park50, 2026-12-03)

Land this unit FIRST with land_all, then the NEW row 0x00DA71E0 (`PRED/NEW/`) with verify_and_land. The NEW row's gates were graded on
top of this unit's headers and owner object (FABLE_HDR_OVERLAY = HEADERS/), as landing will see them.

## What changes
- **Owner 0x00E241B0 `NScript::CIsThingAlive::~CIsThingAlive`** (self unchanged, `??1CIsThingAlive@NScript@@UAE@XZ`, both PDB sets).
  HEAD defined it out of line over a row-local CScriptThing / CCountedPointer model: a NoDuplicates COMDAT. Every landed script row
  whose header config defines the destructor inline (0x00D6A360 GUARD2 and the other CISTHINGALIVE / script-cleanup includers) and the
  NEW row 0x00DA71E0 emit it pick-any, so the pair is an LNK2005 at link (definer link set 0 already shows 0x00D6A360 v 0x00E241B0).
  The port is the header's inline destructor (engine/CIsThingAlive.h, new opt-in FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50) over the
  engine CScriptThing (FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31) and CCountedPointer models, emitted by a qualified-call harness
  in an anonymous namespace (the nf88 / wfm4 SFX 0x00884B60 form). Its COMDAT is now pick-any.
- **HEADERS (add-only, 70 added lines, 0 removed):** CTimer.h, CScriptThing.h, CIsThingAlive.h, CQ_MinionClifftopChaseScript.h get one
  block each under FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29 (the NEW row's member bodies, moved out of its text per R-WM4SPELL-2, and
  its GuardChatter declaration); CIsThingAlive.h also gets the owner block; new header engine/EAIStateGroupType.h (the enumerators;
  fable_nscript_forward.h keeps its forward declaration, MS extension completes it; GNU twin as typed constants).

## Gates (all at HEAD after the p50-QUESTBAR landing; numbers in evidence/)
- vland 0x00E241B0: RELOCATION_MATCH PASS non-strict and strict (HEAD strict: 2 SHARED_HEADER_AVAILABLE warns -> none).
- Leaf: disassembly + relocations identical HEAD v new (evidence/leaf_00e241b0_*.dis), 84 bytes; relocation pairs identical
  (relpairs_00e241b0_head / _new: 5 pairs, all present in the table). `.drectve` equal. COMDAT selection NoDuplicates -> Any.
- Test: real behaviour test on the engine headers (tests/00e241b0_test.cpp: the row text verbatim; deleting-slot and direct destruction,
  shared and last reference, release order) PASS. HEAD's test modelled every class locally.
- name_gate 0x00E241B0: PASS (HEAD: the test's three SHARED_HEADER_AVAILABLE FAILs). Purity: genuine (src and test).
- pk_all --leaf (land_check form, --merge-anon --fold-eg): 2 EQ (??1CScriptThing 0x004AA840, ??_GCScriptThing 0x004AB170), 5 NOADDR
  n/n (CPredicateBase ??1 / ??_G, ~CCountedPointer<CScriptThing>, ??_GCIsThingAlive 30 bytes, the harness). No NEQ at a table address.
- Definer link (evidence/link, EXPECT.txt written first): set 0 = HEAD definers + HEAD 0x00D6A360: 1 duplicate (??1CIsThingAlive,
  0x00D6A360 v 0x00E241B0, pre-existing). Unit set (ported owner + NEW 0x00DA71E0): **0 duplicates**. Planted control (second
  GuardChatter object): added 1, ?GuardChatter..., as expected.
- Header includer closure: neither FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29 nor FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50 is defined by
  any landed source or test (grep census), and EAIStateGroupType.h is reached only from the new block, so every includer preprocesses
  identically. Stratified objeq sample (HEAD v HEADERS overlay): 0x00DA77F0 (CQ_MinionClifftopChaseScript spawned callback),
  0x00DA8510 (ProcessMission), 0x00D6A360 (CIsThingAlive + CTimer + CScriptThing includer): all OBJEQ.
- New header census (RHP37-3): five landed rows declare a row-local empty `enum EAIStateGroupType {}` (0x00939180, 0x0090C670,
  0x0091D8C0, 0x00917380, 0x00929650); none includes the new header, so no flip; FOLLOWUPS line.
- laymove: no modelled layout changes (declaration and inline bodies only).
- Table: no TABLE_CHANGES (owner pairs unchanged; the NEW row's 15 pairs are all present). apply_table --dry: nothing to apply.
- Tracker (sandboxes H / U / UN at HEAD, evidence/trk): H -> U 0 moves, U -> UN 0 moves, 0 new or wider splits. EXPECTED.txt predicted
  one move for 0x00DA71E0; it is already agree_pdb at HEAD through binder 0x00DA6D50's binding, so 0 is right (EXPECTED_MOVES.tsv empty).
- T3_PULL: 27 T3 lines name relocation targets of the unit objects; none names 0x00E241B0 or 0x00DA71E0 in columns 2 / 3.
