# B13B run 2 landing, 2026-12-09 (Account B): three rows

Agent B13B wrote these under the brief `pending/2026-12-09_b_authoring/BRIEF.md`, pool B. The owner then stopped the agents for good (no relaunch).
Rows not matched (state in UNMATCHED):
- escalated: 0x00671600, 0x0070E2A0;
- blocked: 0x00698170;
- held for object mode: 0x00507070.

| row | grade | grades | what made it match |
| --- | --- | --- | --- |
| 0x0084BA50 GetAllTCsInRoughArea<CTCPerceiveThing, CFilter_Bind2<IsPerceivingThing, IsNot>, vector<CTCPerceiveThing*> > | RELOCATION_MATCH PASS | 3 | the landed list twin 0x0091BA40's shared-header recipe + explicit vector instantiation + the existing FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE |
| 0x0074A4E0 CTCCreatureGenerator::DoNavCheck | RELOCATION_MATCH PASS | 2 (+7 off-book) | FableWin 0x0251AD60 shape; `long i = 0;` declared before `numPoints` (FableWin.pdb local order) |
| 0x009C8C00 NGameText::CDataBank::NotifyEntryAdded | RELOCATION_MATCH PASS | 9 | ported onto shared headers; new add-only opt-in FABLE_RETAIL_NGAMETEXT_CDATABANK_NOTIFYENTRYADDED; one-argument vector resize; datatype arms as an else-if chain (Inferred) |

## Row notes
Full notes are in NOTES_<addr>.md.

### 0x0084BA50
- Stock flags.
- Ego_r.pdb 0x00526D20 and FableWin.pdb 0x01DE7CC0 name this vector instance.
- Debt: the landed caller 0x0084A720 is still a local model, with its own stand-in body of this template.

### 0x0074A4E0
- The FableWin debug-only `pointsCulled` bookkeeping is left out; retail has no code for it.

### 0x009C8C00
- Catalog name "vfunc_12" → ?NotifyEntryAdded@CDataBank@NGameText@@MAEXKKABV?$CArray@D@@@Z (Ego_r.pdb + FableWin.pdb).
- **Opt-in** (engine/NGameText_CDataBank.h, add-only, details in HEADERS_009c8c00.md):
  - TextEntryBuffer +0x1EC and GroupEntryBuffer +0x1F8 are typed CArray<CDataBankTextEntry> / CArray<CDataBankGroupEntry> (Ego_r.pdb) in place of the 0x18-byte pad;
  - the protected override;
  - FableWin's CDataBankTextEntry(long) constructor.
  - Same offsets; the default branch is unchanged; pin_asserts: 0 to pin.
- **Inferred** (EXTRA_RULES 2026-11-12):
  - The datatype arms are written as an `else if` chain. FableWin's text has separate `if`s, but both give the same machine code except
    for inliner weighting: c2 rates later arms colder, so the group push_back is called, as in retail, not expanded (GOTCHAS wf4/wf9).
  - The source marks this `// Inferred:`.
- **Borrowed gates:** two opt-in names from other rows are defined only for the gate they hold:
  - FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY for CBankFile::IsReadOnly;
  - FABLE_RETAIL_CHUNK_READER_PASS29 for the fastcall __uninitialized_fill_n.
  - A may give them dedicated names at a later naming pass.
- **Pick-any copy forms:**
  - STLP_VECTOR_OVERFLOW_OUTOFLINE;
  - `__destroy_aux` noinline __fastcall;
  - plain inline __fastcall uninitialized copy / fill;
  - CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES deliberately not set, because it makes `__destroy_aux` call Delete twice.

## Names
NAME_FIXES.tsv is queued in NAME_FIXES_QUEUE as `acctB_b13b2`:
- 0x0084B6E0 is landed with the placeholder element `CUnprovenElement_0084b6e0*`; its real name is vector<CTCPerceiveThing*>::_M_insert_overflow;
- 0x009C8C00 NotifyEntryAdded;
- 0x009CA950 vector<CDataBankEntry*>::_M_insert_overflow.

## Checks
- Strict vland at landing (LANDVERIFY_STRICT_HEADERS=1): all three RELOCATION_MATCH PASS, no WARN.
- Tests PASS; each agent mutant FAILs.
- Pick-any from the agents (pk_all/one.py with the catalog row lengths):
  - 0x0084BA50: 5 EQ, including the overflow copy 0x0084B6E0;
  - 0x0074A4E0: 3 EQ;
  - 0x009C8C00: 14 EQ;
  - 0 NEQ in all three.
- Pick-any on the lander's objects after landing (pk_all, catalog lengths):
  - 0x0084BA50: 5 EQ, 52 NOADDR;
  - 0x0074A4E0: 3 EQ, 18 NOADDR;
  - 0x009C8C00: 14 EQ, 68 NOADDR;
  - 0 NEQ, so no debt.
- Includers of engine/NGameText_CDataBank.h, regraded from the catalog after landing: all 143 landed includers were checked, and 142 pass
  (2 MATCH, 140 RELOCATION_MATCH).
  - The one exception is 0x007E2A60 CTCFineDialogue::GlobalUpdate, at DIFFER(707v707) with behaviour PASS.
  - It was already broken before this landing: it broke on 2026-11-13 (GOTCHAS 2026-11-19 / 2026-11-20, assert-typedef pinning) and is queued as
    regrade debt in T3_PORT_QUEUE (`nf388`).
  - It was DIFFER before (nf388) and is DIFFER after. It was not regraded on the before-tree. The new opt-in is add-only, is undefined in that
    row, and pin_asserts found 0 assert names to pin.
