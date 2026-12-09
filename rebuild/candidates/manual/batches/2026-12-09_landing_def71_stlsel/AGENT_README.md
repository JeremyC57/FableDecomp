# run stlsel (agent DEF71, 2026-12-09): the two placeholder-element `vector::_M_insert_overflow` selves 0x0084B6E0 / 0x009CA950 (queue lines acctB_b13b2)

HAND_TABLE_CHANGES and TABLE_CHANGES are empty (each new self is the spelling the table already binds at its address: witnesses 0084ba50 (B's row) and 009caa30).
No header, relabel, catalog, test or descriptive change (descriptive_names.tsv has no line for either). SELF_SYMBOLS: 2 lines (none at HEAD). Base e7eb469b38.
Rows (rowchk: UNMATCHED 0, acctB rows.txt 0, no T3 line, no open claim; the B pool hit is B's caller notes naming the callee): 0084b6e0 009ca950. Both are A rows.

| row | self old -> new |
|---|---|
| 0x0084B6E0 | `?_M_insert_overflow@?$vector@PAVCUnprovenElement_0084b6e0@@V?$allocator@PAVCUnprovenElement_0084b6e0@@@std@@@std@@IAEXPAPAVCUnprovenElement_0084b6e0@@ABQAV3@ABU__true_type@2@I_N@Z` -> `?_M_insert_overflow@?$vector@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@IAEXPAPAVCTCPerceiveThing@@ABQAV3@ABU__true_type@2@I_N@Z` |
| 0x009CA950 | `...CUnprovenElement_009ca950...` -> `?_M_insert_overflow@?$vector@PAVCDataBankEntry@NGameText@@V?$allocator@PAVCDataBankEntry@NGameText@@@std@@@std@@IAEXPAPAVCDataBankEntry@NGameText@@ABQAV34@ABU__true_type@2@I_N@Z` |

Both rows drop their row-local namespace std model for the explicit instantiation of stlport/fable_containers.h (form of the landed 0x00433530). Bytes unchanged.
The `old` column is the full symbol the HEAD object defines (the HEAD Leaf line was truncated at `IAEX`).

## Evidence / inference
- 0x0084B6E0: Ego_r.pdb 0x00526D20 + FableWin.pdb 0x01DE7CC0 name the caller 0x0084BA50 `GetAllTCsInRoughArea<..., std::vector<CTCPerceiveThing*> >` (B's evidence, queue line); the
  growth path at 0x0084BC48 calls this address.
- 0x009CA950: the element type is **inferred** from the caller (0x009C8C69, CDataBank::Entries.push_back; Ego_r.pdb member type CArray<NGameText::CDataBankEntry*>); no PDB names this instance.
  All 40 bodies of the family are byte-identical, so the bytes cannot tell element types apart: the name rests on the caller alone (STLport instance spelling; tracker agree_std).

## Gates (evidence/)
- Non-strict 2 x RELOCATION_MATCH PASS at head, new, after. Strict: LEAF_MISMATCH at head -> RELOCATION_MATCH PASS.
- relsym 0 problems; pk 12 NOADDR each, 0 NEQ; postsim 0 holds; purity genuine x2; passchk 0 bad; ppcheck 2 same; vtgate2 OK; witness 0 missing pairs; land_check pre PASS, rest PASS.
- Tracker (main, fresh before): both split_unknown -> agree_std. Tests unchanged.
