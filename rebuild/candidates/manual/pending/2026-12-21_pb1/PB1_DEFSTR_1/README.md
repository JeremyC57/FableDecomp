# PB1_DEFSTR_1: CDefString's default constructor gets its home, and 32 units that emitted a different copy of it now emit retail's

PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/PB1_DEFSTR_1.tsv`, `logs/edits.patch`). Built at 9fa29a0f61. Pre-check at 3a35be96cd: `KIT_PB1_DEFSTR_1_PRECHECK_PASS` (`logs/precheck.log`); the full gate runs once, at landing.

**Rows (33).** 0x0042D9D0 `??0CDefString@@QAE@XZ` (was `?SetToMinusOne@C@@QAEPAU1@XZ`).

**Headers.** none (engine/CDefString.h is not edited).

**The home (rule 3, inline + scaffolding helper form; copies retired: none).** 0x0042D9D0 takes its PDB spelling ??0CDefString@@QAE@XZ and emits the header-inline constructor of engine/CDefString.h as a pick-any COMDAT.
**32 owner rows, no rename (identity HAND lines).** 31 landed units compiled under `#pragma optimize("s", on)` emitted a 6-byte size-form copy of the constructor (`mov eax,ecx; or [eax],-1; ret`) where retail's is 9 bytes (`mov eax,ecx; mov [eax],-1; ret`); one of them (0x00457776) calls its copy. VC7.1 compiles an inline function's out-of-line COMDAT under the optimize setting in force where the function is DEFINED and its inline expansion under the caller's (shown by compiles on 0x00457776: declaration-only breaks its function, no size pragma breaks it, the reordering keeps it). So in each unit only the definition of CDefString moves above the size pragma: 25 units move their row-local class; 0x0045725B and 0x00458017 move the size pragma below their #include block; 0x004E5A76, 0x0047042A and 0x004EC66C include engine/CDefString.h (with their own opt-ins) above the pragma; 0x00465852 brackets its class (`#pragma optimize("", on)` before, the size pragmas again after) because the class needs types declared later. 0x009ACCC0 had a wrong local model (an empty constructor, a 3-byte copy): it is ported onto engine/CDefString.h and returns a copy of the entry's CDefString; it emits no constructor copy any more.
**Proof per owner row.** Every function COMDAT of the HEAD object was compared with the new object's (masked bytes and relocation names): in all 32 the row's own function is unchanged and the only COMDAT that changes is ??0CDefString@@QAE@XZ (gone in 0x009ACCC0), which is now byte-identical to the home's copy. No debt line is booked.
**Three more units, in NE3's kit, which lands BEFORE this one.** 0x0046B03A, 0x0046B422 and 0x0046B4AB emit the same size-form copy at HEAD; NE3's kit gives them retail's copy (the same reordering). Until it has landed, a new-self definer scan of this kit shows exactly these three as differing, and nothing else.
**Row-local models.** The 25 units keep the row-local CDefString model they had at HEAD (one long and the constructor); this kit only reorders it.
**Kit tables corrected by hand after the build.** The 32 owner rows entered the build through identity HAND lines on their own self (old = new), which respell_batch booked as self respells: it wrote identity lines into RENAMED.tsv, SELF_SYMBOLS.tsv and RENAME.tsv and six `add` lines for an owner's own self into TABLE_CHANGES.tsv. No owner is renamed, so those lines were removed (the build's files are kept in the lane's work folder); RENAMED / SELF_SYMBOLS / RENAME hold the home's line only, LEAFEQ.tsv and OWNERS.tsv keep all 33 rows.

**Link items cleared (1).** the callers of ??0CDefString@@QAE@XZ bound a non-row pick-any copy; 0x0042D9D0 now defines it, and after NE3's three units no landed unit defines it with different code.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0042d9d0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CDefString's default constructor gets its home, and 32 units that emitted a different copy of it now emit retail's, 33 rows, 1 tracker moves (PB1 kit PB1_DEFSTR_1)`
- Body: `The default constructor of CDefString gets its own row under its PDB name, and 32 units that used to emit a differing copy of it now emit the same nine bytes as retail. Built at 9fa29a0f61: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
