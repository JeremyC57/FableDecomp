# 2026-11-29 — naming round 4: NF484 (self-flip pool) and NF485 (call sites) landed (Account A)

Continues `2026-11-28_naming_resume_plan.md` (owner, 2026-11-28: "continue naming based on the latest naming audit. Use two agents opus 5.5
high").

| Batch | Rows | Table | agree_pdb after |
|---|---:|---|---:|
| `2026-11-29_landing_nf485_c1` / `_c2` (T1 call sites, R485-1 / 3 / 4) | 14 | 12 deletes + 1 add, 3 rewitness | 31,139 (T1 1,696) |
| `2026-11-29_landing_nf484_p1` / `_r1` (self flips: R483-1 pilot, R484-2 / 3 / 4) | 47 | none | 31,186 (T3 19,866) |
| `2026-11-29_landing_nf486_b1` / `_b2` / `_b3` (self flips: R484-1, R484-5, route B) | 29 | none | 31,215 (T3 19,865) |
| `2026-11-29_landing_nf487_d1` .. `_d4` (call sites, GetHDMusicDir fix, R485-2 pilot) | 15 | 20 deletes + 5 adds | 31,232 (T1 1,680) |
| `2026-11-29_landing_nf488_b1` / `_b2` (self flips: R486-1, R488-5) | 23 | none | 31,255 (T3 19,863) |
| `2026-11-29_landing_nf489_u1` / `_u2` / `_p1` / `_t1` (destructor name fixes, self-retype pilot, R487-2 deletes) | 16 | 2 replaces + 9 deletes | 31,267 (T3 19,855) |
| `2026-11-29_landing_nf490_b1` / `_b3` / `_b4` / `_b5` (empty models, access-only selves, inherited slots) | 75 | none | 31,336 (T3 19,838) |
| `2026-11-29_landing_nf491_b1` / `_b2` / `_b3` / `_c1` (self retypes: pointer -> reference, const, integer, one class pilot) | 87 | 7 replaces | 31,396 (T3 19,777, T1 1,702) |

Since the round started on 2026-11-28: agree_pdb 31,023 -> 31,186 (+163), T1 1,763 -> 1,696, T3 19,886 -> 19,866.

Yield per agent this round: NF484 47 rows (10 pilot + 37 after rulings), NF485 14 rows plus research (R481-3 cut closed, R481-7 destructor
lines confirmed, two proposed mislabels, GetDVDMusicDir / GetHDMusicDir). Rulings R484-1..6 and R485-1..4 are in BRIEF_NF_BATCH.md.

**Where the queue stands.** The no-header routes are nearly spent:
- self-flip pool: after NF484 about 400 rows open; the no-header remainder is the 14 (b) rows (R484-1: `access_fix.py --virtual`), the 22
  via-intermediate rows (R484-5) and 2 test ports. NF484's step 2 landed 0 of 76 header-chain rows: the usual blocker is row code using its
  stand-in's members, which the shared header lacks or makes private. Everything else needs add-only header opt-ins (equiv_check per batch).
- call sites: gen14 produced only 27 of NF481's 176 residue-next lines; the 159 left need generator extensions or ports.
- research name fixes (0x0042DED5; 0x004E0D7E / 0x004E424B) are their own gated batches.

**NF486 (round 5).** 29 self flips, no header change: NF486's blocker ranking (corrected by NF488: 48 of 159 rows are generator / layout limits, not 66 of 177) found no add-only header member that unblocks any row on its
own (5 eligible members, 0 rows unblocked); the blocker is row code written against stand-ins. Self-flip yield per agent: 43, 47, 29.
R484-6 recheck: namegate over the 49 earlier flips, all no worse. Coordinator inventory `pending/2026-11-29_self_edit_classes/`: 693
landed selves differ from a unique PDB name only in access / virtual / const letters (both name sets), and 1,540 only in parameter / return
types (one PDB overload, both sets): the largest single-edit classes left. Total since 2026-11-28: agree_pdb 31,023 -> 31,215 (+192).

**NF487.** 15 rows: a generator parse fix (fastcall `@x@4` stand-ins), the GetHDMusicDir research fix, a new parameterless-member shape and
the R485-2 pilot. The call-site lane is nearly spent: 23 extension lines and 123 ports left of NF481's 159. Signature class check: of the
1,540 signature-only selves, only 19 differ by wchar_t (`G` / `_W`) and 14 by class key or integer width; the rest are real stand-in
parameter / return types (a self retype route, self + callers as a unit). Total since 2026-11-28: agree_pdb 31,023 -> 31,232 (+209).

**NF488.** 23 self flips (20 rows that model their own class, 3 route-B rows with the base-callee drop). Self-flip yield per agent: 43, 47,
29, 23. The stand-in-member respell pilot found no fit (the stand-in fields are really the derived class's own PDB members: R488-4 route).
Access-only triage (337 rows): none is an ordinary self fix; 164 wait on R488-3 (slot instead of RTTI label), 23 are unit candidates for a
coordinator unit_fix wave, 32 have a PDB name another address claims (research). Total since 2026-11-28: agree_pdb 31,023 -> 31,255 (+232).

**NF489.** The two destructor selves (0x004E424B ~CHeroMorphDef, 0x004E0D7E ~CBossDef) with their catalog labels; their callers wait for
the class headers. The self-retype pilot was byte-equal on 14 of 14 rows (pointer -> reference, const, integer families). The 9 CInputProcess
stale lines went on a tightened census (NONE). Census-hole cross-check: of the 4,850 cached references the identifier rule cannot see, none
touches a spelling deleted on 2026-11-28 / 29 (current objects). Self-retype family ranking (NOTES): pointer -> reference same type 212
positions, reference to a stand-in -> PDB class 154, pointer -> reference other type 80, enum 69, pointer to another class 52, const ~60,
integer ~40. Total since 2026-11-28: agree_pdb 31,023 -> 31,267 (+244).

**NF490.** 75 rows, the best yield of the round: 68 access-only self fixes under R488-3 (own-class slot instead of an RTTI label), 5 empty-model rows, 2 inherited slots. Total since 2026-11-28: agree_pdb 31,023 -> 31,336 (+313).

**NF491.** 87 rows of self retypes (85 selves, 8 units with callers), the largest batch set of the round; 9 rows need a shared-header edit (T3), the class-type family is a port (R491-4). Total since 2026-11-28: agree_pdb 31,023 -> 31,396 (+373). Codex pass 31 is being verified (agent C31L) and lands next; no new row-editing naming agent until its headers are in.
