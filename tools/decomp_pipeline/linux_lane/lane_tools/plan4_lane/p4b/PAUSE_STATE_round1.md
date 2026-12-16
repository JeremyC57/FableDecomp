# Agent B (PLAN4 round 1): state at the pause (2026-12-16, about 12:50 UTC)

S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: `$S/p4b/`. Wave 1 of the brief is done.
Stopped between kits (context). Nothing is half-done; the worktree `$S/wt_p4b` is removed at handback.

## Committed (kit folders only, pushed to origin FullDecomp)

| commit | kit | rows / pairs | tracker moves | coordinator status at pause |
|---|---|---|---:|---|
| 31ec367046 | N4_TOOLS3b (tools) | 0 | 0 | applied as 5bb661c791 |
| f8792348e8 | P4B_TOOLS_DW (tools: gate step 4w, `coordinator/kit/datum_witness.py`, ruling R1b) | 0 | 0 | applied as c936378376 |
| 25836c59f6 | N4_FIX2 | 0 (one test driver) | 0 | landed as 121eb4ca4e |
| fda5b0d9b3 | P4B_EP0 (screen 71/73 EQ + 5 pairs) | 10 owners | 15 | landed as 7b959943b4 |
| d643e95c6a | S1_QM2 (CQuestManager.h round two) | 4 | 3 | landing at the pause; agent B's claim on engine/CQuestManager.h ends when it lands |
| 76d63bf49d | P4B_EP1 (59 pairs) | 118 owners | 177 | queued behind S1_QM2; gated at 04a686979e (contains EP0); a census follows its landing |

## Tools and data in the lane (reuse)

- `$S/p4b/ep_build.py KIT DATUMS.txt` (run from a clean worktree root): writes a pair kit (thin-row source + behaviour test, OWNERS,
  OPTION_S, LEAFEQ, TABLE_CHANGES delete, ORACLE_EDITS PDB atexit name in either PDB form, DATUM_WITNESSES). EXPECTED_MOVES comes from the
  dry run. Add HDR_AS_HEAD lines for initializer owners whose HEAD text has header warnings (EP1: 6).
- `$S/p4b/ep0/SCREEN.tsv` (73 pool (1) datums graded), `PRECHECK.tsv`, `ep0_screen.py`, `precheck.py`.
- Dry run: `$S/p4b/dry.sh KIT OUT "addrs"` uses names14's dry_check (no step 4w), so stage the witness lines as an oracle replace in a
  measurement copy (`<KIT>a`, see the EP1 commands in this session) just for the dry run; never gate or land that copy.
- `$S/p4b/gate.sh KIT OUT`, `$S/p4b/reset.sh KIT`, `$S/p4b/commit.sh KIT "subject"`, `$S/p4b/g.sh TAG addr...` (quick regrade).
- S1_QM2 sources: `$S/p4b/qm2/` (QM2.tsv, qm2_kit.py, edits/, dropped/ = the 0x004AFDD0 port that regrades but 6b-clashes).

## Coordinator approvals at the pause (do these next, in this order)

1. **The R7 no-build C5 variant list first** (its ruling has latency): the C5 addresses of `_Rb_tree<>` / `_Rb_global<bool>` /
   `_Rb_tree_node_base` with every landed spelling (std / Lionhead-over-std / `??_7`; start from `plan3/nwlib.py std_owner`), sent to
   the coordinator, who gets ruling R7. No build.
2. **P4B_EP3**: pool (2) under ruling R2, a 20-pair pilot, threshold 40 %, with the two 32 B array pairs (0x012294A0 / 0x01229DF0) folded in
   (not gated alone: under-five rule). Start order:
   - a no-build table per datum: PDB name and type, every binder of the datum from the census pairs (not only the table witness), the
     initializer TU's includers and owner-TU copies (R2: type change inside the pair kit only with no other includers or copies, else
     parents-first in its own kit), whether the type has a shared header, whether it is a template static (then LEFT plus T3);
   - a one-pair probe: respell the initializer onto the PDB name and type, compile it, run `ep0/ep0_screen.py` on that object for `_$E2`;
   - then build the 20 with `ep_build.py`, dry-run, gate.
3. The four EP1 LEFT datums go on the B7 respell list (coordinator agreed).

## Traps for the successor

- **Step 4w check 3 stops the whole gate** when any other binder still spells a stand-in (or another letter) at the datum: the witness line
  fails. EP1's four LEFT datums would have done that. Pre-filter EP3 on every binder of the datum (census pairs), or carry those respells.
- **`$S/names14/dry/dry_check.sh` has no step 4w**, so a dry run reads no witness lines: build a measurement copy `<KIT>a` that stages the
  lines as an oracle replace, dry-run that, and never gate or land the copy.
- **`ep_build.py` assumes the single-object 10 B shape**: the test model destroys one object, and it takes the datum symbol from `rel[0]`
  and the destructor from `rel[-1]` of the screen's relocation list. Check both against the 32 B array thunks before they go in.
- The strict regrade prints `WARN RELOC_NAME: _$E2 -> <thunk> labelled ...` for every initializer: it does so at HEAD too, for the
  precedent 0x0121A2DC and for stand-in labels alike (checked at the pause), so it is not caused by the ORACLE_EDITS renames.

## Open items / next steps (wave 2, in brief order)

1. **Pool (1) remainder (P4B_EP2):** only 3 pairs left: the two 32 B CCharString-array thunks 0x012294A0 / 0x01229DF0 (datums 0x013BAB30,
   0x013BAE94; ReverseLoop stand-ins; a second shape, untested) and 0x0122A9F0 (initializer 0x01224270 has a landed includer 0x009F4A30, which
   would have to be carried as an owner). Below five moves alone: fold into P4B_EP3.
2. **The 4 EP1 LEFT datums** are B7 data binder respells (0x004CAA00, 0x007BF000 const letter, 0x00401FE0, 0x00A39010 access letter); each
   closes its pair after the binder respell; batch them with EP3 or a respell batch.
3. **P4B_EP3** (pool 2, ruling R2): 20-pair pilot, threshold 40 %. Not started.
4. **P4B_STL1**: ruling R7 waits on agent B's no-build C5 variant list (landed spellings). Not started.
5. **P4B_CPY1** (DRIFTED_24 recheck with git show), **P4B_DN1** (descriptive note script): not started.
6. Relays from agent A for P4B_CP1 (no action now): `$S/p4a/for_B.tsv` lists 0x00A45D20 `??1?$CCountedPointer@VCUnprovenPointee_00a45d20@@@@QAE@XZ`
   (callee of E1 row 0x00A46420) and binder 0x0064F885 (NPlayerGui::CCountedPointer<CQuestInfoElementBar> stand-ins). Agent A holds
   engine/NPlayerGui_CDrawQuestInfo.h (P4A_VFT1): do not stage it.
7. Findings for the coordinator (in READMEs): landed 0x004B01B0 carries a pick-any ContainsRegion copy against the NODUPLICATES home
   0x004AFD80 at HEAD (S1_QM2); EP0's README said "no LNK1169" for the per-row pair links, but each ends with the LNK1169 summary of its one
   static LNK2005 (EP1 README corrects it).
