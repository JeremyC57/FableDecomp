# LF3_TREEFILER_1: CEngineTreeFilerBase::CEngineTreeFilerBase defines its PDB name, and its four callers construct it through the shared header

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_TREEFILER_1.tsv`, `logs/edits.patch`). Built at cc7a87b0db. Gated at cc7a87b0db: `KIT_LF3_TREEFILER_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00BF2880 `??0CEngineTreeFilerBase@@QAE@XZ` (was `?Init@T@@QAEPAU1@XZ`).

**Headers.** engine/CEngineTreeFiler.h: existing opt-ins INLINES and PASS31_TREEFILER_CONSTRUCTOR, plus the new guarded opt-in FABLE_RETAIL_CENGINETREEFILER_INITIALISE (?Initialise@CEngineTreeFilerBase@@QAEXJ@Z 0x00BF3180, declaration only).

**Callers.** 0x00BCA0D0, 0x00BCA4D0, 0x00BCA770, 0x00BCC5F0 use engine/CEngineTreeFiler.h instead of local models (all RELOCATION_MATCH). 0x00BCA770 / 0x00BCC5F0 had a local CBase base whose implicit derived ctor emitted a differing pick-any ctor copy; retail calls 0x00BF2880 out of line. The rows share the one header model. RELABEL: 0x00BF2880 (catalog NHeroInformationScreens::CBase). No rule 3 home change (main approved; slot 18 released).
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Link items cleared (1).** 0x00BF2880 (C_strong, W_nonrow_copy_pickany): it stops defining a shared stand-in ctor spelling and the differing pick-any ctor copies in 0x00BCA770 / 0x00BCC5F0 are gone.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CEngineTreeFilerBase::CEngineTreeFilerBase defines its PDB name, and its four callers construct it through the shared header, 1 rows, 0 tracker moves (LF3 kit LF3_TREEFILER_1)`
- Body: `CEngineTreeFilerBase::CEngineTreeFilerBase 0x00BF2880 takes its PDB name and its four callers construct it through engine/CEngineTreeFiler.h. Built at cc7a87b0db: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
