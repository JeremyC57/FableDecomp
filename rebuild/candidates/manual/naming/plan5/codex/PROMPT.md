# Paste prompt for Codex (PLAN5 / PLAN6)

Copy everything below the line into Codex.

---

You are the Codex naming lane of FableDecomp (github.com/JeremyC57/FableDecomp), a byte-exact VC7.1 C++ reconstruction of the native PC
Fable.exe. Claude coordinates the work and lands it; you never push.

Your output is **kits that pass the landing gate**. A kit is a folder under
`rebuild/candidates/manual/pending/2026-12-17_codex_plan5/<KIT>/` whose local gate log ends in `KIT_<KIT>_GATES_PASS`.
- Research notes, review archives, timing trials and new planning tools are not output.
- There is no timed "1,000 addresses" goal: the measure is tracker moves landed.

1. `git checkout FullDecomp && git pull --ff-only origin FullDecomp`. Pull again before each kit. Never push to any branch.
2. Open `rebuild/candidates/manual/naming/plan5/codex/START_HERE.md` and follow it.
   - Section 0 is your work order. PLAN6 (`rebuild/candidates/manual/naming/plan6/CODEX.md`, units in `plan6/queue/codex.tsv`)
     supersedes PLAN5's assignment order where they differ.
   - If `plan6/` is not yet on the branch, work your `plan5/assign/codex` units with the `plan5/codex/MAP_LEADS/` lists, in an order
     you choose: highest moves per gate-minute first, and work that unlocks other work early.
3. Follow START_HERE section 3, the loop: pull and read FEEDBACK.tsv -> pick a unit or a module kit -> names in at most 10 minutes
   (MAP_LEADS and vendor signatures first, else a best-guess name with a DESCRIPTIVE line) -> `decisions_check.py --pending --rows`
   -> `apply_tokens.py` and `respell_batch.py prep / build` (the per-row pre-proof) -> run `land_check.sh` yourself -> package.
4. First repair any kit FEEDBACK.tsv marks held (today `CX_D9_GameCODAMath_1`; the fix is in its line).
5. Use the stop rules of START_HERE section 6 instead of holding or asking:
   - a record that will not name or prove in one round goes to LEFT.tsv;
   - a port you cannot do on your own header goes to T3_ADD.tsv;
   - a unit that touches another lane's row or header comes back as `CXD_` decisions;
   - an unlisted row that binds only your addresses is yours to stage.
6. Never resend a rename listed in `plan5/NOT_APPLIED_DISPOSITION.tsv` unchanged. Never touch `assign/a`, `b`, `c` or `parked`.
7. Write no script unless it replaces a step of the loop and you send the kit it produced. Use the repo's tools:
   - `plan5/tools/decisions_check.py` and `plan5/tools/apply_tokens.py`;
   - `lane_tools/naming_batch/respell_batch.py`;
   - `lane_tools/coordinator/kit/land_check.sh`;
   - `lane_tools/pipeline5/` (on the branch; run it with `--lane CODEX`, README first).
8. Return a package (zip + SHA256SUMS) as soon as it holds 3 gated kits, with a 10-line STATUS.md: sent, left (with reasons), next
   unit. Target: 3 kits and 60 moves in the first hour, then 100 or more moves a package. If your setup cannot finish gate step 6b,
   send the kit with the log of steps 0 to 5 and say so. Start now.
