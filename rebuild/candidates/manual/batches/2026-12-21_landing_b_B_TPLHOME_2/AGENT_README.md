# B_TPLHOME_2: three stand-in rows (an IS_THING_ALIVE instance, a pair operator=, the CBankFileException constructor) move onto shared headers with their PDB spellings as pick-any homes of the copies their callers already emit

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_TPLHOME_2.tsv`, `logs/edits.patch`). Built at 337ed6f33e. Gated at 8426b2db26: `KIT_B_TPLHOME_2_GATES_PASS` (`logs/land_check.log`).

**Problem.** Each row was a row-local stand-in model (a plain function or struct named by address), so it defined a stand-in
spelling, while its callers spell the PDB function and emit it as a pick-any COMDAT of their own: the callers resolved to their own
copies (group 2 wrong binding, W_nonrow_copy_pickany), and the row was dead.

**Rows (3).** All self respells onto shared headers (FableWin.pdb names, proven); no row-local class model is left (forward
declarations of pointee classes only). Every pick-any COMDAT the row emits that a caller also emits was checked comdat_cmp IDENTICAL.
- 0x00919040 `??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThingMarker@@@@@@YI_NABV?$CIntelligentPointer@VCThingMarker@@@@@Z`:
  engine/ThingAlive.h's template kept out of line (FABLE_RETAIL_IS_THING_ALIVE_NOINLINE) over engine/CIntelligentPointer.h /
  engine/CThingMarker.h, explicitly instantiated (a template COMDAT is pick-any; no helper). RELOCATION_MATCH. Caller
  CAIStateGroup_Drunk::Update 0x00922860: 5 shared COMDATs, 5 IDENTICAL.
- 0x00A7FAF0 `??4?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@std@@QAEAAU01@ABU01@@Z`: the implicit operator= of the shared
  stlport std::pair (stlport/fable_containers.h) over engine/CCountedPointer.h. An implicit member cannot be instantiated, so it is
  emitted through an address-of helper (rule-3 home form (b)). RELOCATION_MATCH. Callers std::__adjust_heap 0x00A81170 and
  __linear_insert 0x00A834B0: 4 shared COMDATs each, all IDENTICAL. REVIEW: address-of helper.
- 0x009D1E70 `??0CBankFileException@@QAE@VCCharString@@W4EBankFileExceptionType@0@@Z`: engine/CBankFileException.h's inline
  constructor (the opt-ins its caller uses), emitted by an in-place construction helper under `#pragma inline_depth(0)` (rule-3 home
  form (a)). RELOCATION_MATCH. Caller CBankFile::ReadFileInformation 0x009D0880: 2 shared COMDATs, both IDENTICAL. REVIEW: inline_depth(0)
  placement-new helper.

**Catalog.** ORACLE_EDITS.tsv renames the three rows' oracle catalog names (rebuild/oracles/auto-re-candidates.tsv, gate step 1c) from
their stand-in names (`_global::IsThingAlive_00919040`, `_unattributed::CNamedHandle_009d1e70`, `SCountedRecord_00a7faf0::operator=`) to
the PDB names: without it the tracker reads the agreed rows as catalog_standin (respell_batch's tracker check, run without the oracle
edit, reported exactly that; FINDINGS.tsv is emptied because the gate's step 8 runs with the edit applied).

**Headers.** None changed. **Table.** No line (the old spellings had no binder).

**Link items cleared (3 addresses, group 2 wrong binding).** 0x00919040, 0x00A7FAF0, 0x009D1E70.

**Home changes.** Each row becomes the pick-any home of its function; the callers' copies stay (pick-any, comdat_cmp IDENTICAL). No copy
retired, no caller edited.

**Rows touched that are in band, not on B_LIST / out of band.** None (callers read, not edited).

**Dropped.** 0x009B4A20 (CArray<unsigned short>::push_back): on engine/CArray.h it is MATCH and IDENTICAL to both callers' copies, but the
new object still emits the old spelling (vector<unsigned short>::push_back) as a pick-any COMDAT, so respell_batch has no rename to
prove (X still present). Left for a later kit.

**Moves.** See EXPECTED_MOVES.tsv (3, split_fixable to agree_pdb).

**Left.** 0 lines.

## Landing
- Queue subject: `land: IS_THING_ALIVE<CIntelligentPointer<CThingMarker> >, pair<long, CCountedPointer<CNavConnectorNode> >::operator= and the CBankFileException constructor take their PDB spellings on shared headers as pick-any homes of their callers' copies, 3 rows, 3 tracker moves (B2 kit B_TPLHOME_2)`
- Body: `Link-first group 2 (account B, B2): each row was a row-local stand-in while its callers spelt the PDB function and resolved to their own pick-any copies. The rows now emit the shared-header bodies (engine/ThingAlive.h explicit instantiation; the stlport pair's implicit operator= through an address-of helper; engine/CBankFileException.h's inline constructor through an inline_depth(0) placement-new helper), RELOCATION_MATCH, each COMDAT comdat_cmp IDENTICAL to the callers' copies; ORACLE_EDITS rename the catalog stand-in names. Built at 337ed6f33e.`
