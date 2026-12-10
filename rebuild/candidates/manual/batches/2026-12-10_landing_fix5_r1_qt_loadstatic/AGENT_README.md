# r1_qt_loadstatic (agent FIX5)

One row: 0x00BDE390 CLocalDetailCacheMap::CQuadTreeElement::LoadStaticContents (FIX1 DEBT; BRIEF_FIX3 item 5 / BRIEF_FIX4 item 2).
- Leaf: `?LoadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@QAE_NPAVCEngineStaticMapFileBlockManager@@ABVCObjectTypeCollectionPalette@2@@Z`
  (Ego_r 0x00A8FEE0, FableWin 0x02E38B70).
- HEAD leaf: `?LoadStaticContents@CQuadTreeElement@@QAE_NPAVCEngineStaticMapFileBlockManager@@ABUCObjectTypeCollectionPalette@@@Z`
  (global-scope model).

## Grades
- HEAD: RELOCATION_MATCH non-strict, with five SHARED_HEADER_AVAILABLE warnings and RELOC_NAME (RequestFileBlock on AddRequest). Strict: HEADER_POLICY. Test PASS (a self-contained model that did not compile the row).
- New: RELOCATION_MATCH PASS, non-strict and strict, with no warnings. Two q.py grades.
- The test is new and compiles the row itself. It runs 6 scenarios:
  - already loaded;
  - first request;
  - block not loaded;
  - full load (2 groups, children 0 and 3);
  - group allocation failure;
  - child allocation failure;
  - plus a flag read through ReadWithSrcChunkOverflow.
- Purity: genuine, unchanged.

## Source
- The row is nested in CLocalDetailCacheMap on the shared engine/CLocalDetailCacheMap.h, with the SUBOBJECTS opt-in plus the new LOADSTATICCONTENTS opt-in. It uses these shared headers:
  - CMemoryDataInputStream, which provides the inline ReadSLONG;
  - CEngineStaticMapFileBlockManager (ADDREQUEST, RELEASEREQUEST, GETBLOCKDATA_CONST, ISBLOCKLOADED opt-ins);
  - CEngineLandscapeMemoryManager;
  - CEngineLandscapeRenderer (GPLANDSCAPERENDERER).
- The statement order follows FableWin 0x02E38B70, whose calls are listed in OWNERSHIP:
  1. AddRequest(pos, size, false) once;
  2. IsBlockLoaded;
  3. the stream over GetBlockData + OffsetIntoFileBlock;
  4. the group count;
  5. a class `new (this) CObjectCacheGroupCollection(Map, -1)` per group, pushed on the list front;
  6. LoadHeader per group;
  7. four child flags, each set flag doing `new (this) CQuadTreeElement(Map,0,0,0,0)` + LoadHeader;
  8. mark the element loaded;
  9. ClearLoadRequest.
- FableWin calls the class allocators `??2CObjectCacheGroupCollection@CLocalDetailCacheMap@@SIPAXIPAVCMovableResource@@@Z` and `??2CQuadTreeElement@...`, and calls the ctor `??0CObjectCacheGroupCollection@CLocalDetailCacheMap@@QAE@PAV1@J@Z` with -1.
  - Retail expands all three (AllocVirtual(0x38 / 0x4C, this); vtable 0x012A7DDC; CacheGroupIndex 0xFFFF).
  - Retail also expands ClearLoadRequest (Ego_r 0x00A8F180).
- These inline helpers have no retail out-of-line copy:
  - the two operator new / placement delete pairs;
  - the CObjectCacheGroupCollection ctor;
  - ClearLoadRequest.
  
  The header declares them. The row defines them `inline`, as landed class allocators do (0x00BF62E0, 0x00BEA7E0). This keeps the header free of the renderer and memory-manager includes.

## Header (HEADERS/engine/CLocalDetailCacheMap.h)
The opt-in `FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS` is add-only and default off. It is built on the worktree version (main d3a089b370, with FIX1 r4 + r5), and no pending run changes this header. It needs SUBOBJECTS and `#error`s together with CALCBOUNDINGSPHERE.

It adds these declarations to CQuadTreeElement:
- `operator new(unsigned int, CMovableResource*)` (static `__fastcall`);
- `operator delete(void*, CMovableResource*)` and `operator delete(void*)`: the FableWin ??2/??3 spellings;
- `LoadStaticContents`;
- `UnloadStaticContents`;
- `ClearLoadRequest`.

It also adds:
- nested forward declarations of CObjectTypeCollectionPalette and CObjectTypeCollection;
- a full CObjectCacheGroupCollection definition: Ego_r members, retail 0x38 bytes with no SourceObjectCount (AllocVirtual(0x38) at 0x00BDE46C), the PDB ctor, virtual dtor / RelocateData / CanRelocateData, LoadHeader(CMemoryDataInputStream&), and a static assert on the 0x38 size.

ppid: the 17 landed includers preprocess identically with and without the change. The control (this run's row) differs. See evidence/PPID.txt.

## Tables
TABLE_CHANGES has 5 deletes and 2 adds. Every delete is a line witnessed by 0x00BDE390 itself, and every delete line exists in the worktree table.

Deletes:
- the global-scope ctor `??0CQuadTreeElement@@QAE@PAVCLocalDetailCacheMap@@JJJJ@Z`. The PDB spelling is already bound (00bdefc0).
- vtable `??_7CObjectCacheGroupCollection@@6B@`. The nested PDB spelling is already bound (00bdde80).
- `?LoadHeader@CObjectCacheGroupCollection@@...`.
- `?LoadHeader@CQuadTreeElement@@QAEXAAVCMemoryDataInputStream@@@Z`, the wrong 0x00BDE290 spelling the brief asked to delete.
- `?RequestFileBlock@...JJJ@Z`. 0x00BE06B0 is `?AddRequest@CEngineStaticMapFileBlockManager@@QAEXJJ_N@Z` (Ego_r 00a42010; FableWin call), which is already bound.

Adds:
- `?LoadHeader@CObjectCacheGroupCollection@CLocalDetailCacheMap@@QAEXAAVCMemoryDataInputStream@@@Z` -> 00bde190. This is the definer's self symbol.
- `?UnloadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z` -> 00bde020.

Neither added symbol is in reloc_bindings. Grep-checked against the FIX3 r1..r5 / FIX4 r1..r2 TABLE_CHANGES: no overlap.

The grade ran with all 7 changes applied to a table copy. No other landed source models the deleted global symbols. Grep-checked: the global-scope CQuadTreeElement / CObjectCacheGroupCollection models in 0x00BDDC00, 0x00BDE020 and 0x00BDDA30 do not construct or call LoadHeader / RequestFileBlock.

T3_PULL: nf301 0x00BDDF30 (binder 0x00BDE390), resolved.

## Names
NAME_FIXES has 2 lines; these are not done here:
1. Caller 0x00BDEBF0 (Update) still binds the old global LoadStaticContents spelling. Until it is respelled, 0x00BDE390 reads split_fixable.
2. 0x00BDE020's definer and callers use the global / `CQuadTreeElementCalls` UnloadStaticContents spellings.

## Debt
None. The old row included no candidates header.

## Landing order
Independent of the FIX3/FIX4 runs: the header is not touched by them, and the table lines do not overlap.

## Verified vs inferred
- Verified:
  - the grades;
  - the test;
  - ppid;
  - pairs;
  - the FableWin call sequence;
  - the retail 0x38 / 0x4C allocation sizes and vtable.
- Inferred: the naming-tracker moves (nstat.py on the table copy, not the tracker run).
