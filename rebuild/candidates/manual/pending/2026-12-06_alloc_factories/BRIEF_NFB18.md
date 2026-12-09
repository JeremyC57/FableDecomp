# Agent NFB18 (2026-12-09): `PRIORITY nfb6`, the SalSw wave (resume after NFB4)

Queue lines `PRIORITY nfb6` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. The wave's home is
`rebuild/candidates/manual/pending/2026-12-08_nfb2_salsw_wave/` (README with rulings R-NFB2-1..3 and R-NFB4-1..4, AGENT_CLOSURE.tsv,
nfb4/ with the stage resume point `nfb4/stage/README.md`). Everything in the closure is A's landed rows, their selves, catalog labels and
reloc_bindings lines.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows), and never edit B's landed rows
(`batches/*_landing_acctB_*`). B's 0x00C5B7C0, 0x00C724F0, 0x00C71E10 / 0x00C71E90 are users only: regrade them read-only at the end, never port.
If a fix needs a B row, write it in RULINGS_NEEDED.tsv and move on. Account B is stopped (owner: no relaunch).

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB18; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at commit ba0073c239, which has every landing so far. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you.
- **Agent NFB17 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentNFB17`: do not touch either. Its addresses are STLport tree finds
  and their binders, 0x004AC8A0 / 0x00519F50, 0x00C09380 (~CSoundSystem) and 0x00C46860. Its headers are stlport/* and libpk/CSoundEventManager.h.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.9 GB free machine-wide, with two agents running. Keep `$A` small; delete object trees once a step is recorded.

## Read
1. The whole wave folder: README.md (rulings), AGENT_NOTES.md, AGENT_CLOSURE.tsv, nfb4/AGENT_NOTES.md, nfb4/AGENT_CLOSURE.tsv,
   nfb4/AGENT_RULINGS_NEEDED.tsv, nfb4/stage/README.md, held/, runs/. Agent NFB4's work dir `$S/w23/agentNFB4/` (read only) holds its overlay,
   probes and tools (`x/probe/vtp.cpp`, the vtable census).
2. `pending/2026-12-08_nfb13_held/` (H-NFB13-1, the g_OpenAL family off CSalOpenAL, AGENT_HELD.tsv) and the `land1115gb` lines of
   `naming/NAME_FIXES_QUEUE.tsv` (0x00C5ACB0 is `?CalcParams@CSalSwBaseVoice@@AAEXPBVCCodaSource@@_J@Z` there; the landed self is ScheduleSound).
3. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF59.md` (method, gates, hand-back), `BRIEF_NFB16.md` (the latest form).
4. Records with the same shape: `batches/2026-12-08_landing_nfb4_voice0`, `batches/2026-12-08_landing_nfb16_pkctr1` (a header-emitted vtable).
5. The newest lines of `docs/pipeline/GOTCHAS.md`, especially: run_template never installs HEADERS/ (the coordinator does; you still ship
   them under HEADERS/ with a ppid proof); symeq every gained `??_G` / `??_E`; RN564-2 condition 4 is a substring test.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity; add-only opt-ins in shared headers, ppid proof per header; strict headers +
  strict leaf; exact PDB spellings (a one-PDB name is used as proven and noted); SDK names (GameCODA) are one-source names and take a
  DESCRIPTIVE_NAMES line; one address, one name everywhere: self, bindings, callers, catalog.
- **The rulings are decided; apply them, do not reopen them.** R-NFB2-1 (one name per address, no alias lines), R-NFB2-2 (forced self
  flips accepted), R-NFB4-1 (retail slot order as an add-only opt-in in engine/CSalVoice.h; pin moved asserts with `lane_merge/pin_asserts.py`),
  R-NFB4-2 (a unit lands alone only on a cut closed under one name: every landed caller and every reloc_bindings witness of each address whose
  spelling it changes is in the unit), R-NFB4-3, R-NFB4-4, and the slot-19 item (5).
- **Header set (add-only):** engine/CSalVoice.h, engine/CSalBaseVoice.h, engine/CSalSwBaseVoice.h, engine/CSalSwBuffer.h, the CSalSw2D / 3D /
  CSalOpenAL / CSalOpenALVoice / CSalPlatform headers, and the Coda headers the closure needs. Not yours: stlport/*, libpk/* (request in
  HEADER_REQUESTS.tsv). A rename, a reorder of virtual declarations or a virtual-ness change goes to RULINGS_NEEDED.tsv first, unless it is an
  add-only opt-in whose default leaves every current includer byte-identical (ppid proof).
- **fold_list.tsv** is the coordinator's: propose lines in FOLD_LIST_ADDS.tsv with proof.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witnessed by a row of the run; out-of-run witnesses go in HAND_TABLE_CHANGES.tsv.
  Every T3_PORT_QUEUE line a run resolves goes, exact, in its T3_PULL.tsv.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (stop at a gate that fails and hand back what you have)
1. **R-NFB4-3 (fact, first):** `label_trust.py` on 0x00C59880, its bytes and every retail reference. Fold (fold_list line proposed) or SDK
   self (descriptive line), as the ruling says. Write the answer in NOTES.md.
2. **R-NFB4-1 opt-in:** write `FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER` in engine/CSalVoice.h (under FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS);
   ppid every current includer (0 differ). Probe the full vftables 0x012B5C10 / 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 / 0x012B8AE0 (vtgate2 /
   vtmi; NFB4's vtp.cpp) and write `evidence/VTABLE_<addr>.tsv` (slot, retail target, header spelling, landed self).
3. **Cut search (R-NFB4-2):** from CLOSURE.tsv (both files) plus a reloc_bindings witness pass, list the cuts closed under one name. Write
   `evidence/CUTS.tsv` (cut, addresses, closing proof). Land-ready cuts become runs, smallest first; the first expected candidate is NFB4's
   stage 01_bufdef plus 02 (queue / source definers, no vftable emitter), if the witness pass closes it.
4. **Stage the rest** in NFB2's order (statics + forced flips + ctor, public users, voice rows, H-NFB1-1) on a cumulative overlay under
   `$A/stage/`, keeping `$A/stage/README.md` as the resume point (same table form as nfb4/stage/README.md). R-NFB4-4: probe 0x00C3E4C0 before
   respelling it; stop and hand back if it needs a second name.
5. **If the wave closes:** 0x00C5ACB0 (ScheduleSound / CalcParams: one name, by PDB / SDK evidence) and the 27-row g_OpenAL family
   (H-NFB13-1), then slot 19 (0x00C73340 -> the derived voice's GetBufferID once the class of 0x012B8D48 is proven). Then the read-only
   regrade of B's 0x00C5B7C0 / 0x00C724F0 on the final overlay.

This wave is larger than one context. Hand back each land-ready cut as soon as it passes its gates, and keep the stage resume point current,
so the next agent can continue from it.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, relabel.tsv; rows/, tests/, orig/, head/,
  HEADERS/ (mirroring rebuild/include, with logs/ppid.txt); EXPECTED_MOVES.tsv (each `from` as the tracker reads it at `$W`), T3_PULL.tsv,
  CATALOG_CHANGES.tsv, evidence/ (symeq of every gained deleting destructor), README.md (with the cut's closing proof).
- Root files: NOTES.md (count + landing order); FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
  DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv; runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line). List every
  reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), the stage state, rulings needed.
