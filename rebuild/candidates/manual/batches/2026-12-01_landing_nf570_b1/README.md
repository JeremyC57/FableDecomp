# NF570 + NF571 landing (2026-12-01): screened one-binder closures, B1 (15 rows) and N571 (10 rows)

Hand-backs: `pending/2026-12-01_nf570_handback/`, `pending/2026-12-01_nf571_handback/`. Run dirs: this one and `2026-12-01_landing_nf570_n571`.
agree_pdb 32,685 -> 32,723 (38 expected moves, exactly; agree_std 5,342).

## Rows
- **B1 (NF570):** 0x00834760, 0x00891220, 0x00EDC720, 0x007F6DF0, 0x00935160, 0x00968230, 0x0093A080, 0x00814D10 (+ census rows 0x00814E10 /
  0x00814F90), 0x00663F50, 0x009C53A0 (2 of 3 targets), 0x006AC910 (self -> the PDB CThingPlayerCreature::Create), 0x0098F0F0 (1 of 2; RN570-5
  rewitness), 0x006E11F0. Pulled: 0x00AF7CA0 (RN570-4).
- **N571 (NF571):** 0x00434A00 (relabel), 0x00434F60, 0x00416C8A, 0x00405350 (NF531-1 /alternatename, conditions checked), 0x00438310 (RN571-2,
  not folded), 0x00456903, 0x004550AC, 0x00408900, 0x00409140 (+ census row 0x00409090). Pulled: 0x0044C030 (RN571-5 open), 0x0044C71F (RN571-4).

## Coordinator checks
- Read-only adversarial verification workflow before landing (six lenses: PDB names and folded addresses, old-spelling census, T3, holds /
  claims, expected moves, layout rulings; plus a completeness critic). Its two blocks became the three pulled rows; its fixes were applied
  (RESULTS old self of 0x00EDC720, nf404's T3 address, tracker dumps left out of the hand-back copy).
- land_all: pre x2, lander 10 + 15 landed / 0 held, HAND 3 rewitnesses, multi-target 21 -> 21, tracker exactly 38 moves, pk clean, witness clean.
  Derived adds not applied (slot lines on targets with other selves, `__purecall` slots, a non-PDB vftable name).
- T3: 31 lines closed (`naming/T3_CLOSED_NF570_571.tsv`, the four closes tied to the pulled rows turned into pull_and_restore), 80 pulled and restored.
