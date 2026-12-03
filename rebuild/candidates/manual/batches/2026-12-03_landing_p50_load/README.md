# park50 continuation landing (2026-12-03): 0x00C27C10 CPKVoiceParams::Load onto LHA::CEventPlayOptions

Hand-back: `pending/2026-12-03_park50_continuation/load/` (porter P50STREAM, unit `UNITS/load`). Lands after `pooled` and before the new
row 0x00C12E50, which binds this spelling.

- The row drops its row-local packed `Input` / `CPKVoiceParams` models for libpk/CPKVoiceParams.h (new add-only opt-in
  `FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50`; 40 includer rows OBJ EQUAL) and engine/LHA_CEventPlayOptions.h, the PDB record whose offsets
  the old model read. Self respelled `?Load@CPKVoiceParams@@QAEXABVCEventPlayOptions@LHA@@@Z` (descriptive, basis style; libpk vendor rule).
- Leaf 296/296 raw EQUAL with the same 12 relocation symbols. The address stays split_unknown with 3 spellings (binders 0x00C12D50 /
  0x00C13310 keep row-local stand-ins; follow-up F-P50STREAM-3). The nine `_<addr>` setter spellings it binds are unchanged HEAD debt
  (follow-up F-P50STREAM-2).
- Coordinator confirms RT-2 (STREAM/RULINGS_TAKEN.md): bytes and callee spellings unchanged, three name_gate FAILs removed, none added.

Gates: lander 1 landed, 0 held; tracker 0 moves (exactly as expected); pk 0 NEQ; witness 1 of 1, control 10 of 10. The hand-back's
`head/oracle.tsv` was removed from the landing copy (screen), the payload kept.
