# Name research, 2026-12-21 (six lists, 807 link-breaking rows with no settled name)
- Each folder has ROWS.tsv (the rows), PROPOSALS.tsv (name, verdict, evidence per row), NAME_FIXES.tsv (landed names shown wrong) and tools/ (reference scripts).
- The files hold the coordinator's rulings, so use them, not the scratch copies. Brief and verdicts: `../prompts/2026-12-21_NR_name_research.md`.
- Rulings:
  - Names known only from the GameCODA or DirectShow SDK are DESCRIPTIVE (basis sdk), also where the bytes are identical.
  - A libpk class name that is already landed on the same table may be used for its other members, as DESCRIPTIVE (owner vendor-code ruling 2026-11-04).
  - 00c3a700, 00c3a720, 00c3a740, 00c3a760, 00c3a780 take ??0CInstance{Final,Format,Frame,Start,Stop}Channel@@QAE@XZ, the classes of the landed destructors 00c39ba0 to 00c39ce0. This replaces NR1's generated names.
  - 004adff0 is ~_Rb_tree and 004ae200 is ~map of the same instance (the lower address of a pair takes the base member).
  - 00c2cfc0 gets a generated name: 00c2d080 holds ??_GCEventContainer with better evidence.
  - NR4: accepted as proposed (82 proven, 20 placed, 12 descriptive). Its NAME_FIXES are leads: eight lines are in words, and the neighbour names rest on object order only.
  - 0098c8a0 and the CShaderStats rows: the class name counts, the `?A0x` hash does not (it differs between builds).
  - NR6: accepted (66 proven, 3 placed, 39 descriptive, 1 generated, 5 open). The seven rows it ties to Q6 (class rename) stay as proposed: only the row's own name changes, with its callers, not a whole class.
    0046aade / 0046abc4 are PLACED, one kit. Names from the DirectShow headers were given from memory: check them before landing.
  - **The PDBs describe libpk's public interface**: Ego_r and FableWin hold type records for the `LHA::` classes (CSystem, CBank, CAtmosSystem, CMusicSystem, CAtmos, CChannel, CET, CEngine, CMixer, CDriver ...) with
    virtual slots and signatures. An interface class name and its method names are PDB evidence; the names of our implementing classes stay descriptive.
  - NR5: accepted as proposed (89 proven, 5 placed, 20 descriptive, 4 generated). `FAMILY_ActiveEntityScript.tsv`: 34 deleting destructors with one rule (slot 4 of the same table is the PDB-named SuspendableProcess).
    0094b330 is PLACED (GEN5 builds it). 004405f0's fix is in words: derive the spelling. Seven `CActiveFile_OnReadFinished` bodies carry a propagated false name (0099ff20 00c0ef40 00c167c0 00c169a0 00c1e600 00c34d00 00c3b650).
