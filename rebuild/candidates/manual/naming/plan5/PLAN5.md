# PLAN5: the naming queue split between Claude (three agents) and Codex

Owner, 2026-12-17:
- "once the census finishes change plan to use 3 opus 5.5 medium agents. and we will have codex help as well. give me the fastest and
  most efficient plan that takes into account the work being split between you and codex ... so that codex and your work are split
  in a way that they interfere with one another as little as possible".
- "codex is capable, it just needs good directions and prompt".
- "keep in mind we want to split the naming queue work from the naming queue here".
- "the codex is using the full decomp branch, just not pushing to it at all".

PLAN5 replaces PLAN4's order and lane setup. PLAN4's rules stay in force: the gate, rulings R1 to R10, EXTRA_RULES, the efficiency budget.
Base: the census at **ef39827c7d** (commit 23d5d0c64d). It is a from-scratch rebuild in a new container, and its grades are unchanged
row by row.

## 1. The split in one table

| Lane | Who | Branch / queue | Families (`LANES.tsv`, address lists in `assign/<lane>/`) | Open records |
|---|---|---|---|---:|
| **CODEX** | Codex | pulls `FullDecomp`, never pushes; returns kit packages through the owner, landed by the coordinator | libpk C8 / D8, audio and SDK C9 / D9, vftables class-first C2 / D2, game tail C10 / C11 / D11 / D12 / D13, C4 | **5,153** |
| **A** | Claude agent A (identity) | FullDecomp, coordinator queue `landq2` | RTTI and PDB identity: E1, E2, E3, A1, A2; PDB hints C7 / F1; signature respells B2 / B6a | 1,891 |
| **B** | Claude agent B (STLport) | FullDecomp, `landq2` | STLport C5 / C6 / D7 / B8; counted pointers D5 / D5b | 4,786 |
| **C** | Claude agent C (respell and data) | FullDecomp, `landq2` | data and initializers B7 / C3 / D3 / C1 / D1; respell header rounds B1 / B3 / B4 / B5 / B6b / B6c / B6d / B9; D10 | 3,983 |
| parked | nobody | - | D4 (7 of 542 have an RTTI owner, PLAN4 ruling), D6 (shared stand-in names), R0, U0 | 2,071 |
| | | | **total = the tracker at ef39827c7d** | **17,884** |

### Why Codex gets these families
- **Bulk best-guess naming** is the one route PLAN4 never piloted. It is also the work Codex already did at scale in pass 33:
  1,351 respell units, 905 rows landed, 653 tracker moves in one day of landing.
- **The evidence is in the repo, the exe and public SDKs.** It needs no scratch-only data. The TPI extracts and the census cache, which
  the identity and STLport lanes need, stay with Claude.
- **The families barely overlap the other lanes.** Codex's addresses touch 4,712 landed rows. 3,240 of them are touched by no other
  lane and are reserved for Codex (`RESERVED.tsv`, kind `row`). Only 1,472 are shared (`SHARED_ROWS.tsv`). In the families Codex does
  first, the shared share is small: libpk / audio stand-ins D8 55 of 724 rows, D9 21 of 259, vftables C2 17 of 200.
- **47 shared headers are Codex's alone** (`RESERVED.tsv`, kind `header`): every landed includer of each is a Codex row or a row no
  lane touches. They are mostly libpk and Sal / audio headers.

## 2. Two work queues, one landing path

1. **Codex works from `FullDecomp` and never pushes** (owner). It pulls `FullDecomp` and works in its own checkout. It returns
   **kit folders** in the PLAN4 kit format (`pending/2026-12-17_codex_plan5/<KIT>/`) as a zip that the owner hands to the coordinator.
   Each kit records its base commit; `FILES.tsv` gives every staged file's `head_sha1`.
2. **The coordinator lands Codex kits through the same gate** as the Claude kits (`landq2.sh` -> `land_followon.sh` -> kit
   `land_check.sh`). Codex kits get their own queue lines (`KIT_DIR=rebuild/candidates/manual/pending/2026-12-17_codex_plan5`,
   tag `cx`). They are interleaved with agent kits, Codex kits first when both wait. The work queues are split: Codex's families and
   Claude's never overlap. Landing stays serial because there is one checkout and one set of global tables.
3. **Feedback:** the coordinator writes one line per Codex kit to `plan5/codex/FEEDBACK.tsv` on FullDecomp: kit, landed commit or
   `held`, the failing gate step, the log line. Codex reads it after each pull and rebuilds a held kit on the current tip, or drops it
   with a reason.
4. **Staleness:** a kit whose `head_sha1` no longer matches at landing (because a Claude kit landed on the same file first) is held
   with `stale` in FEEDBACK.tsv. Codex rebuilds it on the new tip. The coordinator never rebases Codex's edits by hand.
5. **Reservation:**
   - Claude agents never stage a row, header or address in `RESERVED.tsv`; they list it LEFT.
   - Codex never stages an address in another lane's `assign/` lists.
   - A `SHARED_ROWS.tsv` row is staged only after grepping the pending kits on `FullDecomp` (Claude's and Codex's queued ones). The
     first landed edit wins.
