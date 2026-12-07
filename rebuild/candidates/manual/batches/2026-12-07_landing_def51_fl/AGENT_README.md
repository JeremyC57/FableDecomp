# runs/fl (DEF51): 0x0054A480 respelt to ??_GCActionParamFloat@NUISystem@@UAEPAXI@Z, and 0x0054B4B0 ported (Q50-2 precondition, first respell)

Rows: 0x0054A480 0x0054B4B0. One tracker move: 0x0054A480 agree_std -> agree_pdb. No table line. No relabel: the catalog label is already
`NUISystem::CActionParamFloat::`scalar deleting destructor'`.

## What changes
- **0x0054A480.** Self respelt from the unscoped made-up `??_GCActionParam@@UAEPAXI@Z` (the self of 5 other rows) to
  `??_GCActionParamFloat@NUISystem@@UAEPAXI@Z`.
  - Identity: FableWin.pdb (one PDB name set), and RTTI vftable 0x01248CD0 (NUISystem::CActionParamFloat) slot 0 = 0x0054A480.
  - The row now models the class through engine/NUISystem_CActionParamFloat.h, not a local `struct CActionParam`. It keeps the landed
    `MakeOne` emission helper.
  - Retail's body is the /O2 inline form: it stores 0x0122F83C, `add esp,4`. It is the only /O2 body of the family in .text (DEF50
    q3/RETAIL_SCAN.txt).
- **HEADERS/engine/NUISystem_CActionParamFloat.h.** New add-only opt-in `FABLE_RETAIL_CACTIONPARAMFLOAT_INLINE_DTOR`: an inline
  `virtual ~CActionParamFloat() { }`, the same form as `FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27`. Both PDBs list the dtor as a
  `public virtual` LF_ONEMETHOD, user-declared, not compiler-generated (Ego_r / FableWin type dumps in `$S/w23/agentBEH/pdbq/`). The static assert is pinned
  (`FABLE_STATIC_ASSERT_AT(16, ...)`, its old line).
- **0x0054B4B0 (NUISystem::CSlider::GetDataFromDef, /O2).** Defines the opt-in.
  - Its leaf is unchanged, and the only object change is its `??_GCActionParamFloat` COMDAT. That copy was out of line (`call ??1`) and is
    now the inline /O2 body, **EQ at 0x0054A480** (pk_all `--addrs`: HEAD NEQ, new EQ).
  - It is the only landed object that defines that symbol (census below).
  - Without this port the respell would make its copy newly NEQ.

## Gates (evidence/)
- **Grades.** New: 2/2 RELOCATION_MATCH PASS, non-strict and strict headers + strict leaf. HEAD: 0x0054A480 is LEAF_MISMATCH under strict
  leaf (made-up self).
  - New behaviour test for 0x0054A480: builds the object through MakeOne, checks Value, and deletes through the base.
- **relsym:** 0 problems. **ppcheck:** same 3/3.
- **pk_all v HEAD.**
  - 0x0054B4B0: counts unchanged without the simulated binding.
  - 0x0054A480 gains 4 NOADDR pick-any copies from the header model: the CActionParam ctor / dtor / `??_GCActionParam@NUISystem` /O2 body,
    and the CActionParamFloat ctor. These are notes. `??_GCActionParam@NUISystem@@UAEPAXI@Z` is one of the four Q50-2 spellings.
  - This /O2 copy has the same disassembly hash as 0x0054B4B0's category-C copy. pk_all reports both copies as leafref n, reach n: the leaf
    stores ??_7CActionParam but does not relocate to the ??_G.
  - So this run adds one more copy that the Q50-2 binding would read NEQ. Whether amendment condition 1 covers such copies is RULINGS_NEEDED
    Q51-4.
  - The copy is NOADDR until that binding, so the run changes no grade now.
- **vtgate2 / stock vtmi.** 0x0054B4B0's CActionParamFloat slot was BAD at HEAD and is fixed (OK) by the port. The CActionParam / SLONG slot
  BADs (/O2 v retail /Os at 0x0041C88F / 0x0047CEBD) are pre-existing, the Q50-2 family. 0x0054A480's new object shows the same CActionParam
  slot note; HEAD's was BAD too.
- **hdrcheck2:** CHANGED. default=same; FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27=same; only the new macro DIFF.
  - Includer preprocess compare: all 7 includers of the header (textual closure) same.
  - No landed file defines the new macro.
- **R41-1** (R41_UNSCOPED_COPIES.txt).
  - `??_GCActionParamFloat@NUISystem@@UAEPAXI@Z` is defined by 0x0054B4B0 only among the 13 sources that name the class (census2); it is
    EQ there.
  - `??_GCActionParam@@UAEPAXI@Z` is defined by exactly the 6 self rows among the 74 sources with a local CActionParam. In each it is the
    row's own leaf, graded at its own address, so dropping 0x0054A480 from its targets changes no other object.
- **R52-1:** a VC7.1 link of the two new objects with 0x0047CEF3, both orders: 1 LNK2005 on `?MakeOne@@YAPAXXZ`. HEAD's objects give the
  same LNK2005 (the landed helper name the stand-in rows share), so it is not new.
- **Tracker:** exactly the expected move. **Witness:** 2/2 table lines reproduced. 3 derived `??_E` lines are not landed.
- **Stock land_check pre:** screen OK; it stops at the claim line. lcrest PASS.
