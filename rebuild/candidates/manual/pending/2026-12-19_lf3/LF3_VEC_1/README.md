# LF3_VEC_1: std::vector<CArray<long> >::~vector defines the spelling its landed caller binds instead of the shared CRetailVector_SBufferEntry12 stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_VEC_1.tsv`, `logs/edits.patch`). Built at 49a5515c1c. Gated at 49a5515c1c: `KIT_LF3_VEC_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00AF78D0 `??1?$vector@V?$CArray@J@@V?$allocator@V?$CArray@J@@@std@@@std@@QAE@XZ` (was `??1CRetailVector_SBufferEntry12@@QAE@XZ`).

**Headers.** No header change (explicit instantiation on stlport/fable_containers.h and engine/CArray.h).

**Row.** `template std::vector<CArray<long> >::~vector();` on the shared headers, RELOCATION_MATCH: the element loop frees each CArray<long> block, then the buffer.
**Catalog.** The catalog named the row CRetailVector_SBufferEntry12::~CRetailVector_SBufferEntry12 (the stand-in); MANIFEST_RELABEL.tsv relabels it std::vector<CArray<long>,std::allocator<CArray<long>>>::~vector, the landed list/vector convention (hand line).
**Ownership.** Private hport/reserved copy refuses only Codex and in-flight addresses (link_first ownership, main 2026-12-19).

**Link items cleared (1).** 0x00AF78D0 stops defining the shared stand-in `??1CRetailVector_SBufferEntry12@@QAE@XZ` (10 rows, a strong duplicate, group 1) and defines the vector destructor spelling its landed caller 0x00AF7B60 binds.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00af78d0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: std::vector<CArray<long> >::~vector defines the spelling its landed caller binds instead of the shared CRetailVector_SBufferEntry12 stand-in, 1 rows, 1 tracker moves (LF3 kit LF3_VEC_1)`
- Body: `Link-first group 1: 0x00AF78D0 defined the shared ??1CRetailVector_SBufferEntry12@@QAE@XZ; it now defines std::vector<CArray<long> >::~vector (FableWin.pdb), the spelling its landed caller 0x00AF7B60 binds. Built at 49a5515c1c: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
