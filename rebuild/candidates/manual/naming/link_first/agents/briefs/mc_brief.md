# Missing-code brief (MC1), 2026-12-18 night

You are a Claude producer for FableDecomp (repo `JeremyC57/FableDecomp`, branch FullDecomp). The coordinator is "main".
Read the repo's CLAUDE.md first; every rule there applies (byte purity, exact PDB names, shared headers, one address = one name).

## Why
The owner wants every piece of missing matched code finished before we rebuild all objects and start the link-breaking naming queue.
"Missing code" here means retail `.text` bytes that no landed row reproduces:
- 7 known functions are not landed (`rebuild/manifest/landed_metrics.json`: known 58,679, landed genuine 58,672). Six of them are the
  hard leftovers in `$S/auth11/REPORT.md` (0x00D0EE70, 0x00CF4EC0 DIFFER; 0x00EE91E0, 0x00CF0D20, 0x00E93EB0, 0x00E20600 held).
- 109 retail addresses that landed code calls or puts in a vftable, but that are not in the function manifest at all
  (`$S/missing109.tsv`: address, caller spelling, reference context; 107 lie between two known starts). Examples: CThing virtuals
  0x004CD1F0..0x004CD290, NUISystem::CComponent virtuals 0x0052F1C0..0x0052F3C0, CHeroBoastsScript::Boast* 0x00CE3D90..0x00CE61B0,
  quest-script Alloc factories, a few CRT / Win32 callbacks. Found by the full-link probe
  (`docs/journal/2026-12/2026-12-18_full_link_probe.md`, section 2, class (b) code).
- Possibly more code nobody references by name: `rebuild/manifest/manifest-gaps.tsv` lists 14,001 gaps between a host's trimmed
  length and the next known start (gap_bytes there is only a prefix). Some gaps are huge (2.95 MB after __aulldvrm 0x00F3FDE6, 1 MB
  after CreateCRC 0x0122C8A8, 35 KB after ~CManager 0x0041E6D3), which may be library code, data in `.text`, or wrong host lengths.

## Phase 1: inventory (read-only, aim for about an hour)
`source $S/p8_mc1.env`. Work in `$MC` (= `$S/missing_code`) and `$FABLE_P5_WORK`. Read retail bytes from `$FABLE_EXE` (never commit
them). For every `.text` range not covered by a landed row's true length (landed rows: `$S/census/out/census/LANDED_STATE.tsv`;
lengths from the census cache / catalog / manifest), classify it: padding (INT3 / NOP), import thunks, jump / switch tables and other
data in `.text`, interior of a landed parent (`rebuild/manifest/interior_rows.tsv`), toolchain / vendor library code (grades
`toolchain_library`, `vendor_*`; `docs/pipeline/LIBRARY_SIGNATURES.md`), or REAL UNCATALOGUED CODE (a function start: referenced by
a relocation, a call, a vftable slot, an RTTI vftable, an exception table, or a clear prologue after padding). For real code give a
start, end (ret + padding), size, the PDB name if one is at that address (`ghidra_out/{egor_pdb_names,fablewin_pdb_names,egod_carved_names}.tsv`,
symbol map `$MAP`), and who references it.
Write `$MC/INVENTORY.tsv` and `$MC/SUMMARY.md` (counts and bytes per kind; the real-code list sorted by size). Then SendMessage main
a short summary (counts, bytes, the biggest items, anything surprising), and go straight on to phase 2 without waiting.

## Phase 2: author the real code, smallest first
- New rows are clean portable C++ that byte-matches retail (RELOCATION_MATCH or MATCH, test PASS), compiled with VC7.1 RTM like every row.
  No `__asm` / `naked` / `_emit`, `volatile` only where retail used it. Names in the exact PDB spelling; a best guess only where no source
  exists, with a `descriptive_names.tsv` line.
- Precedent for a new-row kit: `$S/auth11/` (REPORT.md, mkkit.sh, gate.sh, kits/). A new manifest function goes in the kit's manifest /
  GAPS files the gate expects (see `coordinator/kit/land_check.sh` and earlier kits that added gap-scan or boundary functions,
  `rebuild/manifest/boundary-starts.tsv`). Group functions that share a class or TU into one kit (5 to 20 rows); a vftable's run of tiny
  virtuals (CThing, CComponent) belongs with its class header (`rebuild/include/engine/<Class>.h`).
- The six auth11 leftovers were already worked hard (pass 32, auth11). Leave them for last; take one only with a new idea, and say which.
- Write each address you edit to `$INFLIGHT` before you stage it; clear it when the kit is handed back. Gate with the shared slot
  (`$FABLE_GATE_SLOT`) under `nice -n 10`, one heavy run at a time (another producer, Q2, may still be gating).

## Hand-back and limits
Never commit or push, and never touch `/home/user/FableDecomp`. When a kit passes, SendMessage "main" with
`KIT <NAME> — KIT_<NAME>_GATES_PASS`, the path, the base commit, rows, the new manifest functions, and anything beyond a ruling,
with `logs/` holding the scrubbed gate log (no `/tmp/claude` paths in README or stage). No file over 400 KB in a kit.
Ask main for rulings in one paragraph with options and your recommendation. Loop rule: never repeat a failing call more than twice;
after two failures record the gap and move on. Keep dated notes in `$FABLE_P5_WORK/STATE_MC1.md`.
