# Landing def77_tm3 (2026-12-09, account A, agent DEF77): the TransferMap trio and the T3 nf291 port

Three rows, selves unchanged, bytes unchanged (0x00463334, 0x00475026, 0x0047550F; copy-compare: equal bytes, relocations at the same
offsets and types). They are the last binders of stand-in spellings at 0x009E2560, 0x0043151D and 0x004314C8.
- All three: `TransferOutLong_009e2560` -> `CPersistTraitsSLONG::TransferOut` (two PDBs).
- 0x00475026: `TransferMapIn_0043151d` / `TransferMapOut_004314c8` -> the two-PDB `GFSerialiseMapBinaryIn` / `GFSerialiseMapBinaryOut`
  instances the table already binds (witness 0x00431493). This is the port T3 nf291 asked for.
- 0x00475026, 0x0047550F: the untabled made-up `_M_increment` -> `std::_Rb_global<bool>::_M_increment` (0x004292C0) through
  stlport/fable_map.h.
- Table: 3 deletes. Tracker: 004314c8 split_fixable -> agree_pdb; queue line 8148 closes.
- T3 (coordinator, follows RN76-3 (b): the hold was not waived, the run resolves it): the nf291 line for 0x004314C8 is pulled. The nf291
  line for 0x0043151D is rewritten as a self-port line: no stand-in binder is left, but the self row 0x0043151D still defines a row-local
  spelling, so that address stays split. Both edits were made before the landing run so land_check saw the queue as it is committed.
- Debt: the three rows share one stand-in self (`CPersistContext::TransferMap` for three addresses) and keep their local map models.
