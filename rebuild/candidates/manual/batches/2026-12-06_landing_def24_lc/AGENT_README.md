# runs/lc (DEF24, BRIEF_DEF24 scope 3): 0x0043F230 `_List_base<CIntelligentPointer<const CThing>>::clear` self + 0x0043FCD0, its made-up binder's row

Worktree HEAD eea6211a71. No header changed (HEADERS/ empty; ppcheck `same`). One unit (UNITS.tsv).

- **0x0043F230** was a row-local `_List_base<CListPolymorphicElement>` (made-up element class) with that self; three spellings bound it
  (self, the right STLport one from 0x00441C20 ~CDrawPerceivers, and 0x0043FCD0's made-up `@CActiveFile_Helper_0043f230@4`). Now
  `template void std::_List_base<CIntelligentPointer<const CThing>, allocator<...> >::clear();` over the shared stlport/fable_containers.h
  body and engine/CIntelligentPointer.h (the element's virtual ~CBaseIntelligentPointer = retail's `push 0 ; call [eax]`), the 0x004855A3
  form. Strict RELOCATION_MATCH PASS, 29 / 29 on the first compile.
- **0x0043FCD0** was `CActiveFile_OnReadFinished` (catalog `_global::StdList_Dtor_0043fcd0`, a made-up struct) calling the made-up helper. Its
  bytes are the STLport `~_List_base` of the same list: `call clear ; if (node) free(node)`. Now the explicit instantiation of the shared
  destructor with clear() declared only (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE, as 0x00441C20), so the call stays out of line and binds
  0x0043F230. Strict RELOCATION_MATCH PASS, 11 / 11.
- Names: STLport instances; no PDB name set holds a retail (STLport) spelling of this list's clear / ~_List_base (the Ego_d hits are
  Dinkumware `list<...>` members), so as runs/er / rt: spelt as the compiler mangles the shared header's instantiation, agree_std, no
  DESCRIPTIVE_NAMES line.
- pk HEAD 0 / new 0 NEQ (the extra deallocate / ~allocator / ~_STLP_alloc_proxy COMDATs are NOADDR); relsym 0 problems; no ??_7.
- TABLE_CHANGES: delete `@CActiveFile_Helper_0043f230@4` -> 0x0043F230 (witness 0x0043FCD0, its only emitter). SELF_SYMBOLS: both respelt.
  relabel.tsv: both catalog names (`std::_List_base<CListPolymorphicElement>::clear`, `_global::StdList_Dtor_0043fcd0`) are stand-ins.
- EXPECTED_MOVES (after p5, pe): 0x0043F230 split_unknown -> agree_std; 0x0043FCD0 standin -> agree_std. No derived line expected (every
  symbol the new objects reference is already bound).
- Tests: new behaviour tests (the shared bodies verbatim over a model element with a virtual destructor) printing the registered
  PassPatterns `0043f230_TEST PASS` and `PASS_0043fcd0`.
- Checks: no other landed source names `CActiveFile_Helper_0043f230` (0x0043FCD0 its only emitter); pk_all lists the extra COMDATs of both
  objects as pickany only (no strong definition, so no LNK2005 pattern). Not done: a post-land sandbox regrade, and a comparison of other
  landed rows' `~_List_base<CIntelligentPointer<const CThing>>` COMDAT copies (if any) against 0x0043FCD0.
- Post-BEH29 check: orig/ equals the main tree; ppcheck rerun: all `same`.
