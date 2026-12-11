# C32X run v1: in-place re-author of 0x009C6CC0 onto the shared STLport list clear (std::_List_base<CCountedPointer<const CFileInstaller::CFileInfo> >::clear)

One landed row, re-authored in place (`rows/009c6cc0.cpp` replaces `00/9c/CRetailListCountedPointer_clear_009c6cc0.cpp`; path unchanged).

| | leaf |
|---|---|
| was | `?clear@CRetailList_CountedPointer@@QAEXXZ` (invented class over local CCountedPointer / SCountBlock models) |
| now | `?clear@?$_List_base@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@V?$allocator@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@@std@@@std@@QAEXXZ` |

## Why
- **Codex:** pass 32's 0x009C5170 CFileInstaller::~CFileInstaller calls this clear twice (0x009C52AF / 0x009C52C8) under the std spelling. On HEAD that would split 0x009C6CC0 (UNITS: FAIL:009c6cc0:agree_unverified>split_unknown).
- **Identity:** the clear of CFileInstaller::FilesToCopy / FilesToFinish (PDB type list<CCountedPointer<const CFileInfo> >).
- **The change:** the row now has the form of the landed 0x00A80A20 (NF189): `#include "engine/CFileInstaller.h"` and `stlport/fable_containers.h`, then an explicit instantiation of the shared in-class `_List_base::clear` body for this element type. The shared engine/CCountedPointer.h destructor replaces the local model. No local class models remain.

## Gates
| | plain (head / new) | strict (head / new) | test |
|---|---|---|---|
| 0x009C6CC0 | RELOCATION_MATCH / RELOCATION_MATCH | HEADER_POLICY / RELOCATION_MATCH | PASS |

- The landed test is an unchanged standalone model. It passes against the new object.
- **pk:** 3 NOADDR, no NEQ. Purity genuine. No banned text. No table line has 0x009C6CC0 as witness, at HEAD or after.
- **objcheck9 on the new object** (evidence/OBJCHECK9_new.txt): only the `leaf:` finding (a std leaf is in no PDB set); every external is bound, so no table line is needed.
- **Verifier warning STANDIN_LEAF:** it comes from the catalog label `CRetailList_CountedPointer::clear`. With the CATALOG_CHANGES name, `standin_leaf.standin()` returns no warning for the new leaf (checked).

## Landing files
- **TABLE_CHANGES.tsv:** none (header only).
- **SELF_SYMBOLS.tsv / relabel.tsv:** the new leaf and template name.
- **CATALOG_CHANGES.tsv:** auto_re_name `std::_List_base<CCountedPointer<const CFileInstaller::CFileInfo>,std::allocator<...> >::clear`, in the style of 0x00A80A20.
- **DESCRIPTIVE_CHANGES / DEBT:** none (header only).

## Tracker
evidence/TRACKER_SIM.tsv: 0x009C6CC0 agree_unverified -> agree_std. Baseline: trk/rec.json at a851b52337. Independent of t1 / u1.

## Base / T3
- orig/ matches a851b52337.
- T3_PORT_QUEUE: no line for 0x009C6CC0 or 0x009C5170.

## Landing order
v1, then v1n (0x009C5170).
