# 2026-11-29 — naming round 4: NF484 (self-flip pool) and NF485 (call sites) landed (Account A)

Continues `2026-11-28_naming_resume_plan.md` (owner, 2026-11-28: "continue naming based on the latest naming audit. Use two agents opus 5.5
high").

| Batch | Rows | Table | agree_pdb after |
|---|---:|---|---:|
| `2026-11-29_landing_nf485_c1` / `_c2` (T1 call sites, R485-1 / 3 / 4) | 14 | 12 deletes + 1 add, 3 rewitness | 31,139 (T1 1,696) |
| `2026-11-29_landing_nf484_p1` / `_r1` (self flips: R483-1 pilot, R484-2 / 3 / 4) | 47 | none | 31,186 (T3 19,866) |

Since the round started on 2026-11-28: agree_pdb 31,023 -> 31,186 (+163), T1 1,763 -> 1,696, T3 19,886 -> 19,866.

Yield per agent this round: NF484 47 rows (10 pilot + 37 after rulings), NF485 14 rows plus research (R481-3 cut closed, R481-7 destructor
lines confirmed, two proposed mislabels, GetDVDMusicDir / GetHDMusicDir). Rulings R484-1..6 and R485-1..4 are in BRIEF_NF_BATCH.md.

**Where the queue stands.** The no-header routes are nearly spent:
- self-flip pool: after NF484 about 400 rows open; the no-header remainder is the 14 (b) rows (R484-1: `access_fix.py --virtual`), the 22
  via-intermediate rows (R484-5) and 2 test ports. NF484's step 2 landed 0 of 76 header-chain rows: the usual blocker is row code using its
  stand-in's members, which the shared header lacks or makes private. Everything else needs add-only header opt-ins (equiv_check per batch).
- call sites: gen14 produced only 27 of NF481's 176 residue-next lines; the 159 left need generator extensions or ports.
- research name fixes (0x0042DED5; 0x004E0D7E / 0x004E424B) are their own gated batches.
