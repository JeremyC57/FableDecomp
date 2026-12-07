# Agent DEF38 (2026-12-07): the def lane after DEF37

You replace agent DEF37 (its ab / ie / tm / hb landed, `batches/2026-12-07_landing_def37_*`; your worktree HEAD is the later landing commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF37.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF38`). Workspace
   `$S/w23/agentDEF38` (write only there); worktree `$S/w23/wt_DEF38` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def37_ab/README.md`** (R37-1 to R37-3, F37-1, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv; the DEF36 record `2026-12-07_landing_def36_vb/README.md`; the BEH45 record
   `2026-12-07_landing_beh45_uLC/README.md` and its HEADER_REQUESTS.tsv (0x008B3350).
3. **`$S/w23/agentDEF37/`** (NOTES.md, gen/ incl. **vtmi.py**, the vtgate2 form for multiple-inheritance vftables), read-only: copy what
   you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF37. Header set: DEF37's plus engine/CTCInventoryAbilities.h, engine/NInventory_CTCInventoryBase.h, engine/CTCInventoryMagic.h,
engine/CTCInventoryExperience.h (add-only opt-ins); stlport/fable_containers.h and stlport/fable_map.h only inside new `#ifdef`s. CWorld.h and
CThingManager.h stay with the BEH lane. Before editing any other header, check it is not in BRIEF_BEH46.md's set and say which in NOTES. A
row that still fails strict headers at HEAD may land as a narrow port only if it fails no new way (R37-2); say so per row. A T3 line your run
retires goes in T3_PULL.tsv with the exact line; never write a landed address in `0x` form in a proposed T3 line. A relabel.tsv has no header
line. Never use pkill. Derived `??_E` slot lines are never applied; nor are slot lines derived from the 0x0072DBE0 object (F37-1). Never leave a
background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits
while `$S/LANDING_IN_PROGRESS` exists. BEH46 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **R37-1's 11 slot owners:** respell the ten stand-in slot selves of CTCInventoryAbilities' table 0x01256AD4 and 0x005FAF10 (`vfunc_0`,
   CTCInventoryMap's secondary table) to the PDB spellings the ports now emit.
2. **F37-1:** the CTCInventoryMagic dtor 0x0072DBE0 (`_PASS22_DTOR`) emits slots 80 / 81 swapped (retail 0x005BF654 is the `CThing&`
   AddItemToInventory, `ret 14h`); fix the header model and its comments.
3. **0x008B3350** `vector<CCombatAction>::_M_insert_overflow`: a fable_containers.h opt-in reproducing retail (BEH45's HEADER_REQUESTS).
4. The rest of 0x0057832D (four map ctors and the list ctor, stand-in selves first); the dtor 0x005F3CFE (three made-up `??1` binders); the
   primary bases of 0x004E7CC3 / 0x00606D20 (T3 nf308); campaign run 4 (0x0047E07F) and run 5 (0x0056BE00 / 0x00625ED0).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
