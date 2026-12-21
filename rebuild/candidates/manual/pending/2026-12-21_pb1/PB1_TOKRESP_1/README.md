# PB1_TOKRESP_1: Six selves take the spelling their only callers already bind, by a token rename that leaves every object bit-identical (two PDB spellings, four descriptive caller-bound names replacing shared stand-ins)

PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/PB1_TOKRESP_1.tsv`, `logs/edits.patch`). Built at 6a1a67f711. Gated at 6a1a67f711: `KIT_PB1_TOKRESP_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x0044B770 `?clear@CModeList@@QAEXXZ` (was `?Clear@List@@QAEXXZ`), 0x004E78D4 `??0CSkeletalMorphs@@QAE@XZ` (was `??0CNavigationLayer@@QAE@XZ`), 0x004E793C `??0CParticleMorphs@@QAE@XZ` (was `??0CNavigationLayer@@QAE@XZ`), 0x0057F5E1 `?clear_0057f5e1@CThingList@@QAEXXZ` (was `?Clear@List@@QAEXXZ`), 0x00BCDAD0 `??1CTrailArray@@QAE@XZ` (was `??1CRetailVector_SBufferEntry12@@QAE@XZ`), 0x00C1BEB0 `?SetSteeringWorld@@YIXPAX@Z` (was `?SetCurrentThingManager@@YIXPAX@Z`).

**Headers.** none. Rename-only edits of the row text (FZ2 tokresp rule: each self token mapped to the binder's token, word-bounded).

**Recipe (FZ2 tokresp, re-run at HEAD by PB1).** Rows in FZ2's U bucket (every binder only references the spelling, no copy) with one differing binder spelling of the same shape. The self's tokens are renamed to the binder's; the object compiled at HEAD equals the HEAD object byte for byte and relocation for relocation, apart from the self's name. Each row grades MATCH / RELOCATION_MATCH in a HEAD probe.
**Two proven names** (the binder spelling is the tracker's PDB spelling): 0x004E78D4 / 0x004E793C, byte twins, each placed by its own binder (0x004E788A binds ??0CSkeletalMorphs at 0x004E78D4, 0x004E78F2 binds ??0CParticleMorphs at 0x004E793C).
**Four descriptive names** (no PDB, map or header name; owner ruling: the cheaper edit with a created / caller-bound name): 0x0044B770, 0x0057F5E1, 0x00BCDAD0, 0x00C1BEB0. The self's shared stand-in label (?Clear@List, ...) is replaced by the binder's spelling; each gets a descriptive_names line (one-source:caller-binding). This reduces their group-1 collisions.
**Dropped at build (respell_batch header policy: the rename would give a row-local model the name of a class with a shared header):** 0x0044C57D, 0x004D4033, 0x006BFB10, 0x006D5AC0, 0x00708A30, 0x0070D510, 0x008FCF30; 0x0052E1E0 (objeq_rename fail). They need the shared-header port. 0x00C5E130 (gate 3c: 0x00C5ED90 defines ?Close@CSalEvent@@QAEXXZ as a pick-any copy against the strong self).
**Left out of the FZ2 31:** four CMailboxPort rows (0x00C393F0..0x00C39930, HEAD grade DIFFER, EH-framed), seven where the self is the tracker's PDB spelling (propagated label; direction to main), 0x005EEDCF / 0x00C27EF0 (binder spelling defined at another address), 0x00C28290 (vendor, toward a made-up _Methods class), 0x00B93DF0 / 0x00BDC000 (hp_samples/active.txt), 0x0046FECE (split_pdb_multi).

**Link items cleared (6).** each self now defines the spelling its caller binds (wrong binding or alias item cleared); the eight shared stand-ins lose one definer each (group-1 collisions reduced).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 004e78d4 split_fixable -> agree_pdb; 004e793c split_fixable -> agree_pdb; 0044b770 split_unknown -> agree_descriptive; 00c1beb0 split_unknown -> agree_descriptive; 0057f5e1 split_unknown -> standin; 00bcdad0 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Six selves take the spelling their only callers already bind, by a token rename that leaves every object bit-identical (two PDB spellings, four descriptive caller-bound names replacing shared stand-ins), 6 rows, 6 tracker moves (PB1 kit PB1_TOKRESP_1)`
- Body: `Six functions take the spelling their callers already use: the skeletal / particle morph-set constructors (PDB names) and four caller-bound descriptive names in place of shared stand-ins. Built at 6a1a67f711: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
