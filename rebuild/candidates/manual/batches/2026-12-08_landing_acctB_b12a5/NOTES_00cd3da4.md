# 0x00CD3DA4 vector<CScriptGameResourceObjectScriptedThingBase>::resize(size_type) -- re-port (B12A run 5, 2026-12-08)

## What made it work (symptom -> source form)
- Symptom: the landed row defined the instance as a STRONG explicit specialisation of a row-local vector model; every includer of the
  shared STLport header that emits the instance (pick-any) gave LNK2005 beside it (GOTCHAS nf135).
- Form: shared headers (engine/CCountedPointer.h, engine/CScriptGameResourceObjectScriptedThingBase.h, stlport/fable_containers.h),
  existing opt-ins only: FABLE_RETAIL_BASE_OBJECT, ..._OUTOFLINE_CTOR / ..._OUTOFLINE_DTOR (the element's COMDATs 0x007E72A0 / 0x007E74D0
  are called), FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY (resize(n, x) 0x00CD3CCB called). The nf86/nf88 anonymous-namespace
  address helper (`Fidelity: scaffolding, not retail`) makes VC7.1 emit the header's inline resize(n) as a SELECT_ANY COMDAT.
  Row pragmas `optimize("y", off)` + `optimize("s", on)` AFTER the includes give the end-of-TU instance the frame-pointer size body
  (NF409: template instances take the optimize mode in effect at the end of the TU). The landed row carried the same two pragmas.
- First variant graded RELOCATION_MATCH (v1); final = v1 + comments, RELOCATION_MATCH. No header changes; no overlay.

## Checks
- objdump: ?resize@...QAEXI@Z is Selection Any (0x2); the helper is ?ReferenceResize@?A0x...@@ (per-TU, NoDuplicates, unreferenced).
- vt.py PASS; mutant (temporary tag 78) FAIL. Strict vland (--recheck-landed dry run, empty overlay): RELOCATION_MATCH PASS, no WARN /
  RELOC_ lines. pickany_vs_retail: no copy at another address.
- Landed rows using vector<STB> (+resize) recompiled through fg (recheck/<addr>/fg.out): 00eb6a00, 00cbfb7d, 00e16e00, 00e17320, 00d347b0,
  00d361f0, 00d3a050 all still RELOCATION_MATCH (no header changed, so this is by construction).
- Their resize(n) copies (copycmp.py, rel32 masked, vs retail 41 bytes): 00cbfb7d EQ, 00e16e00 EQ, 00e17320 EQ (all pick-any);
  00d347b0 and 00d3a050 NEQ 44-byte /O2 no-frame copies (pick-any; HEAD debt, unchanged); 00d361f0 / 00eb6a00 do not define it;
  00d6d080 (new, PASS31 device) NEQ 121-byte copy, not referenced by its leaf (only .debug$F).
- Link tests (lk.py: VC7.1 link.exe, LINK= cleared, /FORCE:UNRESOLVED, /OPT:NOREF, /MAP):
  - BEFORE landed.obj + 00d6d080.obj: LNK2005 + LNK1169. landed.obj + the 7 recheck objects: 5 x LNK2005 on resize(n)
    (00cbfb7d, 00d347b0, 00d3a050, 00e16e00, 00e17320) -- the strong owner already clashed with five landed includers at HEAD.
  - AFTER new 00cd3da4.obj + 00d6d080.obj: exit 0, no duplicates (both orders). New + all 8 objects: exit 0, no duplicates.
  - The map keeps the FIRST object's copy: 00cd3da4 first -> retail body; 00d6d080 first -> its 121-byte copy. In retail address
    order (0x00CBFB7D / 0x00CD3DA4 before 0x00D3A050 / 0x00D6D080) an EQ copy comes first.

## Coordinator
- No header changes (no overlay). copycmp.py / lk.py are lane-only tools (copycmp.py embeds the 41 retail bytes): never copy them to the repo.
- The re-port also removes five LNK2005 duplicates that HEAD already had (landed owner v 00cbfb7d, 00d347b0, 00d3a050, 00e16e00, 00e17320).
- 00d6d080's own resize(n) copy (121 bytes, NEQ, referenced only by .debug$F) is a ruling for the coordinator, not settled debt: under the
  2026-11-20 rule a NEW differing copy is held or made declaration-only; under p25 a copy not leaf-bound whose symbol HEAD already binds is
  debt, queued. Link fact: the linker keeps the first object's copy (00cd3da4 first -> retail body; 00d6d080 first -> the 121-byte body).
- Queue: 00d347b0 / 00d3a050 FireHeart rows emit 44-byte /O2 copies that already differed at HEAD.
- Replace rebuild/src/compiled/00/cd/stdvectorCScriptGameResourceObjectScriptedThingBase_resize_00cd3da4.cpp with 00cd3da4.cpp and the
  test with 00cd3da4_test.cpp (renamed model; same checks plus a second call).
- NEQ copies left (not this row's): 00d347b0 / 00d3a050 (HEAD debt, 44 B /O2 form) and 00d6d080 (new, 121 B, unreferenced by its leaf).
  Under the p25 rule ("not leaf-bound and bound at HEAD: debt, queued") they are debt; with a pick-first linker the image is right only
  if an EQ definer precedes them in link order.
