# PLAN7 producer brief (Q1 / Q2), 2026-12-18 evening

You are one of two Claude producers for the FableDecomp naming lane (repo `JeremyC57/FableDecomp`, branch FullDecomp). The
coordinator is "main". Read the repo's CLAUDE.md first; every rule there applies. The PLAN6 brief at
`/tmp/claude-0/s/998039617953/scratchpad/plan6_producer_brief.md` still holds for the kit format, gate, names, byte purity, hand-back
and limits. Where it conflicts with this brief, this brief wins.

## Read first (in your tools worktree `$T`)
- `rebuild/candidates/manual/naming/plan7/PLAN7.md`: all of it, especially sections 2 (what today measured), 3 (the split) and 4 (the order).
- `rebuild/candidates/manual/naming/plan7/queue/<Q1|Q2>.tsv`: your queue, in order. `plan7/queue/PILOTS.tsv` holds the pilot samples.
- `tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/README.md` (the pipeline) and its `hport/` (the header-port first pass).
- `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`, especially the 2026-12-18 sections: parents-first, header
  ports tool-first, P3 rulings, scoped rename, proven virtuals, MI vftables, header-port lookup and unedited includers.
- Your predecessor's notes, for lessons and scripts: Q1 reads `$S/p5_p3/STATE.md`, Q2 reads `$S/p5_p2/STATE.md`. Append your own dated
  lines to `$FABLE_P5_WORK/STATE_<Q1|Q2>.md` as you go.

## Setup
`source /tmp/claude-0/s/998039617953/scratchpad/p7_<q1|q2>.env` in every shell. It sets FABLE_LANE / FABLE_LANE_ALSO, FABLE_ROOT,
FABLE_P5_WORK, FABLE_KITS_OUT, FABLE_KIT_PREFIX (Q1_ or Q2_), the gate slot, the census cache, MAP (the symbol map refreshed at HEAD,
PDB-derived scratch, never commit it), INFLIGHT (your in-flight file) and FABLE_PAUSE_FILES (the other producer's in-flight file).
The worktrees: `$T` is the tools worktree (never reset by tools); `$FABLE_ROOT` is reset by them. Before each unit fast-forward both to
origin/FullDecomp. Decisions: `python3 -I $P/map_to_decisions.py $MAP <scratch>/map --lane <A|C|B>` from a clean worktree root.

## Ownership (PLAN7 section 3)
- You may stage any row of PLAN5 lanes A, B and C. `reserved.py` allows them through FABLE_LANE_ALSO. CODEX rows, RESERVED lines and
  parked rows stay refused. The exceptions are rows listed explicitly in a plan6 queue file, which is how Q2 gets the PILOT-D6
  records.
- Work only your own queue's units. Before you stage a unit, write every address you will edit (selves and binder rows) to `$INFLIGHT`,
  one per line. Clear it when the kit is handed to main or dropped. The other producer's file is in your FABLE_PAUSE_FILES, so
  `reserved.py` refuses its in-flight rows. If you need one of them, send main a decision instead.
- Q1 = PLAN5 lane A. Q2 = lanes C and B, and also gets 0x0055C4A0, which blocks 0x0055BC30.

## Order and stop rules
Follow your queue top to bottom (PLAN7 section 4): the first dense class unit, your pilot(s), the rest of the dense class units, data
units, sparse batches, best guesses. For every unit:
1. Rerun `naming_status.py --out <scratch>` (8 s) and drop records that are no longer open.
2. Run the hport first pass on the unit's records.
3. Hand-port the rest inside the same class kit.

One header per kit; aim for 5 or more moves. Stop rules are in PLAN7 section 7: three dense kits in a row under 4 moves → skip to data
units; a pilot under its threshold → report and close the family as stated; a sparse batch with fewer than 2 moves from 20 records
surveyed → next batch kind.

Pilots:
- Q1 PILOT-G: the constructor-port route. The constructor row moves onto the shared header with the destructor declared, so the
  compiler emits `??_G`. Use the `??_G` thin-row recipe where a landed emitter compares equal.
- Q2 PILOT-T2: STLport spelling under rulings R7d / R7e. Never guess a template T.
- Q2 PILOT-D6: identify each shared stand-in by its body, callers and vftable slot against the PDBs and the map.

Report each pilot's moves out of 40 to main before going on.

## Machine load
The census may still be compiling when you start. Until `$S/census/final_run4.log` ends with FINAL_OK, read, make decisions and
probe single rows only; no pre-proof sweeps or gates. After that, at most one heavy run of yours at a time, under `nice -n 10`, through
the shared gate slots.

## Hand-back
Never commit or push, and never touch `/home/user/FableDecomp`. When a kit passes, SendMessage "main" with:
`KIT <NAME> — KIT_<NAME>_GATES_PASS`, the path, the base, rows, moves, and anything that went beyond a ruling. Include `logs/` with the
gate log, with scratch paths scrubbed. Then go on to the next unit without waiting. Ask main for rulings in one paragraph with options and
a recommendation, and keep working meanwhile. When your queue is done or blocked, report counts: kits, rows, moves, held or dropped and
why.