6. **Global tables** (`reloc_bindings.tsv`, `self_symbols.tsv`, `descriptive_names.tsv`, the catalog, `T3_PORT_QUEUE.tsv`, labels)
   change only through kit files (TABLE_CHANGES, SELF_SYMBOLS, DESCRIPTIVE, LABELS, T3_ADD), which the gate applies. Codex never
   hand-edits them.
7. **Shared headers outside `RESERVED.tsv`:** only guarded add-only opt-ins (`FABLE_RETAIL_<CLASS>_<WHAT>`, default off), and every
   other includer's preprocessed text must stay unchanged. Codex lists such headers in its kit README under "Header claims". The
   coordinator records the claim in `COORDINATION_CLAIMS.tsv` and keeps Claude agents off that header until the kit lands or is
   dropped.

## 3. Capacity (the container has 4 cores)

- **Claude:** at most **two agent gates at once**. Every agent gate and tools replay runs under `$S/gate_slot.sh` (two flock slots). The
  landing queue and census deltas use the remaining cores.
- **Census delta** after every 6 Claude landings, after any shared-header change, and after each landed Codex batch.
  `final.sh`'s `inv.py` recompiles only stale rows. A header change recompiles all of its includers.
- **Agents:** three, model opus, effort medium (owner). Briefs `AGENT_A_BRIEF.md`, `AGENT_B_BRIEF.md`, `AGENT_C_BRIEF.md` in this folder.

## 4. Order of work

**Codex** (details in `codex/START_HERE.md`), in this order:
1. D8 and D9 (libpk / audio stand-ins, nearly exclusive rows), then C9 and C8.
2. C2 and D2 (vftables, class-first).
3. D13, D12, C11, C10, D11, C4 (game tail).

Kits are one class or module each, 20 to 60 records.

**Agent A:**
1. Round-15 queue from `plan4_lane/p4a/PAUSE_STATE.md`:
   - 0x007F77C0;
   - 0x008CFF60;
   - 0x00857F30 with binder 0x0066A690;
   - 0x006AF700, after a claim ruling;
   - the 0x00B21630 kit, then 0x00B06060;
   - 0x008ED2B0 (option a: a claim on CTCContainer.h is granted).
2. Rerun r12 pass_kinds at the current tip, then the R11b letter and signature rows.
3. E3 follow-ons (465 open), E1 ranked rows (539), C7 (380) with TPI witnesses, B2 / B6a signature batches (318).

**Agent B:**
1. Round-13 queue from `plan4_lane/p4b/PAUSE_STATE.md`:
   - 0x005B3167 with 0x01229B40 (ruled option b);
   - the 0x00ACA830 / 0x00AD6740 parents-first pair;
   - the 0x00A609C0 model;
   - the `_M_create_node` route;
   - the 0x006F5C10 truth fix;
   - the C6 leftovers.
2. C6 by container class, largest first (2,222). Measured rate: STL1 to STL4 and R7FIX2 moved 10 to 28 each. Batch by one shared
   model per kit (STL2's pattern) to raise it.
3. D5 counted-pointer unit (560; it unblocks agent A's 0x0054E4F0), then D5b, C5, D7, B8.

**Agent C** (new lane):
1. **Tools first (one round):** replay landed kit P4B_R7FIX (a `--headers` kit) through the patched `respell_batch.py` (46a7df2bfa).
   Its kit files must reproduce, or any difference must be explained. Header rounds depend on this patch, which so far has only had a
   count check.
2. Data and initializer pairs: C3 / D3 data lines first (536), then the `_$E` / atexit rows that close through them (C1 / D1, 580),
   and B7 (293). Route: P4B_EP1..EP9; read `plan4_lane/p4b/PAUSE_STATE_round*.md` for the EP lessons.
3. Header rounds by ranking (B3 / B4 / B6b / B6c, 1,409), one header per kit. The B5 / B6d splits come after.

## 5. Estimates (from measured rates; replace after the first round of each lane)

| Lane | Measured basis | Expected |
|---|---|---|
| Codex | pass 33 naming: 67 % of units landed; 653 moves on the landing day | about 3,000 to 3,500 of its 5,153 records in its first two passes, about 1 to 2 weeks |
| Claude, three agents | PLAN4: about 37 moves an hour for two agents early, about 17 late (cheap pools spent) | about 25 to 40 an hour for three, about 300 to 500 a day. The queue caps out near 40 kits a day. |
| Everything open | 17,884 records | about **3 to 5 weeks** with both sides running, against 5 weeks to 3 months for two Claude agents alone |

The parked 2,071 records (D4 and D6 mostly) need a new route each. They are re-measured after the first census of PLAN5.

## 6. Stop rules (unchanged in spirit)

- **Budget:** one build round per row or unit. A failure gets a T3_ADD line plus a FINDINGS note, then move on.
- **Kit size:** a kit under five moves is not built alone.
- **Pilots:** a new route starts with a pilot kit of about 40 rows. Below its threshold, park the family with one T3 family line.
- **Codex** applies the same budget to its own kits (`codex/RULES.md`).
