# 00d6d080 NScript::CQ_HangingTreeEvilScript::Introduction -- MATCHED (B12A run 4)

## What made it match (symptom -> source form)
- Symptom (1500v1516): retail expands vector<STB>::resize(n) but calls resize(n, x) 0x00CD3CCB and the STB default ctor 0x007E72A0 /
  dtor 0x007E74D0 for its temporary, while the hero handle's ctor/dtor are expanded.
- Form: existing opt-in FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31 (FABLE_FORCEINLINE resize(n), #pragma inline_depth(1) inside): a1
  RELOCATION_MATCH. a2 also replaces the row-local `template <> ... resize(unsigned, const STB&);` declaration with the shared
  FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY: RELOCATION_MATCH (final). Same lever as 00ee8390 OakVale.
- Draft needed today's spellings: overlay Introduction declaration (hdr/README.md) and FABLE_RETAIL_CLEVELSCRIPTBASE (Game).

## Checks
- vt.py 00d6d080_test.cpp (hand831 test, self-contained, can fail): PASS.
- strict vland self-check with the overlay: RELOCATION_MATCH PASS, no WARN / RELOC_ / NOT_GENUINE lines.
- (superseded by the follow-up below) first pick-any: 17 EQ, 11 NEQ. 9 of the NEQ are the shared-header map<CCharString,STB> / pair / less / ReleaseData /
  ~MovieBase copies that the landed cutscene rows share (existing debt, R1/R10; operator[] 0x00CD3D2E and _M_erase 0x00CD344A are
  leaf-referenced, as in 00ee8390). ~vector<STB> 0x00CD319B NEQ not referenced.
- COORDINATOR: the PASS31 device makes VC7.1 emit an out-of-line SELECT_ANY COMDAT of the wrapper itself,
  ?resize@?$vector@VCScriptGameResourceObjectScriptedThingBase@@...@@QAEXI@Z (referenced only from .debug$F, not by the leaf), whose body
  differs from retail 0x00CD3DA4 (retail: 0x29-byte frame-pointer size-mode body). 0x00CD3DA4 is LANDED
  (stdvectorCScriptGameResourceObjectScriptedThingBase_resize_00cd3da4.cpp, a local-model strong definition), so the link may give LNK2005
  (GOTCHAS nf135) or pick the wrong body. 00ee8390 emits the same kind of copy for vector<CScriptThing>::resize(n) (unbound; Ego_r has
  one at 0x00D472C0). The landed 0x00625160 uses the same opt-in, so the landing side may already have a rule for it.

## Pick-any follow-up (same run, after the advisor review)
- Added the existing FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY (map operator[] 0x00CD3D2E called, no copy) and
  FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (NF178b cast-map form; _M_erase 0x00CD344A called, no copy): p1 / p2 RELOCATION_MATCH.
  Final source is now v/p2.cpp (payload.json / oracle.tsv rewritten; strict vland PASS, no WARN / RELOC_ / NOT_GENUINE).
- pick-any now: no leaf-referenced NEQ. Left (all unreferenced, shared-header copies): ~CScriptGameResourceObjectMovieBase 0x006E7B80,
  _Rb_tree::clear 0x00CD3699, CCountedPointer<STB>::ReleaseData 0x007E70E0 (+ 00ee8390: __copy<CScriptThing*> 0x008AC2A0,
  ~CSpawnedFuncBase 0x00CDD4C0; 00d6d080: ~vector<STB> 0x00CD319B and the resize(n) 0x00CD3DA4 copy described above).
- R1 census not proven: no landed cast-map object exists on disk (searched $S/lv* and $S/land without a depth limit).
- Run 5: owner 0x00CD3DA4 re-ported to a pick-any COMDAT on the shared header ($S/w22/b1208/00cd3da4/); this object links beside it with no
  LNK2005 (both orders). This row's own resize(n) copy stays NEQ (121 bytes, unreferenced by the leaf); the linker keeps the first object's copy.
