# runs/eb (DEF52): 0x0047CEF3 respelt to ??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z, and its 5 definers ported (Q51-3)

Rows: 0x0047CEF3 0x004804DE 0x004830A1 0x0058AF10 0x005C47D5 0x005C3E91. One tracker move: 0x0047CEF3 agree_std -> agree_pdb. No table line, no
relabel (catalog label already NUISystem::CActionParamEBOOL::`scalar deleting destructor'), no T3 line, no descriptive name. DEF51's held/eb,
unchanged except the test's header comment (it named 0x0054A480); regraded at wt_DEF52 (after fl / q1).

## What changes
- **0x0047CEF3.** Self respelt from the unscoped made-up ??_GCActionParam@@UAEPAXI@Z (self of 3 other rows) to FableWin.pdb's
  ??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z (one PDB name set); RTTI ??_7CActionParamEBOOL@NUISystem@@6B@ 0x012366FC slot 0 = 0x0047CEF3. The row
  models the class through engine/NUISystem_CActionParamEBOOL.h (was a local struct). /Os (`pop ecx`), the row's pragma.
- **HEADERS/engine/NUISystem_CActionParamEBOOL.h.** Add-only opt-in FABLE_RETAIL_CACTIONPARAMEBOOL_INLINE_DTOR (inline `virtual ~CActionParamEBOOL() { }`;
  both PDBs: user-declared public virtual). Static assert pinned (FABLE_STATIC_ASSERT_AT(20, ...)).
- **0x004804DE / 0x004830A1 / 0x0058AF10 / 0x005C47D5 / 0x005C3E91.** Each defines the opt-in; leaf unchanged; their EBOOL ??_G copy (out of line at HEAD)
  becomes the /Os inline body, EQ at 0x0047CEF3. They are the only landed definers (evidence/CENSUS_EBOOL.txt).

## Q51-3 / R57-3 parity
0x004804DE / 0x004830A1 keep HEAD's row-local `CTCFishing`. Strict headers: HEAD and new both read `WARN SHARED_HEADER_AVAILABLE CTCFishing` +
HEADER_POLICY (evidence/GRADE_*_st.txt); non-strict both RELOCATION_MATCH PASS. The run adds no policy failure. Porting them onto
engine/CTCFishing.h stays a queue line.

## Gates (evidence/)
- Grades: new 6/6 RELOCATION_MATCH PASS non-strict; strict 4/6 RELOCATION_MATCH PASS + the 2 HEADER_POLICY rows as HEAD. HEAD 0x0047CEF3 is
  LEAF_MISMATCH under strict leaf (made-up self); new passes. Only warning diff: HEAD's "leaf 'ScalarDeletingDestructor' matches no symbol" is gone.
- relsym 0 problems. ppcheck 7/7 same. hdrcheck2: CHANGED, default=same, FABLE_RETAIL_CACTIONPARAMEBOOL=same, only the new macro DIFF.
  Includer preprocess compare (full include-tree copy, Q51-1): 7/7 same (INCLUDERS_PP.txt).
- pk_all v HEAD: counts unchanged for the five ports; 0x0047CEF3 gains 4 NOADDR (CActionParam ctor/dtor, base ??_G, EBOOL ctor). With the binding
  simulated (--addrs ??_GCActionParamEBOOL -> 0x0047CEF3): the five copies NEQ -> EQ, every other symbol identical.
- vtgate2 / stock vtmi: the EBOOL slot BAD at HEAD is OK in all six; 0x0047CEF3 / 0x005C47D5 / 0x005C3E91 GATE2 OK; the rest keep the pre-existing
  SLONG / ULONG / State slot BADs (the Q50-2 family).
- R52-1: the six new objects link in both orders with 0 LNK2005 (HEAD's: 0).
- Tracker: exactly the expected move. Witness: 21/21 table lines reproduced; 5 derived ??_E slot lines (DERIVED_skipped.tsv) not landed.
- Stock land_check pre: screen OK, stops at the claim line; lcrest PASS (holds, results, stale incl. HEAD grade + pk_head).
