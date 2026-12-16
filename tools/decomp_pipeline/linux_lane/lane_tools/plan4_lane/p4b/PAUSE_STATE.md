# Agent B (PLAN4 round 7): state at the pause (2026-12-16, context)
S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane `$S/p4b/`. Earlier: PAUSE_STATE_round6.md .. _round1.
Worktree `$S/wt_p4b7` removed at the pause. Round-7 scripts: gate7.sh / dry7.sh (+dry_check7.sh) / reset7.sh / commit7.sh (all on wt_p4b7;
for round 8 copy them with the worktree name changed).

## Done this round
| commit | item | moves | status |
|---|---|---:|---|
| (for_A.tsv line) | FIRST CHECK: the GGame / GInkeyBuffer / GScratchBuffer thin thunks give 6b 0 clashes (HEAD debt "the landed parent unit carries it"); 7b 0 LNK2005. The homes 0x00413200 / 0x009F49B0 / 0x009F4A00 do not block the pairs; selection-only fix not needed (inferred not possible cleanly) | 0 | sent |
| de6564ded8 (landed 641c2ebe6e) | P4B_EP9: GGame + GInkeyBuffer thunks, GScratchBuffer initializer + 9 binders respell, GScratchBuffer + AttitudeStrings rewitness | 5 | landed |
| daed6440d3 | P4B_STL3: C5-R1 pilot 15/21 EQ (13 header, 2 widened) + GScratchBuffer thunk 0x0122A9F0; 9 T3 lines | 19 | queued; gated PASS at 492f3f53e8 |

## Open (exact next steps)
1. **C6 P4B_STL2** (not started): claim `stlport/fable_containers.h` with the coordinator first; threshold 30 %. Fold in A's for_B items (copy at
   `$S/p4b/stl3/for_B_copy.tsv`): 0x00AA9330 (CRetailChunkArray operator= -> vector<CCountedPointer<CChunkedFileChunk>> operator=), the 3
   TransferableVector vftables 0x01257178 / 0x0125718C / 0x012571A0 (T3 per A-R2 unless the vector route makes them real), 0x00A46420 and
   0x0064F885 (counted pointer, D5), 0x01241D68 (float datum, `?g_value_01241d68@@3MA`, likely __real@40200000).
2. **GAME_REG_KEY**: binder edit staged at `ep8/held/EULA_DoEULAThings_00401fe0.cpp`; needs a fable_string.h `CCharString::GetString` opt-in;
   fold in only if that opt-in is a parents-first-safe guarded add-only change (else its EP8 T3 line stands).
3. Follow-ons of STL3's T3 lines (each one round): 0x008843F0 unit with 0x00884120 / 0x00884490 widened (4-arg `_M_create_node` definers);
   0x006F5C10 `_M_decrement` with FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY (scaffolding opt-in) probe; V6 rows wait on the R7b batch.
4. Possible tools item (told the coordinator): strongdef_check excuses a thin row's copy as "landed parent unit carries it" only when the parent
   is not a kit row; judging it by the kit-row parent's HEAD object would let a pair kit carry parent + thin row together.

## Tools (round 7)
- `ep9/`: ep_build9.py (= ep_build7 without the initializer-includer skip), merge9.py (respell + rewitness + OPTION_S of the includer), rebuild9.sh.
- `stl3/`: probe.py / p.sh (compile HEAD + port at the row path, LEAFEQ; AUTOMAP=1 maps callee pairs), pkscreen.sh (gained NEQ copies), widen.py
  (iterator traits / fifth tree parameter), assemble.py (row text = HEAD header + note + port), build3.sh (respell_batch prep/hand/build),
  compose.py (+ thunk kit P4B_T9F via fixthunk.py), STL3.tsv, rows.tsv, port/ (final texts), hdr/ (measured header ports).
## Traps (round 7)
- A thin row whose parent is a kit row: 6b CLASH (see Open 4). Parents-first.
- An includer of a respelt initializer needs an OPTION_S line, or 7b reads HEAD's static-pair LNK2005 under the new name as gained.
- A header port that LEAFEQ-passes can still gain pick-any copies that pk_all grades NEQ (vector copy ctor, _M_decrement): run pkscreen first.
- Gate 3d finds definers of an old spelling that respell_batch's definer_check misses (0x00884120 / 0x00884490).
- A table witness can be moved to the initializer with a `rewitness` TABLE_CHANGES line (closes `_$E1` rows left standin).
