# B_DEQUEAUX_2 (replaces B_DEQUEAUX_2, sent back for a descriptive line): deque<CBezierCurve>::_M_push_back_aux_v moves onto stlport/fable_deque.h with its callers' STLport spelling as the pick-any home, and two callers' copies become identical to it

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_DEQUEAUX_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 4d13a915bc. Gated at 4d13a915bc: `KIT_B_DEQUEAUX_2_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x00913D60 modelled the deque locally with one template argument and a public member, so it defined
`?_M_push_back_aux_v@?$deque@VCBezierCurve@@@std@@QAEXABVCBezierCurve@@@Z`, while its four callers spell the STLport member
`?_M_push_back_aux_v@?$deque@VCBezierCurve@@V?$allocator@VCBezierCurve@@@std@@@std@@IAEXABVCBezierCurve@@@Z` and three of them emit it as
pick-any COMDATs of their own; the copies in 0x00912840 and 0x00912BA0 also differed from retail (pk_all NEQ at 0x00913D60) because those
TUs used the plain _Construct.

**Rows (3).**
- 0x00913D60 (self respell; on B_LIST, split_unknown): stlport/fable_deque.h under 0x009130D0's STLport opt-ins with the __fastcall
  _Construct specialisation 0x009130D0 spells; explicit instantiation (template COMDAT, pick-any; no helper). RELOCATION_MATCH, pk_all NEQ 0.
  Callee pair (HAND.tsv, LEAFEQ): deque::_M_reallocate_map 0x00913A80 takes the two-argument protected spelling (table line; 0x00913A80's
  own self is still a public QAE spelling, untouched: its own item).
- 0x00912840 CAIStateGroup_FlyingThingBase::AddRandomBezierCurveToPath and 0x00912BA0 ::CalculatePrettyPath (copy rows; in band, not on
  B_LIST; in no pause file): each gains `#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL` and the same `_Construct<CBezierCurve,CBezierCurve>`
  specialisation as 0x009130D0 (a function specialisation, no class model), with a `// Home copy:` note. The leaf is unchanged (LEAFEQ,
  HAND old = new lines admit the rows), both stay RELOCATION_MATCH, and their pk_all NEQ lines fall from 3 to 1 (the _M_push_back_aux_v
  copy now matches retail; the remaining push_back 0x00913E70 line is HEAD's).
- Pick-any debt (PK_DEBT.tsv, EXTRA_RULES "unreferenced pick-any debt copy"): in both copy rows the unreferenced deque::push_back copy
  (retail 0x00913E70, already NEQ at HEAD) changes with the __fastcall _Construct; the new copy is comdat_cmp IDENTICAL to the landed emitter
  0x009130D0's, nothing but its own debug / associative sections refers to it (pk_all leaf=n reach=n), and each source names it in a
  `// Pick-any:` note. One PK_DEBT line per row (emitter 0x009130D0).
- comdat_cmp: the home's COMDATs against 0x00912840 / 0x00912BA0 / 0x009130D0: 9 / 9 / 9 shared, all IDENTICAL.

**Replaces B_DEQUEAUX_1** (main: a std spelling in no PDB name set takes a descriptive line). Everything else is B_DEQUEAUX_1's.

**Name.** The STLport 4.6 _deque.c member, spelt as all four callers spell it. No PDB name set (egor / fablewin / egod_carved) holds it
(FableWin's deque<CBezierCurve> entries are the public ~deque / push_back / size ones), so its evidence is one source, the callers'
binding: DESCRIPTIVE.tsv line, basis `one-source:caller-binding` (precedent 0x00593235), and the row moves to agree_descriptive.

**Table.** respell_batch's lines: the old one-argument _M_reallocate_map spelling deleted (no binder left), the two-argument protected
one added at 0x00913A80.

**Link items cleared (1 address, group 2 wrong binding).** 0x00913D60.

**Home changes.** 0x00913D60 becomes the pick-any home; the callers' copies stay pick-any and are now comdat_cmp IDENTICAL (two of them
made so by the opt-in). No copy retired.

**Rows touched that are in band, not on B_LIST.** 0x00912840, 0x00912BA0 (copy rows; leaf unchanged).

**Moves.** EXPECTED_MOVES.tsv: 0x00913D60 split_unknown to agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: deque<CBezierCurve>::_M_push_back_aux_v 0x00913D60 moves onto stlport/fable_deque.h with its callers' STLport spelling as their pick-any home, and AddRandomBezierCurveToPath / CalculatePrettyPath take the __fastcall _Construct so their copies are identical, 3 rows, 1 tracker move (B2 kit B_DEQUEAUX_2; replaces B_DEQUEAUX_1)`
- Body: `Link-first group 2 (account B, B2): the row was a one-argument local deque model while its callers spelt the STLport member and resolved to their own copies, two of which differed from retail. The row now instantiates the shared header (RELOCATION_MATCH) and the two callers use 0x009130D0's __fastcall _Construct opt-in, so all three copies are comdat_cmp IDENTICAL to the home (their leaves unchanged, pk_all NEQ 3 -> 1). Built at 4d13a915bc.`
