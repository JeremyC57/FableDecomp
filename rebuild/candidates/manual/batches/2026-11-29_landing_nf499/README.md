# NF499 landing (2026-11-29): the split_fixable generator, first waves

The hand-back is in `pending/2026-11-29_nf499_handback/`: PILOT.md, NOTES.md, VTABLE_UNIT.md, RULINGS_NEEDED.tsv, tools/ (gen499.py),
and held/. The rulings are R499-1..8 in BRIEF_NF_BATCH.md.

## Landed (land_scripted, 42 rows; 0 held at landing)
| Batch | Rows | Route |
|---|---:|---|
| `2026-11-29_landing_nf499_t1` | 9 | T1 access binders, from NF498's `T1_READY.tsv`. 9 `replace` lines in TABLE_CHANGES |
| `2026-11-29_landing_nf499_p1` | 1 | `X_Alloc` -> the PDB static member `X::Alloc(CThing&)` (the pilot's alloc route) |
| `2026-11-29_landing_nf499_b2` | 16 | alloc route |
| `2026-11-29_landing_nf499_b3` | 16 | alloc route |

## Gates
**NF499's gates, per row:**
- vland HEAD = new; objgate ALL_EQ with `.drectve` equal; r449d strict HEAD = new; name_gate no worse.
- The compiled census of every old spelling (sources plus table witnesses) shows NONE outside the unit, and the new-name census is
  clean.
- pk OK; the /FORCE link has 0 duplicates.
- Every graded symbol is in both PDB sets.

**The coordinator's checks:**
- In each batch, rows.txt = the ACCEPT set = rows/. These were rebuilt after a tool bug.
- orig/ equals HEAD.
- The T3 queue is unchanged.
- No alloc constructor appears twice.
- **Tracker** against the pre-landing status: 0 new splits. The closed list is exactly these 42 targets, plus HP4's 0x0042D9E0 from
  the older baseline. SHARED_PDB.tsv is unchanged at 202 lines. agree_pdb goes 31,483 -> 31,525.

## Held at landing: 30 alloc rows (R499-2)
- **Why:** in each, the constructor spelling the row's own object binds is not the constructor's self. The row declares
  `X(CThing*)` / `X(CPlayerGuiDef*)` / `X(void*)`, while the self is `??0X@@QAE@AAVCThing@@@Z`.
- **Why NF499's gates missed it:** no table line records that call, so the tracker cannot see the split.
- **Where they are:** marked HOLD in the landed batch dirs' RESULTS.tsv; the list is `held/held_ctor.json`.
- **Next:** NF500 re-emits them with the constructor declaration respelled.

## The pilot (R499-1)
- **Run 2:** 50 targets, one per class. 4 landed (8%). Under 60%, so pool-level scaling stopped, as the brief requires.
- **b2 / b3** came only from the 106 targets the generator can produce.
- **Measured projection:** about 63 of the 1,244 member-rename targets land through this generator (5%). NF498's name-level screen
  counted 1,244 ready; the pre-screen finds 324, and the generator stage 106 (R499-7). The holds by sub-shape are in PILOT.md section 6.

## Also held (NF499)
- 3 flatten rows, until the object-order gate exists (R499-3a).
- 10 alloc rows whose new-name census is TOO_MANY.
- 16 whose constructor is not agree_pdb.
- 29 namespaced alloc rows (the scope route, R499-5).
- 7 T1 targets.
- 2 A2 rows.
