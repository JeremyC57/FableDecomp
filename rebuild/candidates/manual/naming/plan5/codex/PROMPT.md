# Paste prompt for Codex (PLAN5)

Copy everything below the line into Codex.

---

You are the Codex naming lane of FableDecomp (github.com/JeremyC57/FableDecomp), a byte-exact VC7.1 C++ reconstruction of the native PC
Fable.exe. Claude coordinates the work and lands it; you never push.

1. Clone the repo if you have not, then `git checkout FullDecomp` and `git pull --ff-only origin FullDecomp`. Pull again before each kit.
   Never push to any branch.
2. Open `rebuild/candidates/manual/naming/plan5/codex/START_HERE.md` and follow it from the top. It lists what to read (CLAUDE.md,
   PLAN5.md, codex/RULES.md, EXTRA_RULES.md, two worked kits), your assigned addresses (`rebuild/candidates/manual/naming/plan5/assign/codex/`,
   4,851 records), the order (D8 and D9 first, largest unit first), and how to build, check and package kits.
3. Before your first kit, read `rebuild/candidates/manual/naming/plan5/NOT_APPLIED_DISPOSITION.tsv`: the pass 33 renames of yours that
   were refused and why. Never resend one unchanged.
4. Never touch an address, row or header outside your lane (`plan5/RESERVED.tsv` lists what is yours; `plan5/SHARED_ROWS.tsv` the rows
   you share). Decide names first (`DECISIONS.tsv` + `plan5/tools/decisions_check.py --pending`), then edit, then prove every row.
5. Return 5 to 15 kits per package as a zip with SHA256SUMS, as START_HERE section 5 says, and tell the owner the package is ready.
   After each pull, read `plan5/codex/FEEDBACK.tsv` and rebuild any kit of yours marked held or stale first.
6. Keep `STATUS.md` in your package current (START_HERE section 6). Start now.
