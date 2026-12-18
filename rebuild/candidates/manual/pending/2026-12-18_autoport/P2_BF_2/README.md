# Kit P2_BF_2: CBankFile::Close takes its PDB spelling on the shared header and ~CBankFile drops its strong local copy, 3 rows, 1 tracker move

Producer P2 (PLAN6, lane C units), queue unit class:CBankFile (symbol-map unit 002, the pair left by P2_BF_1). Built at e93d723b18 with
`respell_batch.py prep` / `build --headers` (3 rows proven, 4 renames, 1 leafeq, 1 self respell, 2 table lines, 0 left).

- **0x009CE360 CBankFile::Close.** Was the free `extern "C" CBankFile_Close` forwarder to `ForwardTarget_009cd850`. The 5 bytes are
  `jmp 0x009CD850` with `this` still in ecx: the virtual Close tail-calls the private CloseEntries. Ego_r.pdb / FableWin.pdb
  `?Close@CBankFile@@UAEXXZ` (virtual; CBankFile's RTTI vftable slot). The row is now defined on engine/CBankFile.h
  (STATICBLOCKS_TEXTURE_HELPERS declares the virtual Close; the new CLOSEENTRIES opt-in declares the private CloseEntries). Object-equal
  under the rename map.
- **0x009CE180 ~CBankFile (strong local copy, EXTRA_RULES 2026-12-18 "strong local copies").** The row defined its own strong
  `?Close@CBankFile@@UAEXXZ` (the retail TU's out-of-line copy is 0x009CE360) and called it from the destructor. It now calls
  `CloseEntries()` directly, which is the expansion retail emits for the devirtualised same-TU Close, and keeps only the declaration.
  The conditions hold: (a) the leaf is byte- and relocation-equal, 473 bytes (LEAFEQ.tsv); (b) gate steps 6b / 7 link it against the
  home without /FORCE; (c) the home 0x009CE360 is the retail address of the copy (`e9 ebf4ffff` = jmp CloseEntries, the body this copy
  had); (d) 0x009CE180 is no Option S parent or emitter booking. respell_batch reverts a definition-only change ("no kit pair is
  respelt": the census sees no wrong spelling in this row). So HAND.tsv carries the identity map line
  `009ce180 ?Close@CBankFile@@UAEXXZ -> ?Close@CBankFile@@UAEXXZ` (target 0x009CE360), which lets the row through to the leaf proof.
  The symbol is unchanged; only the strong definition goes.
- **0x00AF15B0 NParticleEngine::CParticleDataBank::Close** (binder of 0x009CE360): its base call binds `?Close@CBankFile@@UAEXXZ` (was the
  stand-in `?Close_009ce360@CBankFile@@QAEXXZ`); the local CBankFile declares Close virtual, as both PDBs do. The call is qualified,
  so it stays direct. Object-equal.
- **Header `engine/CBankFile.h`.** New add-only, declaration-only opt-in FABLE_RETAIL_CBANKFILE_CLOSEENTRIES (the private CloseEntries).
  No layout change. No other opt-in declares it, and no in-class inline Close or CloseEntries copy exists.

**Left.** 0x009CE360's other binders keep stand-ins and need declaration ports: 0x009C8BF0 (`CTwoStep_Retail::Method_009ce360`),
0x009FEBC0 (`CBankFileNative::Close`), and 0x00A635C0 / 0x00A62110 / 0x00A5F420 (the free `h2(C...DataBank*)` helpers). So 0x009CE360
stays split_fixable.

**Addresses taken.** 009ce360, 009cd850 (lane C / P2).

**Moves (1).** 009cd850 split_fixable -> agree_pdb (its last stand-in binder alias `_ForwardTarget_009cd850` goes).

## Landing
- Queue subject: `land: P2_BF_2, CBankFile::Close takes its PDB spelling on the shared header and ~CBankFile drops its strong local copy of it, 3 rows, 1 tracker move (PLAN6 kit P2_BF_2)`
- Body: `0x009CE360 is the virtual CBankFile::Close, a tail jump to CloseEntries. It is now defined on engine/CBankFile.h through a new declaration-only opt-in. The destructor 0x009CE180 calls CloseEntries directly instead of defining its own strong copy of Close: the leaf is byte-equal at 473 bytes (owner rule on strong local copies). CParticleDataBank::Close binds the PDB spelling. Built at e93d723b18: 1 move to agree_pdb.`
