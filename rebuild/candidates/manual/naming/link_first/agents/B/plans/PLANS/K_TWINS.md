# K_TWINS four functions without a caller get their PDB names: READY, 4 rows; graded and tested 2026-12-23 (SR29)

Four functions with no caller in retail whose stand-in names were shared; both sides of each pair get their PDB name. One header opt-in. Nothing needed before it.

- **00a0be10** = `CRightHandedSet::Normalise` (FableWin.pdb, Ego_d.pdb), body from engine/CRightHandedSet.h.
- **00a7bf70** = `CSmallVector<const CANavQuadTreeNode*, 8>::~CSmallVector` (FableWin.pdb), body from engine/CSmallVector.h.
- **00a0a550** = `CMeshBankManager::CMeshDataBankInfo::Sizeof() const` and **00a0a610** = `GFSizeof<const CMeshBankManager::CMeshDataBankInfo>` (FableWin.pdb has both; one PDB). The two bodies are byte for byte the same, so the order decides which is which: VC7.1 writes a function before the one that calls it. Two trial units (the container's size before and after a push_back) both give Sizeof first, then GFSizeof, then GFContainerSizeof; retail's lower address is therefore the member.

All four go from strong to pick-any.
Left as they are: 0044c160 0044f6a0 00676ad0 00a7dad0 00a7daf0 share the body and the name of ~CThingComponentSet with 00450ba0 (only that one has callers). They are not in OPEN.tsv; for 00a7dad0 and 00a7daf0 the protected `CSmallVector::Clear` is likely, not proven.

Copies: 00a0be30 00a0c2b0 00a0c570 00a0c6f0 hold Normalise and 00a76a80 holds ~CSmallVector; all five are EQUAL to the homes. No differing copy.
Closes by OPEN.tsv: 00a0a550 00a0a610 00a0be10 00a7bf70.
Claimed by B: all four rows. The header engine/CMeshBankManager.h is claimed too.

Rows (4):

- 00a0be10 `<plans>/src4/K_TWINS/00a0be10.cpp`: RELOCATION_MATCH; test PASS; new self ?Normalise@CRightHandedSet@@QAEXXZ
- 00a0a550 `<plans>/src4/K_TWINS/00a0a550.cpp`: RELOCATION_MATCH; test PASS; new self ?Sizeof@CMeshDataBankInfo@CMeshBankManager@@QBEKXZ
- 00a0a610 `<plans>/src4/K_TWINS/00a0a610.cpp`: RELOCATION_MATCH; test PASS; new self ??$GFSizeof@$$CBVCMeshDataBankInfo@CMeshBankManager@@@@YIKABVCMeshDataBankInfo@CMeshBankManager@@@Z
- 00a7bf70 `<plans>/src4/K_TWINS/00a7bf70.cpp`: RELOCATION_MATCH; test PASS; new self ??1?$CSmallVector@PBVCANavQuadTreeNode@@$07@@QAE@XZ

Names that become equal to the original (4): 00a0a550 00a0a610 00a0be10 00a7bf70.

Lines table: `<plans>/K_TWINS_lines.tsv` (4 self, 4 source, 4 test, 4 move). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.

Header patch: `<lane>/K_TWINS.diff`

```diff
--- a/rebuild/include/engine/CMeshBankManager.h
+++ b/rebuild/include/engine/CMeshBankManager.h
@@ -35,6 +35,12 @@
     public:
         CCharString BankHandle;                                  // +0x00
         CCountedPointer<CMeshDataBank> MeshDataBank;             // +0x04
+#ifdef FABLE_RETAIL_CMESHBANKMANAGER_BANKINFO_SIZEOF
+        // Opt-in (rows 0x00A0A550 / 0x00A0A610): FableWin.pdb ?Sizeof@CMeshDataBankInfo@CMeshBankManager@@QBEKXZ and ??$GFSizeof@$$CBVCMeshDataBankInfo@
+        // CMeshBankManager@@@@YIKABV12@@Z: the handle's size and the counted pointer's (its bank's virtual Sizeof, slot 20, + 8). Needs engine/GFSizeof.h
+        // with FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER. No layout change.
+        unsigned long Sizeof() const { return GFSizeof(BankHandle) + GFPSizeof(MeshDataBank); }
+#endif
     };
     CMeshBankManager();                                          // 0x00A0A110
     virtual ~CMeshBankManager();                                 // 0x00A0A150
```
