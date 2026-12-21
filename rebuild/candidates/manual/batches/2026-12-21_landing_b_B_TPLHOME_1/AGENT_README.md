# B_TPLHOME_1: four STLport template rows move onto the shared stlport headers with their PDB spellings, so each becomes the pick-any home of the copy its caller already emits

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_TPLHOME_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 7fc40c4d86. Gated at 25f8bf55d2: `KIT_B_TPLHOME_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Each row was a row-local model of an STLport template instance (an unproven element type, or a plain struct function),
so it defined a stand-in spelling, while its only caller spells the PDB instance and emits it as a pick-any COMDAT of its own: the
callers resolved to their own copies (group 2 wrong binding, W_nonrow_copy_pickany), and the row was dead.

**Rows (4).** All self respells onto shared headers; no row-local class model is left (a forward declaration only where noted). Each
row is an explicit instantiation of the header template, so its COMDAT is pick-any (selection 2) like the caller's; every pick-any
COMDAT the row emits that the caller also emits was checked comdat_cmp IDENTICAL (counts below). No home helper is needed.
- 0x00913CC0 `??1?$deque@VCBezierCurve@@V?$allocator@VCBezierCurve@@@std@@@std@@QAE@XZ` (FableWin.pdb), stlport/fable_deque.h with the
  STLport opt-ins of its caller CAIStateGroup_FlyingThingBase::AIAction_RandomFlyToPos 0x009130D0, engine/CBezierCurve.h.
  RELOCATION_MATCH. 21 shared pick-any COMDATs, 21 IDENTICAL. Callee pairs (HAND.tsv, LEAFEQ): __destroy_aux 0x00913930 and
  _Deque_base::_M_destroy_nodes 0x00913690 take the CBezierCurve spellings (0x00913930's self already is that spelling: its
  split_unknown moves to agree_std; 0x00913690's self is still the stand-in ?FreeBufferArray@@YGXPAPAX0@Z, untouched).
- 0x009FFF90 `??$fill@PAVCGraphicInfo@@V1@@std@@YIXPAVCGraphicInfo@@0ABV1@@Z` (Ego_r.pdb, FableWin.pdb), stlport/fable_containers.h
  FABLE_RETAIL_STLP_FILL_NOINLINE (__fastcall out-of-line fill) over engine/CGraphicInfo.h (44-byte Ego_r CGraphicInfo). MATCH.
  1 shared COMDAT (the fill itself), IDENTICAL to caller vector<CGraphicInfo>::_M_fill_insert 0x00A01290's.
- 0x00A32100 `??$fill@PAVC3DGeneratorObject@@V1@@std@@YIXPAVC3DGeneratorObject@@0ABV1@@Z` (FableWin.pdb), the same fill opt-in over
  engine/C3DGeneratorObject.h. RELOCATION_MATCH. 2 shared COMDATs (fill, implicit ??4C3DGeneratorObject), both IDENTICAL to caller
  vector<C3DGeneratorObject>::_M_fill_insert 0x00A33F80's.
- 0x009D2AF0 `??0?$vector@VCBankFileDataTypeCount@@V?$allocator@VCBankFileDataTypeCount@@@std@@@std@@QAE@I@Z` (FableWin.pdb),
  stlport/fable_containers.h over engine/CBankFileDataTypeCount.h (FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26, the opt-in its caller
  uses). RELOCATION_MATCH. 15 shared COMDATs, 15 IDENTICAL to caller CBankFile::ReadEntryList 0x009CFBC0's.

Names: all four are in a PDB name set (proven); no DESCRIPTIVE line.

**Headers.** None changed.

**Table.** respell_batch's lines (TABLE_CHANGES.tsv): the two old CUnprovenElement callee spellings of 0x00913CC0 are deleted (no
binder left) and the CBezierCurve spellings added at 0x00913930 / 0x00913690.

**Link items cleared (4 addresses, group 2 wrong binding).** 0x00913CC0, 0x009FFF90, 0x00A32100, 0x009D2AF0.

**Home changes.** Each row becomes the pick-any home of its instance; the callers' copies stay (pick-any, comdat_cmp IDENTICAL). No copy
retired, no caller edited.

**Rows touched that are in band, not on B_LIST / out of band.** None (callers read, not edited).

**Moves.** See EXPECTED_MOVES.tsv (5: the four selves to agree_pdb; 0x00913930 split_unknown to agree_std).

**Left.** 0 lines.

## Landing
- Queue subject: `land: four STLport template rows (~deque<CBezierCurve>, fill<CGraphicInfo*>, fill<C3DGeneratorObject*>, vector<CBankFileDataTypeCount>(n)) move onto the shared stlport headers with their PDB spellings as pick-any homes of their callers' copies, 4 rows, 5 tracker moves (B2 kit B_TPLHOME_1)`
- Body: `Link-first group 2 (account B, B2): each row was a row-local stand-in model while its only caller spelt the PDB instance and resolved to its own pick-any copy. The rows now explicitly instantiate the header templates (stlport/fable_deque.h, stlport/fable_containers.h) over the shared engine headers, MATCH / RELOCATION_MATCH, each emitted COMDAT comdat_cmp IDENTICAL to the caller's copy. Built at 7fc40c4d86.`
