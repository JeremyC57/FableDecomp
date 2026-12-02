# wfm4 landing (2026-12-02): new row 0x005458A0 NUISystem::CSpellContainer::AssignSpell + header opt-ins (unit SPELL)

Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`. Hand-back: `pending/2026-12-01_wfm4_handback/SPELL/`. Coordinator rulings are in COORDINATOR_RULING.md there.

## Headers (UNITS/SPELL, header-only, add-only +40/-0)

- `FABLE_RETAIL_CDELETION_SIZE_BODIES` (engine/NUISystem_CDeletion.h): the two CDeletion constructors as size-mode inline bodies.
- `FABLE_RETAIL_STLP_LIST_BASE_DTOR_NUISYSTEM_CCOMPONENT_SPEED_BODY` (stlport/fable_containers.h): the per-type /O2 explicit specialization of `_List_base<NUISystem::CComponent*>::~_List_base`, the default body token for token.
- Both opt-ins `#error` on incompatible variants.
- The verifier's equiv_check over the 21,767-row includer closure gives 0 DIFF, and an objeq sample of 11 is RAW_EQUAL.

## New row

- 0x005458A0 `?AssignSpell@CSpellContainer@NUISystem@@UAEJAAV?$CCountedPointer@VCComponent@NUISystem@@@@K@Z` (Ego_r + FableWin).
- 621 bytes, base flags; RELOCATION_MATCH strict.
- Test PASS: 22 cases on the real engine classes, with the row text verbatim; mutations fail.
- Move: 0x005458A0 None -> agree_pdb. agree_pdb is now 32,956.

## Rulings

- **R-WM4SPELL-1:** the EXTRA_RULES 2026-11-24 decision governs new rows. The leaf-called ~_List_base<CComponent*> copy (62 v 23 bytes at 0x0042ABCA) lands as debt. Its four conditions were re-shown on the final object:
  1. RAW_EQUAL to landed 0x00545B10's copy.
  2. The probe record is committed.
  3. Every other copy is EQ.
  4. The `// Pick-any:` line is in the row, and the T3 line `wfm4 0x0042ABCA` was added at this landing.
- **R-WM4SPELL-2:** a row never defines a header class's members in its own text.
  - The CDeletion bodies and the destructor specialization moved to the opt-ins above.
  - The inline_depth(0) region is kept with its `// Inline-budget:` line.
  - The row-end `optimize("s", on)` stays. It now covers only end-of-TU template instances, no row text; probe h2 shows 12 more NEQ copies without it, two of them leaf-referenced. This is the landed row-end precedent, and DEBT books it.

## Debt

- R-WFM2-DUP pairs that pre-exist at HEAD: CDeletion ctors v 0x0042BED4 / 0x0042CD84, DeleteData v 0x00428B10.

## Follow-ups

- F-WM4SPELL-2: port the landed rows that still carry the CDeletion bodies in row text (0x00628000 / 0x00627BE0 ...) onto the new opt-ins.
- F-WM4SPELL-3: object mode.

## Gates

- Verifier round 2: landable, may_land 0x005458A0.
- Coordinator strict regrade on the landed headers: RELOCATION_MATCH PASS.
- Tracker: exactly 1 move.
- Purity genuine (row and both headers).
