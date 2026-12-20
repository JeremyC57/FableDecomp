# CX1_CHUNKSAVE_1: CChunkedFileSaver's destructor defines its PDB name instead of the shared ??1T stand-in, and the two derived savers' deleting destructors call it by that name

CX1 link-first hand kit (group 1, collisions (the shared ??1T@@QAE@XZ stand-in); moved out of CX1_PDBSELF_5). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_CHUNKSAVE_1.tsv`, `logs/edits.patch`). Built at 1d17ddcc40. Gated at 1d17ddcc40: `KIT_CX1_CHUNKSAVE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00AA7580 `??1CChunkedFileSaver@@UAE@XZ` (was `??_7T@@6B@`).

**Headers.** One guarded add-only opt-in: engine/CChunkedFile.h FABLE_RETAIL_CCHUNKEDFILESAVER declares CChunkedFileSaver from Ego_r.pdb (12 bytes: vptr +0, SupportedFileType char[5] +4; ??0CChunkedFileSaver@@QAE@PBD@Z, the virtual ??1CChunkedFileSaver@@UAE@XZ, ?SaveChunkedFile@CChunkedFileSaver@@IAEKAAVCChunkedFile@@AAVCDataOutputStream@@@Z). The three rows and two tests include it instead of a row-local model; default layout and every other includer unchanged.

**Binders (2, in the kit).** The derived savers' scalar deleting destructors 0x00A9A2C0 and 0x00A9CE00 call ??1CChunkedFileSaver@@UAE@XZ (was the shared stand-in).
**Vftable store.** HAND line: the destructor's vptr store binds ??_7CChunkedFileSaver@@6B@ (0x0129E46C, already bound by 0x00AA8D30) instead of the stand-in ??_7T@@6B@, so 0x0129E46C keeps one spelling (split_fixable -> agree_pdb). Defining the virtual destructor out of line also emits the class vftable and its deleting destructor as pick-any copies; the deleting destructor inlines the empty body, as retail 0x00AA8D30 does, and grades at that landed row.
**Names.** PDB name (Ego_r.pdb and Ego_d; no descriptive_names line).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00AA7580 (`_global::Dtor_SharedBaseOf2_00aa7580` -> `CChunkedFileSaver::~CChunkedFileSaver`).

**Link items cleared (1).** 0x00AA7580 (was ??1T@@QAE@XZ, a 175-home collision) now defines its PDB spelling and both binders call it; 0x0129E46C loses the ??_7T@@6B@ stand-in.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00aa7580 split_unknown -> agree_pdb; 0129e46c split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CChunkedFileSaver's destructor defines its PDB name instead of the shared ??1T stand-in, and the two derived savers' deleting destructors call it by that name, 3 rows, 2 tracker moves (CX1 kit CX1_CHUNKSAVE_1)`
- Body: `CChunkedFileSaver's destructor (0x00AA7580) now defines its PDB name ??1CChunkedFileSaver@@UAE@XZ instead of the shared ??1T stand-in, its vftable store binds ??_7CChunkedFileSaver@@6B@, and the C3DAnimFileSaver / C3DMeshFileSaver deleting destructors call it by that name. Built at 1d17ddcc40: 2 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
