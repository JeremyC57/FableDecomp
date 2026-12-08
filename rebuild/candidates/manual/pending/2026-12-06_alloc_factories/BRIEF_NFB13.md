# Agent NFB13 (2026-12-08): NFB12's follow-ups (`PRIORITY nfb13`), the account-B items first

You replace agent NFB12. Its eight runs landed (`batches/2026-12-08_landing_nfb12_*`). Its held work, flags and rulings are at
`pending/2026-12-08_nfb12_held` (README, AGENT_*.tsv, DEF58IT_TRIAGE.tsv). Queue lines: `acctB_b12b17` first, then `PRIORITY nfb13` in
`rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. All items are A's landed rows, their selves and their bindings.

**If account B's log asks for a naming change that blocks one of its rows while you run, the coordinator may interrupt you for it.**

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows). None of the addresses below is.
- Never edit B's landed rows (the B-authored records `batches/*_landing_acctB_*`), and never edit B's 0x00C2CBD0 source, which A's pkdtor
  thin rows include.
- You change only A's landed rows, their selves, catalog labels and reloc_bindings lines.
- If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.
- Not yours: the Q59-2 line (0x00616580 / 0x0075D8B0 / 0x00B2EB20), which waits on the owner.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB13; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at the commit named in the coordinator's spawn message, which has every NFB12 landing. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for the unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you. This brief and `pending/2026-12-08_nfb12_held/` are newer than `$W`:
  read them there. If a row's source there differs from `$W`'s when you hand back, port from the main checkout's.
- Agent T1B13 (tier 1b, script rows) runs at the same time in `$S/w23/wt_T1B2` / `$S/w23/agentT1B13`: do not touch either.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.9 GB free machine-wide, with two agents running. Keep `$A` small and delete object trees once a run is recorded.

## Read
1. `pending/2026-12-08_nfb12_held/` (README, AGENT_*.tsv) and `pending/2026-12-08_nfb11_held/`.
2. In `pending/2026-12-06_alloc_factories/`:
   - `BRIEF_COMMON.md`, `BRIEF_DEF.md` and `BRIEF_DEF59.md` (respell / port method, gates, hand-back);
   - `BRIEF_NFB12.md` and `README.md`.
3. NFB12's landing records `batches/2026-12-08_landing_nfb12_*`: READMEs and AGENT_README.md, above all `_cam`, `_shape2`, `_nfb9b`, `_pkdtor`.
4. The newest lines of `docs/pipeline/GOTCHAS.md`. Three of them matter most:
   - Run `coordinator/symeq.py` on every gained `??_G` / `??_E` against a landed object; a pk `NOADDR` copy can become an NF532-4 NEQ once
     your run respells the address it sits at.
   - **The lander compiles with the catalog's `CompilerFlags`, never the row's `// Flags:` line.** Put any flag change in CATALOG_CHANGES.tsv
     and grade with the catalog value.
   - Re-run pk against HEAD's objects as the lander does: a copy that HEAD already had wrong surfaces as "gained" when your respell changes
     its hash (nfb9b).
5. Tool kits: NFB12's `$S/w23/agentNFB12/tools/` and `runs/*/` (read only), `$S/w23/agentNFB10/tools/` (gates.sh),
   `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`, and the shared gates in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit":
  - byte purity;
  - add-only opt-ins in shared headers, with a ppid proof per header;
  - strict headers + strict leaf;
  - exact PDB spellings (a name from one PDB set is used as proven, and noted);
  - one address, one name everywhere: self, bindings, callers, catalog;
  - STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **R-NFB11-3 (coordinator):** a binder-only port may land non-strict when strict stays exactly as at HEAD. Say so in the run README;
  the header reconciliation is its own unit.
- **Header set (add-only):** engine/CTCShapeManager.h / NShape_*.h, the CAmbientCube header, engine/QuadricOptimiserTypes.h,
  engine/COptimisedPrimitive.h, engine/CSymbolMap.h, engine/CInventoryDef.h, engine/CTCInventory*.h, engine/NProgressDisplay.h,
  stlport/fable_containers.h / fable_map.h, the navigator / fill / CVectorMap headers your rows need, and the headers of any other A row your
  runs port, and the camera-manager / NCameraModes headers.
  - B added opt-ins in several of these today: never rename or remove one.
  - Not yours, so request these in HEADER_REQUESTS.tsv: NScript / CQ_* / CV_* / CScript* / CWorld / CThing* (agent T1B11),
    CCountedPointer.h, libpk/*, engine/CCreatureAction_*.h / CCombatAction_*.h.
  - A rename or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **fold_list.tsv** is the coordinator's: propose a line in FOLD_LIST_ADDS.tsv with its proof (bytes + both PDBs); never edit it.
- **TABLE_CHANGES.tsv:**
  - one line per (symbol, target), witnessed by a row of the run (a duplicate pair makes apply_table refuse the whole table);
  - a line witnessed outside the run goes in HAND_TABLE_CHANGES.tsv instead.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
0. **`b12b17`** (account B's acctB_b12b17, queue lines 14463-14465; B landed `batches/2026-12-08_landing_acctB_b12b17`): first, because naming
   that blocks B is a priority.
   - 0x00AC20D0's self becomes `?Sizeof@CVertexBufferBase@@QBEKXZ` (Ego_r + FableWin per B). Check the possible identical-body sharing B notes
     on the queue line both ways (one name per address).
   - 0x00A58720's self becomes the anonymous-namespace `??RCTransformWorldCoordsToPlaneCoords@?A0xfeefc00d@@QBE?AVC2DVector@@ABVC3DVector@@@Z`
     (FableWin). Mind RN67-5 / RN67-6 on `?A0x` spellings.
   - 0x004416E0's callers bind its `__false_type` `_M_insert_overflow` spelling (the self).
   - Check every name against both PDB sets yourself.
1. **`cam2`** (B's acctB_b12b14 leftovers, F-NFB12-1): port the stand-in binders 0x00698D10 / 0x00699970 / 0x00698F50 / 0x0056BE00 so they
   bind cam's respelt addresses by their selves, and give 0x0069E6E0 its retail self.
   - Then T3 nf314 / nf295 resolve: put their exact lines in T3_PULL.tsv.
   - Then land NFB12's held drafts 0x00697E20 SetCameraMode and 0x0069C2F0 Reset in the same run (`batches/2026-12-08_landing_nfb12_cam/held/`);
     regrade them at your HEAD first.
2. **0x00A25530** (acctB_b12b13 line 2): only if its T3 lines (access1 / access2 / nf317 / nf321) resolve within your scope. Otherwise record
   why and leave it.
3. **`shape3`**: F-NFB12-2 (the stand-in bindings under witness 0x00762E10) and 0x007624E0 with T3 nf303's EShape line (F-NFB11-1).
4. **`pkself`**: the two two-spelling targets pkdtor's witness table showed. 0x00C2C8F0's self is the made-up
   `?HandleBlockParryEvent@CCombat_00c2c8f0@@...` while the table binds `?HandleEvent@CEventScript@@QAEXPAUCEvent@@@Z`. 0x00C19250's self is
   `??1CListNode_00c19250@@QAE@XZ` while the table binds ??1PKCTRRedblackTree (QAE and UAE). Identify each from bytes, callers and the PDB sets,
   and give each address one name. B's 0x00C2CBD0 binds both: if its spelling is the wrong one, record that for B in RULINGS_NEEDED.tsv.
5. **D-NFB12-1** (0x00B97A80 binds 0x00B97250 by a stand-in name) and **F-NFB12-4** (F-NFB11-4 / -5: 0x00C36340, 0x00AD3720), where small.
6. **Only if context remains:** the remaining fills (NFB12's fillnav1 TRIAGE.tsv; 0x0085D6C0 needs a CThingMapCell model first) and
   F-NFB12-3 (the CSymbolMap header port of 0x006F9BE0 / 0x006FD400).

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- Each run uses the land_scripted form:
  - RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv (out-of-run witnesses only), relabel.tsv;
  - rows/, tests/, orig/ (from the main checkout when it is newer), head/, HEADERS/ (mirroring rebuild/include);
  - EXPECTED_MOVES.tsv, with each `from` value as the tracker reads it at `$W`; evidence/ (including symeq of every gained deleting
    destructor); README.md (which B request it serves).
  - A T3_PORT_QUEUE line the run resolves goes in its T3_PULL.tsv (exact line). Catalog flag / toolset changes go in CATALOG_CHANGES.tsv.
    descriptive_names.tsv removes go in DESCRIPTIVE_REMOVES.tsv.
- Root files:
  - NOTES.md (with the count) and the landing order;
  - FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv;
  - runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, with a header line).
  - List every reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report: per run, rows respelt / held, which B request it serves, header opt-ins (with macros), rulings needed.
