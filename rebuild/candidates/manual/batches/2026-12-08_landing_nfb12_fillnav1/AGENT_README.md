# fillnav1 (NFB12): four fill chains get their Ego_r vector element types (PRIORITY def61, F60-4)

Out of the 11 landed rows whose self was the made-up `?fill_ENavigatorType@@...`, this run handles the 4 whose element type is proven.
evidence/TRIAGE.tsv covers all 11 and gives the reason for each of the 7 held.

A fill row cannot be renamed by itself: its `_M_fill_insert` caller binds it under the same placeholder type. So each chain moves as three rows together:
- the fill;
- the `_M_fill_insert` that calls it;
- that function's `_M_insert_overflow` callee.

The chains carry no bytes from account B. None of the 12 rows is in UNMATCHED_ROWS, T3_PORT_QUEUE or the claims.
No header changes and no test changes. The HEAD `_test.cpp` files are standalone models and still use the placeholder class names.

## Chains (12 rows)
| fill | _M_fill_insert | _M_insert_overflow | was | element | evidence |
|---|---|---|---|---|---|
| 0x009D1C10 | 0x009D3300 | 0x009D2C10 | CUnprovenElement_009d2c10 | CBankFileEntryUpdateData* | Ego_r vector<CBankFileEntryUpdateData*>, FableWin `??$fill@PAPAVCBankFileEntryUpdateData@@PAV1@@std@@YIX..`, binder 0x009D3DF0 (vector<..>::resize; Ego_r / FableWin resize) |
| 0x00A7D010 | 0x00A81890 | 0x00A80AA0 | CUnprovenElement_00a80aa0 | CANavQuadTreeNode* | Ego_r vector<CANavQuadTreeNode*>, FableWin fill instance, binder 0x00A7AF60 CNavQuadTree::LoadFromFile |
| 0x00B955F0 | 0x00B97250 | 0x00B96C60 | CUnprovenElement_00b96c60 | CEngineSceneGridCell* | Ego_r vector<CEngineSceneGridCell*>, FableWin fill instance, binder 0x00B94540 CEngineSceneMap::ResizeGrid |
| 0x00B283B0 | 0x00B29560 | 0x00B291A0 | CUnprovenElement_00b291a0 | CSurface* | Ego_r vector<CSurface*>, binder 0x00B2AAB0 vector<CSurface*>::resize. No PDB set has the fill instance, so its spelling is the STLport template's, as with landed 0x0050E500. |

How the rows changed:
- **fill rows:** rewritten in the landed 0x0050E500 form: the STLport `fill` template, `__fastcall`, plus one explicit instantiation. The body is unchanged and the row grades MATCH.
- **_M_fill_insert and _M_insert_overflow rows:** the placeholder class becomes the real type, the Identity comment is rewritten, and the Leaf lines now give the full spelling.

Fold proof, both ways:
- Each fill address has exactly two `call` sites (callers.py, evidence in the row comments). Both sit inside their own `_M_fill_insert`.
- Retail keeps every byte-identical copy at a separate address (no ICF). So the instance at each address is the one its caller names.
- No proposed spelling is already the self or a bound name of any other address (collision check against self_symbols and reloc_bindings).

## Tables
- TABLE_CHANGES.tsv:
  - 8 deletes: the placeholder fill and `_M_insert_overflow` lines (witness = the run's `_M_fill_insert` rows).
  - 8 adds: the real spellings, same targets and witnesses. None of these pairs exists in the table yet.
- SELF_SYMBOLS.tsv has 12 lines. The 4 `_M_fill_insert` selves already match the spelling their binders use.
- relabel.tsv relabels the 4 fill rows from `_global::Fill_Elem0x4_*` to `std::fill`.

## Gates (evidence/)
| gate | result |
|---|---|
| non-strict | 4 MATCH (fills), 8 RELOCATION_MATCH; the after sandbox gives the same |
| strict | the same 12 pass. HEAD's strict grades were LEAF_MISMATCH on all 8 vector rows; now they are clean. |
| pk | EQ / NOADDR counts identical to HEAD and no NEQ. The GAINED lines are the same COMDATs under the real element type. |
| relsym | 0 problems |
| vtgate2 / vtmi | OK |
| ppcheck | same x12 |
| purity | genuine x12 |
| witness stage | 0 missing pairs, 0 adds, no slots |
| land_check rest | PASS after the claim check |
| tracker | 11 moves (EXPECTED_MOVES.tsv): the 3 fills with a FableWin name go split_unknown -> agree_pdb; the other 8 go split_unknown -> agree_std |

0x00B97250 does not move: binder 0x00B97A80 still binds it as the stand-in `?InsertN@CRetailVector_00b97a80@@QAEXPAJKABJ@Z`. That is a follow-up port, recorded as DEBT D-NFB12-1.

## Held (TRIAGE.tsv)
- **0x0085D6C0:** vector<NThingMap::CThingMapCell> by value. The rows model a 4-byte enum, so CThingMapCell has to be modelled first.
- **0x0098C120, 0x00A5DB30, 0x00BED0F0, 0x00AE4FC0:** no real binder spelling and no PDB evidence for the element type.
- **0x00C13A80, 0x00C13AA0:** libpk Dinkumware `_Insert_n`; the libpk headers are not mine.
