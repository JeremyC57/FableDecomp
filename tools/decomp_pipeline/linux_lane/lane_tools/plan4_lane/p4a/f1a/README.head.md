# PLAN4 kit P4A_F1A: F1's two-source name corrections, letters-only part: 30 selves take their PDB virtual / access / const spellings (30 tracker moves)

Staged and gated; nothing is landed. PLAN4 agent A, round 9: the first kit of the F1 PDB-hint family (`agree_unverified` rows whose landed name
already has the PDB method name but the wrong signature letters) under ruling R11 (placement needs two sources, name-blind).

- Gated on origin tip GATEDAT (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_F1A_GATES_PASS` (run RUNNO).

**Tracker moves: 30**, all `agree_unverified -> agree_pdb`. EXPECTED_MOVES.tsv equals the tracker at step 8 (dry run: `logs/TRACKER_DRY.txt`).
No address gains a spelling. Each move is also a name correction (the self now carries the exact PDB spelling: `virtual`, access, const).

| tracker moves | count |
|---|---:|
| agree_unverified -> agree_pdb, R11 tier A (both PDBs' object order) | 4 |
| agree_unverified -> agree_pdb, R11 tier B + VSLOT | 26 |
| per kit (P4A_F1A) | 30 |

Tier A rows in the kit: 0x0053D3B0, 0x00723C20, 0x00723C80, 0x00799320 (both PDBs' object order). The other 26 are tier B plus a vftable-slot
check (VSLOT: the address sits in the hint class's own RTTI vftable at the slot the table names; checked per row, the hint's class is in the
slot list every time).

## Scope and counts (F1 two-source rows, `c7/f1_proof_r11.tsv`)
The proof table has 9 tier A rows and 63 tier B rows with an independent check (62 `B` + 1 `B!` 0x00948D40, whose `!` marks a conflict; it is
held out). This kit takes the letters-only kind: the self's PDB spelling differs from the landed one only in the access / virtual / const
letters, no parameter type changes, no binder (the census lists no other object that references the old spelling).

| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| F1 letters-only (access / virtual / const), no binder | 36 | 30 | 0 | 6 dropped before the gate (below) |
| F1 signature changes or binders (next kit, P4A_F1B) | 35 | - | - | 35 |
| F1 `_W` hint (0x00A10720: wchar re-mangling, R6b) | 1 | - | - | 1 |

Dropped before the gate, without a build round spent on a fix (each is a one-PDB-proof name the next kit or a header round can take):
- 0x0075D8F0, 0x00661FC0, 0x007E8460, 0x0077B0D0: the class's vptr is a data word in a shared engine header (engine/CTCBase.h,
  engine/CThingCreatureBase.h through a donor include); `virtual` would shift every member. Needs a header round (no header edits here).
- 0x007D8140: CTCTavernGame comes from engine/CTCTavernGame.h through a donor include (same vptr word).
- 0x00802420: the const `GetTargetedPos` calls the non-const callee CTCBase::GetTargetedThing; the callee's own spelling would change.

## Rows (30 owners in place, all respelt selves; no binder, no source renamed, no shared header changed)
Every change is to the row-local class model and the definition's `const`; the function bytes are unchanged (lane probe `cmpall`: BYTES EQ
30 / 30 against HEAD, symbol diff = the respelt self only, no new `??_7` / RTTI symbol). Adding `virtual` gives a row-local model a vptr, so
where the model spelled the vptr as data (a `void*` word or the first 4 bytes of a pad) that word goes; where a qualified base call needs the
base at offset 0, the empty or pad-only base model becomes polymorphic (`virtual void v00();`, the convention of the landed models).
Bare `// Leaf:` lines are completed with the full spelling.

