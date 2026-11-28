# 2026-11-28 — naming resumed: plan (Account A)

Owner (2026-11-28): "Pull from remote, then start working on continuing naming based on the latest naming audit. Use two agents opus 5.5
high. Make a plan first to be efficient." This lifts the 2026-11-26/27 naming pause.

## Starting point
- **Pulled:** FullDecomp at d820e327ab. FullDecomp-B is already merged (dceeeacb04).
- **Audit:** `rebuild/candidates/manual/audits/2026-11-28_naming_header_inventory/README.md`.
- **Tracker** (`naming_status.py`, 2026-11-28): agree_pdb 31,023 of 64,184; tiers T1 1,763, T2 27, T3 19,886.

## Where the cheap, certain gains are: the T1 / T2 queue
T1 means the target's PDB name is already proven and only callers (or the self) still spell it differently. An address flips to
agree_pdb once every spelling of it is fixed. The non-PDB spellings of the T1 / T2 targets, classified by how they differ from the PDB
spelling (scratch analysis of `status/OPEN.tsv`):

| Difference | Spellings | Caller rows | Route |
|---|---:|---:|---|
| same identifier and tail, scope token differs (made-up class / struct name) | 286 | 255 | **script**: scope rename, objsec ALL_EQ under one rename |
| same scope and tail, identifier differs | 37 | 29 | script: `access_fix.py --rename` |
| same name and scope, access / const letter only | 16 | 16 | script: `access_fix.py --binders` |
| same name and scope, parameter / return tail differs | 592 | 429 | **agent A**: caller-side signature ports |
| same scope, identifier and tail differ | 120 | 113 | agent A |
| same identifier, scope and tail differ (made-up namespaces such as `Row00e80d60`) | 692 | 606 | **agent B**: scope + signature ports |
| everything differs (made-up namespaces, data) | 620 | 544 | agent B |
| C / data symbols (`_g_..._<va>` -> PDB data names) | 364 | 272 | agent B |

## Plan
1. **Coordinator, scripted routes first** (owner, 2026-11-23: anything a tool can do correctly is done by a tool):
   - add a scope-rename mode to access_fix.py, then run it with `--rename` and `--binders` on the T1 pool;
   - land the results with land_scripted.py: staleness, unit atomicity, recheck;
   - table lines per the ref_scan rule: `delete` W when no landed row references it any more, `rewitness` when the witness moved;
   - unit3 (51 deferred units) after these.
