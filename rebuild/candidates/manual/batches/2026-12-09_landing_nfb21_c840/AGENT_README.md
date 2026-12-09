# run c840 (agent NFB21, 2026-12-09): 0x00C3C840 -> ??_GCCodaObjectBase@@UAEPAXI@Z (the SalSw wave's optional respell; NF432 hold_d1 landed)

1 row, ACCEPT. No header change: engine/CCodaObjectBase.h and CodaMemory.h equal main.
- **Non-strict:** RELOCATION_MATCH PASS.
- **Strict:** LEAF_MISMATCH (placeholder leaf) -> RELOCATION_MATCH PASS.
- **After sandbox** (this run's tables applied): PASS both modes. The test PASS prints its catalog PassPattern `00c3c840_TEST PASS`.

This run is independent of ares / sndown / timer (no shared row, header or table line). Built on wt_BEH69 at 5318520e78; orig/ and
head/payload.json equal main (land_check stale OK).

## Source
The port NF432 left ready and held (rebuild/candidates/manual/pending/2026-11-25_nf432_handback/hold_d1/, R-NF432-1 granted). Row and test
copied unchanged.
- **Row:** `#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR` (the NF404 opt-in) + `#include "engine/CCodaObjectBase.h"` + a `MakeOne()` that
  news the class. The construction makes VC7.1 emit ??_7CCodaObjectBase and its compiler-generated ??_G. The latter calls CodaFree 0x00C3C370
  through the header's inline class operator delete. MakeOne is labelled scaffolding in the row, as at HEAD.
- **Test:** links the row object; `delete` through the virtual dtor frees the MakeOne block once (CodaMalloc / CodaFree defined in the test).
- **Name:** basis `one-source:gamecoda-sdk`. GameCODA SDK 2.10 root class, EXTRA_RULES D3, vtable 0x012B5868 = ??_7CCodaObjectBase (already
  bound, witness 0x00C3E2A0). The 31 bytes equal the SDK-emitted ??_GCCodaObjectBase (NFB20 e4c0 SYMEQ, and SYMEQ.txt here).
- **Name gate:** NF432 held this row only on name_gate's PRE-EXISTING split at 0x012B5868 (15 ??_7 spellings over 14 rows). The run does not widen
  it: it emits the already-bound ??_7CCodaObjectBase, and the placeholder line is rewitnessed to 0x00C3F490, which still emits it.

## Cut
- **Retail references** (XREFS.txt): one absolute, the vtable slot 0 at 0x012B5868. No code reference.
- **reloc_bindings witnessed by 00c3c840 at HEAD:**
  - `??_7CVtable_012b5868@@6B@ 012b5868`: HAND rewitness 00c3c840 -> 00c3f490 (the unported libpk row 0x00C3F490's +0xB4 member model still
    emits it).
  - `??3CVtable_012b5868@@SAXPAX@Z 00c3c370`: delete. No other landed object emits it (0x00C3F490's local CVtable_012b5868 has no class
    operator delete). The row's new call is `_CodaFree 00c3c370`, already bound (witness 0x00C3D9A0).
  - No add: both new symbols are bound at their targets (one line per (symbol, target)). Witness derive: 0 missing.
- **T3:** nf404 (the two 0x00C3C840 identity lines) and nf432 (the held row) are named in T3_PULL.tsv. lcrest passes with `REL=nf404`
  (land_check `--release-t3 nf404`). land_check's T3 parser does not attribute the nf432 line to the address; it is pulled for the record.
- **Users with their own placeholder COMDATs:** 0x00C5ECA0 / 0x00C3F490 / 0x00C3E2A0 keep their spellings (outside this cut, unchanged bindings).

## Tables
- **SELF_SYMBOLS:** 1 (update).
- **TABLE_CHANGES:** 1 delete.
- **HAND_TABLE_CHANGES:** 1 rewitness.
- **relabel:** 1 (CCodaObjectBase `scalar deleting destructor'). DESCRIPTIVE_NAMES: 1 (one-source:gamecoda-sdk, ADDED; main has no 00c3c840 line).
- **CATALOG_CHANGES:** none.

## Gates (evidence/)
- **Grades:** GRADE_{head,new,after}_{ns,st}.txt.
- **relsym:** 0 problems.
- **pk** (PK_MAIN_RUN.txt, against main + run): 0 NEQ. The gains are MakeOne's scaffolding COMDATs ??0 / ??2CCodaObjectBase (NOADDR), as NF432
  recorded.
- **symeq:** ??_GCCodaObjectBase v 0x00C3C840 EQ 31/31. The gained ??0CCodaObjectBase equals the uncovered retail gap copy at 0x00C3C890 (9 bytes,
  no xref; F-NFB21-6: a new row, not this run).
- **Witness:** no witness-of-00c3c840 lines remain (table_lines 0); derive 0 missing.
- **Tracker:** 00c3c840 standin -> agree_descriptive (EXPECTED_MOVES.tsv).
- **purity:** genuine / genuine. **passchk:** the new test carries no `// Pass:`; it prints the catalog PassPattern.
- **land_check:** pre stops at the claim stage. lcrest (`REL=nf404`) PASS: holds, results, stale OK.
