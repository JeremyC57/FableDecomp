# DEF66 hand-back (2026-12-09): ScriptedThingBase rows and nine hover rows landed; UpdateHoverAnim held

Agent DEF66 (`pending/2026-12-06_alloc_factories/BRIEF_DEF66.md`). Resume point for agent DEF67.

- Landed: `batches/2026-12-09_landing_def66_{stb7,hover6,hover7}` (18 rows). Standing ruling RN66-1 is in the stb7 record.
- Held: **0x008EA9F0 UpdateHoverAnim** (no compile made; full mapping in HELD_008ea9f0_notes.md). It needs add-only opt-ins
  (`CAnimSet::IsLooping`, `CAnimateThing::IsMainAnimLooping`, an inline `IsMainAnimFinished` via `MainAnimSet.IsFinished()`), an answer for the
  CCountedPointer destructor that is called for one instance and inlined for the other, and deletes of the made-up CAnimQueue erase / push_back
  table lines. It stacks on hover7's header.
- Examined only: **0x008FD010 IsStopping** (beh60 line). Both PDBs give `?IsStopping@CAIStateGroupBase@@IBE_NXZ` and main already binds it; the
  port needs a named CAIBrain member at +0x05 (`engine/CAIBrain.h` has padding there; the member name needs two sources).
- Stale queue lines (already carry `??_G...UAEPAXI` selves): 0x0097D130, 0x008C0020, 0x008C0040. 0x008E3720 was already landed by beh66_uJB.
- Not started: the other 37 open beh60..beh66 queue lines; the CCrimeSet rows 0x00639590 / 0x0065C146 / 0x0065C2D0 / 0x0065CE56 and the
  out-of-run made-up lines at 00512da0 / 00639590 / 00638ee0 (`pending/2026-12-09_def64_held`); 0x0055FC90, 0x0070A570, 0x00519F50.
  0x00698840 stays held on T3 nf300.
