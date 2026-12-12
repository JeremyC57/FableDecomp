# C32X run s2bi (in place): 0x00C5EFA0 / 0x00C5EFB0 respelt to CImaAdpcmCodec's constructor / destructor (land BEFORE s2b)

The new row s2b 0x00C425E0 (DecodeXboxAdpcm) constructs a stack CImaAdpcmCodec with 0x00C5EFA0 and destroys it with 0x00C5EFB0
(relocation pairs of the graded row, witness 00c425e0). Both addresses are landed as placeholders (`?M@C00c5efa0@@QAEPAU1@XZ`,
catalog CFourierAnalysis::CFourierAnalysis, a byte-pattern guess for `mov eax,ecx; ret`; `?M@C00c5efb0@@QAEXXZ`, catalog
Nop_ret0_00c5efb0). Landing s2b alone would split both (agree_unverified -> split_unknown). This run re-authors both on the shared
engine/CImaAdpcmCodec.h (the Xbox SDK class, which declares both out of line) as the empty SDK constructor and destructor. They sit
just before the 12-TU SDK codec group at 0x00C5F000.

| Row | Old self | New leaf | Bytes | Test |
|---|---|---|---|---|
| 0x00C5EFA0 | `?M@C00c5efa0@@QAEPAU1@XZ` | `??0CImaAdpcmCodec@@QAE@XZ` | SAME (3 B, 0 relocs; work/ccpair) | placement new on a patterned buffer: the constructor changes no byte (links the row) |
| 0x00C5EFB0 | `?M@C00c5efb0@@QAEXXZ` | `??1CImaAdpcmCodec@@QAE@XZ` | SAME (1 B) | explicit destructor call on a patterned buffer: changes no byte (links the row) |

No landed source, header or table line refers to either placeholder (grep of rebuild/src, rebuild/include, reloc_bindings), so
there are no landed callers to recompile and TABLE_CHANGES is empty. In retail (a scan of .text for call / jmp rel32), 0x00C5EFA0 is
called once, at 0x00C42624; 0x00C5EFB0 is called at 0x00C42664 and 0x00C4269D and jumped to from 0x012152D3. Every one of these is
inside 0x00C425E0 or its unwind funclet, on the stack codec. No other landed TU defines the codec constructor or destructor.

## Files
- RESULTS: 2 ACCEPT (plain MATCH PASS, strict MATCH; HEAD strict was LEAF_MISMATCH on 00c5efa0).
- SELF_SYMBOLS: both lines replaced. relabel / CATALOG_CHANGES: CImaAdpcmCodec::CImaAdpcmCodec and CImaAdpcmCodec::~CImaAdpcmCodec.
- DESCRIPTIVE_CHANGES: 2 adds, basis `one-source:xbox-sdk` (the class is in Ego_r's struct layouts; the member names are in no
  PDB name set), like the 13 lines of the codec group.
- The gates' STANDIN_LEAF warning on 00c5efa0 is the old catalog name (CFourierAnalysis); CATALOG_CHANGES clears it.

## Checks
- fx/gained.py: 0 holds (evidence/GAINED.txt). postpk (s2bi landed): OK, both rows (evidence/POSTPK.txt).
- Tracker: s2bi alone moves both to agree_descriptive (evidence/TRACKER_SIM.tsv). With s2b (evidence/TRACKER_SIM_GROUP.tsv):
  3 moves, 0 new splits. EXPECTED_MOVES from work/movesplit.py.
- tabsim (s2bi then s2b): 0 misses.

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
