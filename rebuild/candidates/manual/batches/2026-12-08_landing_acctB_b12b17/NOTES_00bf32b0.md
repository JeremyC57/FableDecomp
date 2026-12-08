# 0x00BF32B0 CEngineDynamic3DResourceManager<CEngineDynamic3DResource<CVertexBufferWin32,3>>::ReleaseResources -- B12B run 17

## What made it match (symptom -> source form)
- Shared headers instead of the hand466 local models: engine/CEngineTreeFiler.h (+ new opt-in FABLE_RETAIL_CENGINETREEFILER_KEYWALK)
  and engine/CVertexBufferWin32.h / CVertexBufferBase.h (existing opt-ins FABLE_RETAIL_CVERTEXBUFFERWIN32, _ISBUSY_SIZEOF).
- Two tests per iteration (GetEntry's key test at the loop top AND a NextKey null test after SetEntry) where retail keeps one, plus a
  7-byte loop-top alignment, 211v196 -> NextKey written in FableWin's statement form (key test first, then `for (;;)`,
  `Parent && Parent->NextSibling`, `if (IsLeaf) return`): RELOCATION_MATCH.
- FirstKey expanded but the NextKey inside it called (151v196) -> inline budget: /d2inlS48 is the smallest flag that expands it
  (S40/S45/S46/S47 DIFFER 151v196; S48/S50/S60/S100/S200, T200 RELOCATION_MATCH). FABLE_FORCEINLINE on both inlines also matches;
  not used (flag first, owner 2026-11-08). Line 2 `// Inline-budget:` + `// Flags: /d2inlS48`.

## Lessons applied
- FableWin /Od bodies give the statement order of header inlines too (NextKey 0x02EEFFD0), and that order decides c2's jump threading.
- Measure flags before any FABLE_FORCEINLINE (owner 2026-11-08 order).
- GetGenericObject's null test in the shared header is retail's (retail's loop-top `test ebp,ebp ; je exit` is it, threaded through
  NextKey(0)); the hand466 local model without it could not reach 196.

## Self-check
- vt.py PASS (the test fails when an expected total is changed). vland strict: RELOCATION_MATCH PASS; one WARN RELOC_NAME:
  ?Sizeof@CVertexBufferBase@@QBEKXZ -> 0x00AC20D0 labelled 'CThingFilter_IsValid::func_00ac20d0'. The LANDED binding is the same
  spelling (reloc_bindings: row 0x00BCA950 binds ?Sizeof@CVertexBufferBase@@QBEKXZ at 0x00AC20D0); the label is a propagated stand-in
  for a 5-byte `mov eax,[ecx] ; jmp [eax+10h]` slot-4 thunk. Evidence the spelling is right: Ego_r.pdb (0x00BD6DB0) and FableWin.pdb
  (0x03315000) both name ?Sizeof@CVertexBufferBase@@QBEKXZ; CVertexBufferBase.h documents 0x00AC20D0 as its DoSizeof (slot 4) thunk;
  both callers apply it to pooled CVertexBufferWin32 resources. NAME_FIXES.tsv records the stand-in self symbol.
- Pick-any: pickany_vs_retail.py reports no bound copy. Emitted COMDATs compared by hand (cmpcopy.py, rel32 masked): NextKey 57 EQ
  0x00BF31D0, FirstKey 51 EQ 0x00BF3210, GetGenericObject 15 / SetGenericObject 16 EQ the retail byte patterns at 0x00BC9B10 /
  0x00BC9AF0 (also 0x00BC9DC0 / 0x00BC9DA0); GetEntry / SetEntry of the CListHeader instance are the same bytes. None bound at HEAD,
  none referenced by the leaf.
- Names: leaf, NextKey, FirstKey are FableWin.pdb names (one PDB set: Ego_r inlines them); manager / resource members from Ego_r.pdb.
- Grades this run: 23 (count_grades.py).
