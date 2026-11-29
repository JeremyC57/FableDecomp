# NF508 item 2: P3-shape datums (F506-4), smallest first

Remaining F506-4 datums by binder count: 0x013CAA28 CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass (2 stand-in binders:
0x00406E30, 0x009A60D0), 0x013CAA68 CTBaseSingleton<CCodeSectionManager>::PClass (3: 0x00414CE0, 0x004B3A20, 0x00CB5B90), 0x013B8790
(CPlayerGui, 19 binders: header lane, brief). 0x013CAA28 first.

## P4: 0x00406E30 CreateSaveGame (binder 1 of 0x013CAA28), ACCEPT (batches/P4)
- Shape S1 / S3 (P3's): a free function reading the datum through a stand-in global `CDriveManagerPointer g_pDriveManager` with an
  inline `operator->`. Edit (hand, recorded in the row): the stand-in struct and extern go; `#include "engine/CTBaseSingletonNoDefaultAlloc.h"`
  and `CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get().CreateDirectoryW(local)` (the header's public inline `Get` is `return *PClass;`,
  no allocate step). The row's local `class CDriveManager` (its CreateDirectoryW returns `long`: T3 nf297, untouched) and self stay.
- Gates: vland HEAD = new RELOCATION_MATCH; leaf RAW_EQUAL under the rename `?g_pDriveManager@@3UCDriveManagerPointer@@A ->
  ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@0V?$CCountedPointer@VCDriveManager@@@@A` (leafraw508: the partial Leaf
  `CreateSaveGame` completed from the rec dump, R507-4); strict HEADER_POLICY both sides (debt by class); name_gate NO_WORSE (11 -> 1);
  pk_all (`# leaf ?CreateSaveGame@@YIJABVCCharString@@ABVCWideString@@JJPAGJ@Z`) 0 NEQ: the two added pick-any copies
  `?Get@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@SIAAVCDriveManager@@XZ` and `??D?$CCountedPointer@VCDriveManager@@@@QBEAAVCDriveManager@@XZ`
  are NOADDR (retail has no out-of-line copy) and not leaf-referenced; both are FableWin names; the dropped stand-in COMDAT
  `??CCDriveManagerPointer@@QBEPAVCDriveManager@@XZ` was not a PDB name. objgate NOT_EQ only by that drop and the two adds (the RHP1-3 /
  RHP3-4 / RHP7-3 form, as P3). Callee differential + absolute PASS, definers PASS, control flags (rgate504).
- Definer link: the unit plus the compiled rows naming the singleton / CCountedPointer<CDriveManager> (0x00407040, 0x0049E740,
  0x004A21F0, 0x004A2D70, 0x004A34F0, 0x004A5A40, 0x009A60D0, 0x009A6610, 0x009A6C20, 0x009A73D0, 0x01224160, 0x01224190, 0x0122A830:
  12 objects: 0x0122A830 is a thin row of 0x01224160 and links as its owner, the rest one TU each), watch `CTBaseSingletonNoDefaultAlloc@VCDriveManager|CCountedPointer@VCDriveManager@@`: 0 -> 0 duplicates;
  planted copy +1 as stated (`?CreateSaveGame@@YIJABVCCharString@@ABVCWideString@@JJPAGJ@Z`).
- Table: the stand-in spelling `?g_pDriveManager@@3UCDriveManagerPointer@@A` has other binders (old-spelling census: text grep plus
  the compiled objects): 0x00407040 and 0x004A2D70 (UND in their compiled objects) and 0x004A05C0 (text `extern CDriveManagerPointer
  g_pDriveManager`). So its one table line (witness 0x00406E30) is a `rewitness` to 0x00407040, not a delete. It sits in
  HAND_TABLE_CHANGES.tsv: land_scripted applies TABLE_CHANGES only for a witness in the run (lint499 FAILs an outside witness), so the
  coordinator applies the hand line (GOTCHA hp3 / nf438). The row's datum binding is one DATUM_WITNESSES line (raw sha1 of the new
  row text, fd7a35df...; the row had none). Those three binders are the next P3-shape rows of this datum (F508-9).
- The row's partial `// Leaf: CreateSaveGame` was completed to `?CreateSaveGame@@YIJABVCCharString@@ABVCWideString@@JJPAGJ@Z` (the rec
  dump self, agree_descriptive; comment only, vland rerun RELOCATION_MATCH both sides, leaf RAW_EQUAL rerun) so lint499 can match the
  Leaf to RESULTS.
- T3: nf297 (address 0x009E4DA0) names 0x00406E30 in its unit column: pulled for the run and restored unchanged (T3_PULL.tsv).
- Tracker (same tree, rerun with the rewitness): see tracker/compare/trkcmp_P4.txt; expected 0 status moves and 0 new splits,
  0x013CAA28 still split_fixable on three spellings (the stand-in now witnessed by 0x00407040, and 0x009A60D0's g_DriveManager).
  0x00406E30 stays agree_descriptive (self unchanged). The row moves its own binding only; the datum closes with F508-5 / F508-9.

## 0x009A60D0 CSystemManager::Uninitialise (binder 2 of 0x013CAA28): new sub-shape S4, STOP (stop rule)
- Not a P3 sub-shape: a member of ANOTHER class that RELEASES the datum (`g_DriveManager.Release()`), and the TU models
  `template <class T> class CCountedPointer` locally (Data / Info, an inline Release = the header's ReleaseData), used for every counted
  pointer in the row (PInputManager, PFontManager, the registered-entry table). Two blockers; the gate failure is on record
  (evidence/S4_SYNTAX.txt: a scratch copy with the header include and `Set(0)` fails clang -fsyntax-only with `redefinition of
  'CCountedPointer'` at engine/CCountedPointer.h:98 and `no member named 'Reset'`):
  (a) including engine/CTBaseSingletonNoDefaultAlloc.h pulls engine/CCountedPointer.h, which redefines the row's local template: the
  row's whole counted-pointer model must be ported onto the header first (an R481-1 class port of CCountedPointer, its own unit);
  (b) PClass is private and the header's only writer is `Set(T*)` = `PClass.Reset(item)`, with Reset declaration-only in the default
  CCountedPointer branch, so `Set(0)` would compile to an out-of-line Reset call where retail inlines the release. FableWin names
  `?Set@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@SIXPAVCDriveManager@@@Z`, so retail very likely wrote
  `CTBaseSingletonNoDefaultAlloc<CDriveManager>::Set(NULL)` with an inline Reset body.
- Route: header lane: an inline `CCountedPointer::Reset` body opt-in (FableWin's body, RHP9-4: PDB-named), then the row's counted-pointer
  port onto engine/CCountedPointer.h, then `Set(0)` under FABLE_RETAIL_SINGLETON_SET with leaf raw-equal deciding (F508-5).
- Per the stop rule, the 0x013CAA68 binders were not started.
