# OVF_COIN

## Names
- 008f0450 std::vector<Coin>::_M_insert_overflow(..., const __false_type&, ...): right at HEAD, no edit.
- 008efa00 CTCTavernGameCoinBase::AddNewCoin(const C3DVector&). Sources: three landed callers (007cf7e0 007d00f0 007d2ef0) bind this spelling; the PDB name. HEAD's self has C2DVector.
- 008efd50 Coin::~Coin(): right at HEAD (FableWin 0x02AEA390); only its form changes.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 008efa00 (recipe that graded: /opt/fable_lane/p9_b5/handoff_OVF_COIN/src/008efa00.cpp): use the recipe.
- 008efd50 (draft, NOT compiled: /opt/fable_lane/sr/sheets/OVF_COIN/src/008efd50.cpp): replace the row-local classes by engine/Coin.h (no declared destructor) and a harness function that calls coin->Coin::~Coin(). The home becomes the compiler-generated, pick-any destructor. Same form as landed 00458111. [no claim line yet: claim it]

## Headers
- No header edit: every opt-in is landed.

## Settled: do not decide again
- 008efd50 is NOT a rule 3 change. It meets the four conditions of the owner decision of 2026-12-19 (compiler-generated destructors); cite them in the row and README: (1) ~Coin is compiler-generated in Ego_r.pdb and FableWin.pdb, ~Mass is user-declared (read with tpi_flags.py); (2) the 19 retail bytes store only the base vtable 0x01288230, through the inlined ~Mass; (3) match, still to be compiled; (4) the PDB spelling is the row's name already.
- The harness is scaffolding, name it so in the README. ??_GMass and ??_7Mass are newly emitted by 008efd50 and 008efa00 (class tables: compare them with their homes, run vtgate2).

## Read or inferred
- Read: sources, recipe, engine/Coin.h, engine/Mass.h, type records of both PDBs, names in the trial object of 008efa00.
- 008efa00 graded RELOCATION_MATCH. ~Coin in the object of 008efa00 (same header, same opt-ins) has the 19 retail bytes of 008efd50 (read from the object). Inferred: that the harness emits the same. HEAD needs __declspec(novtable) on a declared destructor to avoid the own vtable store; the implicit one has none.

STATUS: READY TO TRY (compile 008efd50 from src/; compare ??1Coin in 008efb00 and 008efa00 with it)
