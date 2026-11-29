# NF503 item 4: the 442 letter-only unverified names (NF498 `pdb_letters`): counted, pilot not run

Status: **the counts are done (`tools/letters503.py`, LETTERS.tsv). The 50-row access-route pilot was not run.** I handed back after
items 1-3 and 5, as the brief allows when context runs short; this is follow-up F503-6.

## By letter kind
How the landed self differs from the PDB name, both parsed (`?name@scope@@` + access/storage letter + cv letter + tail):

| Kind | Rows |
|---|---:|
| virtual (Q/A -> U, I -> M, ...) | 305 |
| access only | 49 |
| access + virtual | 43 |
| virtual + const | 23 |
| const only | 15 |
| access + const | 4 |
| access + virtual + const | 2 |
| same letters (already agree_pdb now) | 1 |

## By caller count
Binders other than the row itself, from the current tracker spellings:

| Callers | Rows |
|---|---:|
| 0 (self only) | 400 |
| 1 | 42 |

Every row except one is still agree_unverified (single spelling: the self). A respell is therefore a self-only unit for 400 rows; for 42
it carries one binder.

## The pilot pool (work/letters_pilot_pool.txt, 64 rows)
- **access only: 49.** 26 are self-only; 23 have one caller.
- **const only: 15.** 9 are self-only; 6 have one caller.
- **Route:** gen499's `access` route (access499 `--gen-only`: the access label / `const` in the row's local model), no hand edits.
  Then the standing gates: vland, objgate ALL_EQ with `.drectve`, strict not worse with the leaf-referenced pk test, name_gate like for
  like, and the tracker dry run.
- **Also:** R496-4 makes an access letter identity-neutral, so the 49 + 4 access rows need no identity work. The 305 virtual rows need
  R484-1 / R488-1 (vfptr layout) and the R499-6 definer check, so they are not access-route material.