2. **Two agents, Opus 5.5 at high effort, partitioned by CALLER ROW**, so no source is edited by both. Each caller row goes to the agent
   that owns most of its spellings, and rows the scripts handle are taken out first.
   - **Agent A (NF480):** signature-tail ports. The caller's local declaration is retyped to the PDB parameter and return types. Build
     the retype step as a script, extending NF324's retype rules. The proof is objsec ALL_EQ under the one rename.
   - **Agent B (NF481):** made-up scopes and data. Move the declaration out of its made-up namespace or class, retype it, and respell
     data globals to their PDB data names. Script first.
   - **Both:**
     - work target-complete where possible (all of a target's callers in one batch), so addresses flip;
     - hand back land_scripted-ready run dirs in batches (RESULTS.tsv, rows/, head/payload.json, TABLE_CHANGES.tsv), so the coordinator
       lands as they go;
     - prove every table line with ref_scan.
3. **Landing:**
   - batches without header changes land without a coordinator equiv_check (owner speed rule, 2026-11-25); a header change needs
     equiv_check;
   - release the agent's locks before landing;
   - after each finished piece: merge FullDecomp-B, commit, push (COORDINATION.md section 0); refresh the tracker.
4. **Not in this round:**
   - the T3 research pool (19,886);
   - agree_unverified (4,259);
   - the header-debt pool (32,479 local models).
   They follow once T1 is drained.

## Progress (2026-11-28)
| Batch | Rows | Table | agree_pdb after |
|---|---:|---|---:|
| `2026-11-28_landing_rename2` (coordinator, `--rename-pairs`) | 17 | 8 deletes, 9 rewitness, 1 add | 31,026 |
| `2026-11-28_landing_nf480_b1` | 13 | 7 deletes + 1 add, 1 rewitness | 31,031 |
| `2026-11-28_landing_nf481_b4` | 14 | 14 deletes + 5 adds | 31,042 |
| `2026-11-28_landing_nf480_t1` / `_r2a_1` / `_r2a_1b` / `_k1_1` (NF480 round 2) | 8 | 7 deletes + 1 add, 2 rewitness | 31,044 (T1 1,742) |
| `2026-11-28_landing_nf482_c1` (CTCInventoryBase class port, route B, 6 self flips QAE -> UAE) | 6 | 6 deletes + 3 adds | 31,054 |
| `2026-11-28_landing_nf481_b3` / `_b1` / `_b2` / `_b5` / `_b6` (NF481 round 2; 14 rows reverted at landing, r449d) | 78 | 58 deletes + 16 adds - reverts, 33 rewitness | 31,088 (T1 1,704) |
| `2026-11-28_landing_nf483_b1` / `_b2` (self-flip pool, route B) | 43 | none | 31,131 (T3 19,873) |

**What both triages show: T1 is mostly port-blocked.** NF481 found 945 of its 1,348 lines need a class-model port (special members,
vftables, classes with a shared header); NF480 found 481 port-blocked lines over 245 PDB classes with a flat tail (CLASS_RANK.tsv). The
call-site routes are nearly drained; the remaining yield is in the class-port route, which moves many lines per class but needs header
opt-ins and equiv_check.

Rulings: NF481 R481-1..6 and NF480 round 2 are in BRIEF_NF_BATCH.md. Tool fix: land_scripted.py lands a run's `tests/` with its rows.

Next round (two agents):
- **NF482 (new): class-port route.** NInventory::CTCInventoryBase first, then the NUISystem component family. Input: NF480's
  CLASS_RANK.tsv plus NF481's 945 skipped-port lines.
- **NF481 (resumed): call-site work.** Gate ungated_b3 and b1, split b2 by R481-1, q2 stub renames for the b4 test-link holds, destructor
  calls through stand-ins, friend lines for private data.

**After NF482 (2026-11-28 night).** Yield per agent today: NF480 21 rows (b1 13, round 2 8), NF481 14 rows (b4), NF482 6 rows (c1, about
363k tokens), coordinator rename2 17 rows. The class route is narrower than first thought: NF482 marks 840 of its 1,618 lines as vftable /
special-member ports; only the c1 shape (stand-in base, landed opt-in, no header change) is cheap. **Self-flip pool (coordinator count):** 485
landed rows whose self is the non-virtual spelling while both PDB name sets give the virtual one and rtti-vtables.tsv has the address in a
retail vftable slot (21 more with one PDB set; 86 + 12 with no slot). That pool, ranked by whether the row's base has a landed polymorphic
opt-in, is the next agent's main work (NF483), after the CTCInventoryBase remainder (R482-5).

**Late night.** NF481 round 2 landed 78 of 92 rows: a coordinator strict-header check (r449d) found 14 rows whose bodiless declaration of a
class with a header turned strict PASS into HEADER_POLICY, and they were restored (the rule is now in BRIEF_NF_BATCH.md and GOTCHAS).
NF483 landed 43 self flips from the 506-row pool (a 326 / b 14 / c 33 / d 133). Rulings R481-7..13 and R483-1..5 are in the brief.
Day total: agree_pdb 31,023 -> 31,131 (+108), T1 1,763 -> 1,704. Next: the R483-1 pilot and the header-chain collision rows (86) of the
pool; NF481's 176 residue-next lines and the R481-7 / R481-11 research; the 14 reverted rows as header-opt-in ports.
