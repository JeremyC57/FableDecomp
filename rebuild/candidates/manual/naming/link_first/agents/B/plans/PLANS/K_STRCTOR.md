# K_STRCTOR std::_Construct instances that bind a private name for the CCharString copy constructor: READY, 28 rows; graded and tested 2026-12-23 (SR29)

28 rows `std::_Construct<T, T>(T*, const T&)` (STLport 4.6 _construct.h: null test, then the expanded copy constructor of T). Each had CCharString (or CWideString) in a private namespace or a local struct, so its call to 0099ec30 went to a name nothing defines. Now: shared fable_string.h with FABLE_RETAIL_CCHARSTRING, the shared record of T, stlport/fable_containers.h with FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL, one explicit instantiation. All bind `??0CCharString@@QAE@ABV0@@Z`.

**Why _Construct and not the copy constructor T(const T&):** all 28 are __fastcall with the destination in ecx and the source in edx, test the destination for null and end with `ret`. A copy constructor is thiscall, takes the source on the stack, has no null test and ends with `ret 4`. This is certain for all 28. (Row 29 of the order, 009ee180, is in K_CONSOLELINE, see below.)

**Which T** (retail has no direct call and no data reference to any of them, so the evidence is the place in the binary: in a unit the _Construct instances stand before the __uninitialized_copy / __uninitialized_fill_n instances of their own element types, in the same order):

- Certain, type named by those neighbours and the instance is in FableWin.pdb (Dinkumware spelling <T, const T&>), 16 rows: 0047b590 004b8130 004b8160 00613d20 006e6570 0077e250 009e5f60 00a6ed30 00a6fdc0 00ad15c0 00af2b70 00cb60b0 007696a0 009edfe0 00a31e70 00a49b70
- Certain by the neighbours, instance in no PDB, 7 rows: 0052b4e0 00565780 0088ab90 00a3fb60 00a3fb90 00cd4e30 00786d60
- Very likely: the instance is in FableWin.pdb, the bytes fit its record member by member, and it stands in the unit of its owner, but no __uninitialized_* neighbour: 004b82f0 (CQuestCard) 00566180 (CClanInfo) 009f8780 (CGraphicDataBankInfo, with the list members of that class)
- Likely, by the place only: 006c3170 (node value of map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> >, between that map's iterator and _M_find) and 009eee50 (node value of map<CCharString, CCountedPointer<CConsoleInputBase> >, behind that map's _M_find). Any pair<const CCharString, CCountedPointer<X> > has these bytes.

**Corrected types** (the old text named another class with the same bytes): 00a3fb60 (was CSymbolInfo), 00cd4e30 (was CSymbolInfo), 0088ab90 (was pair<CCharString, C3DHelperPoint>), 006c3170 and 009eee50 (were CMeshDataBankInfo), 00a3fb90 (was pair<CWideString, float>). 00786d60 had a nameless record.

**Copy constructors.** I read the record of every T in Ego_r and FableWin: the copy constructor is flagged compiler-generated in both PDBs for all of them (C3DVector inside a pair has a hand-written one; its shared header has it). No row defines a compiler-generated copy constructor as its own function; it is only expanded, or emitted as an unused pick-any copy.

**Headers** (patch below, opt-ins only; I preprocessed every row and test that can reach them, no text changes): engine/CTCSkeletalMorph.h (FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT: the same hunk as in the header patch of B_STLHOMES_1, p9_b7/kst/headers.patch; whichever kit lands second drops it), engine/CGraphicBankManager.h (FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO), new engine/CDataMarkerOutput.h. fable_string.h and fable_containers.h are not edited.

00af2b70 and 00a49b70 keep a row-local record (NParticleEngine::CRegisteredPSCInfo, CLipSyncPhonemeSample) under the PDB name, as their landed neighbours do; no shared header has them, lmpre.sh accepts them.

**Callers:** none of the 28 has a caller, and no landed row binds one of the old names.

**Copies.** 15 of the new names already stand as pick-any copies in landed rows, together 37 copies in 37 rows (vector and algorithm members of the same element types). I compiled those rows at HEAD: every copy is EQUAL to the retail bytes at the new home. That is further evidence for the types. No used differing copy; no new differing copy (009f8780 needs the landed opt-in FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY for that). Every unused copy the drafts emit is the same as a landed row's copy, or has neither a home nor a landed emitter (list: python3 uc.py K_STRCTOR).

**Class table:** 009edfe0 emits ??_7CGenericVar 0129c3e4; vtpre.sh: VTPRE OK.

**009ee180 is not in this kit.** It is std::_Construct<CConsoleCommandLine>; its true text emits ??_7CConsoleCommandLine, and the table stops because slot 0 (009ee390) has a private name. Naming 009ee390 makes the copies in five constructors and list rows differ. These 7 rows are the plan K_CONSOLELINE.

**Still split after the kit:** 0099ec30 (the 20 rows of C and the 4 rows of K3_SHARED, K3_8, K1_3), 0099b720 (004b8330 00565400 00565440), 005290e0 (009c7060).
Flags stay as landed (/Gr on 007696a0 00786d60 009edfe0 00a31e70 00a49b70).

To claim: the 28 rows if their claim is only the one of B_SELFLINES_1; headers engine/CTCSkeletalMorph.h engine/CGraphicBankManager.h engine/CDataMarkerOutput.h (new).

**descriptive_names.tsv: two lines** (type by position only), basis `style:unit-position`; the other 26 rows need none:
- 006c3170 `??$_Construct@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@0@ABU10@@Z`: STLport _Construct (null test, fastcall, certain); value type by position only: the function stands between the iterator 0x006C3090 and _M_find 0x006C31B0 / _M_insert 0x006C32B0 of map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> >; no caller, no PDB instance; any pair<const CCharString, CCountedPointer<X> > has these bytes.
- 009eee50 `??$_Construct@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@0@ABU10@@Z`: STLport _Construct (null test, fastcall, certain); value type by position only: it stands behind _M_find 0x009EED20 of map<CCharString, CCountedPointer<CConsoleInputBase> > (CConsole::RegisteredConsoleInputs) and the deleting destructor of its value 0x009EEDC0; no caller, no PDB instance; any pair<const CCharString, CCountedPointer<X> > has these bytes.

Rows (28):

- 0047b590 `<plans>/src4/0047b590.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCQuestObjectiveDesc@CHeroLogBook@@V12@@std@@YIXPAVCQuestObjectiveDesc@CHeroLogBook@@ABV12@@Z
- 004b8130 `<plans>/src4/004b8130.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCActivateQuestInfo@CQuestManager@@V12@@std@@YIXPAVCActivateQuestInfo@CQuestManager@@ABV12@@Z
- 004b8160 `<plans>/src4/004b8160.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@ABU10@@Z
- 004b82f0 `<plans>/src4/004b82f0.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCQuestCard@CQuestManager@@V12@@std@@YIXPAVCQuestCard@CQuestManager@@ABV12@@Z
- 0052b4e0 `<plans>/src4/0052b4e0.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V123@@std@@YIXPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@ABV123@@Z
- 00565780 `<plans>/src4/00565780.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCActivity@CTCHeroOnlineScoreboard@@V12@@std@@YIXPAVCActivity@CTCHeroOnlineScoreboard@@ABV12@@Z
- 00566180 `<plans>/src4/00566180.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCClanInfo@CTCHeroOnlineScoreboard@@V12@@std@@YIXPAVCClanInfo@CTCHeroOnlineScoreboard@@ABV12@@Z
- 00613d20 `<plans>/src4/00613d20.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCUIMiniMapMarker@CTCInventoryMap@@V12@@std@@YIXPAVCUIMiniMapMarker@CTCInventoryMap@@ABV12@@Z
- 006c3170 `<plans>/src4/006c3170.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@0@ABU10@@Z
- 006e6570 `<plans>/src4/006e6570.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCConversationLine@CScriptConversation@@V12@@std@@YIXPAVCConversationLine@CScriptConversation@@ABV12@@Z
- 0077e250 `<plans>/src4/0077e250.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@VCCharString@@VC3DVector@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VC3DVector@@@0@ABU10@@Z
- 0088ab90 `<plans>/src4/0088ab90.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VC3DSkeletalBoneMorph@@V1@@std@@YIXPAVC3DSkeletalBoneMorph@@ABV1@@Z
- 009e5f60 `<plans>/src4/009e5f60.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCSymbolInfo@CSymbolMap@@V12@@std@@YIXPAVCSymbolInfo@CSymbolMap@@ABV12@@Z
- 009eee50 `<plans>/src4/009eee50.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@0@ABU10@@Z
- 00a3fb60 `<plans>/src4/00a3fb60.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@U12@@std@@YIXPAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@0@ABU10@@Z
- 00a3fb90 `<plans>/src4/00a3fb90.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@ABU10@@Z
- 00a6ed30 `<plans>/src4/00a6ed30.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@VCCharString@@VC3DHelperPoint@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@ABU10@@Z
- 00a6fdc0 `<plans>/src4/00a6fdc0.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@VCCharString@@VC3DMeshVolume@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VC3DMeshVolume@@@0@ABU10@@Z
- 00ad15c0 `<plans>/src4/00ad15c0.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCOptimisedBone@QuadricOptimiserInternals@@V12@@std@@YIXPAVCOptimisedBone@QuadricOptimiserInternals@@ABV12@@Z
- 00cb60b0 `<plans>/src4/00cb60b0.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@VCCharString@@VCScriptInfo@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VCScriptInfo@@@0@ABU10@@Z
- 007696a0 `<plans>/src4/007696a0.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@UParticleAndEndPoints@@U1@@std@@YIXPAUParticleAndEndPoints@@ABU1@@Z
- 009edfe0 `<plans>/src4/009edfe0.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCGenericVar@@V1@@std@@YIXPAVCGenericVar@@ABV1@@Z
- 00a31e70 `<plans>/src4/00a31e70.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VC3DGeneratorObject@@V1@@std@@YIXPAVC3DGeneratorObject@@ABV1@@Z
- 009f8780 `<plans>/src4/009f8780.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCGraphicDataBankInfo@CGraphicBankManager@@V12@@std@@YIXPAVCGraphicDataBankInfo@CGraphicBankManager@@ABV12@@Z
- 00af2b70 `<plans>/src4/00af2b70.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@U?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@0@ABU10@@Z
- 00cd4e30 `<plans>/src4/00cd4e30.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCElement@CDataMarkerOutput@@V12@@std@@YIXPAVCElement@CDataMarkerOutput@@ABV12@@Z
- 00786d60 `<plans>/src4/00786d60.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCSkeletalMorph@CTCSkeletalMorph@@V12@@std@@YIXPAVCSkeletalMorph@CTCSkeletalMorph@@ABV12@@Z
- 00a49b70 `<plans>/src4/00a49b70.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCLipSyncPhonemeSample@@V1@@std@@YIXPAVCLipSyncPhonemeSample@@ABV1@@Z

Names that become equal to the original (29): 0047b590 004b8130 004b8160 004b82f0 0052b4e0 00565780 00566180 00613d20 006c3170 006e6570 007696a0 0077e250 00786d60 0088ab90 009e5f60 009edfe0 009eee50 009f8780 00a31e70 00a3fb60 00a3fb90 00a49b70 00a6ed30 00a6fdc0 00ad15c0 00af2b70 00cb60b0 00cd4e30 0129c3e4.

Lines table: `<plans>/K_STRCTOR_lines.tsv` (28 self, 28 source, 28 test, 31 call, 29 move, 3 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.

Header patch: `<lane>/K_STRCTOR.diff`

```diff
--- a/rebuild/include/engine/CTCSkeletalMorph.h
+++ b/rebuild/include/engine/CTCSkeletalMorph.h
@@ -4,6 +4,9 @@
 #include "engine/ETCInterfaceType.h"
 #include "engine/CArray.h"
 #include "engine/CCountedPointer.h"
+#ifdef FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
+#include "fable_string.h"
+#endif
 
 class C3DSkeletalMorph;
 
@@ -30,7 +33,20 @@
     void AddSkeletalMorph(long id,const CCharString& name,float strength);
 #endif
 private:
+#ifdef FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
+public:
+    // Opt-in (row 0x00787120 std::_Destroy<CSkeletalMorph*>): the element type, Ego_r.pdb CTCSkeletalMorph::CSkeletalMorph, 12 bytes; public here
+    // because a free template instance names it. Off by default; the class layout does not change.
+    class CSkeletalMorph {
+    public:
+        long        ID;                                     // +0x0
+        CCharString Name;                                   // +0x4
+        float       Strength;                               // +0x8
+    };
+private:
+#else
     class CSkeletalMorph;
+#endif
 #ifdef FABLE_RETAIL_CTCSKELETALMORPH_GETTER_PASS32
     // The const getter at 00786870 clears this flag after recalculating.
     void CalculateSkeletalMorph() const;
--- a/rebuild/include/engine/CGraphicBankManager.h
+++ b/rebuild/include/engine/CGraphicBankManager.h
@@ -6,13 +6,31 @@
 #define FABLE_RETAIL_STLP_LIST
 #endif
 #include "stlport/fable_containers.h"
+#ifdef FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO
+#include "fable_string.h"
+#include "engine/CCountedPointer.h"
+#include "engine/CGraphicDataBankInit.h"
+class CGraphicDataBank;
+#endif
 
 // Retail RTTI at 0x0129C7E4 and the list sentinel initialized by 0x009F8690.
 class CGraphicBankManager : public CBaseClassNonCopyable {
 public:
     void FrameEnd();
+#ifdef FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO
+    // Opt-in (row 0x009F8780 std::_Construct<CGraphicBankManager::CGraphicDataBankInfo>): the nested record of Ego_r.pdb, 0x38 bytes. The PDBs
+    // keep no access for a nested type; public here because the explicit instantiation names it.
+    class CGraphicDataBankInfo {
+    public:
+        CGraphicDataBankInit              Init;              // +0x00
+        CCharString                       BankHandle;        // +0x2C
+        CCountedPointer<CGraphicDataBank> GraphicDataBank;   // +0x30
+    };
+private:
+#else
 private:
     class CGraphicDataBankInfo;
+#endif
     std::list<CGraphicDataBankInfo> GraphicDataBanks;
 };
 FABLE_STATIC_ASSERT_AT(43190,sizeof(CGraphicBankManager)==8);
--- /dev/null
+++ b/rebuild/include/engine/CDataMarkerOutput.h
@@ -0,0 +1,19 @@
+#ifndef FABLE_ENGINE_CDATAMARKEROUTPUT_H
+#define FABLE_ENGINE_CDATAMARKEROUTPUT_H
+// New header (row 0x00CD4E30 std::_Construct<CDataMarkerOutput::CElement>). Ego_r.pdb + FableWin.pdb: public nested class CElement and the
+// public member Elements (vector<CElement>); retail CElement is 12 bytes (__uninitialized_copy 0x00CD4E60, __uninitialized_fill_n 0x00CD4EA0).
+#include "rebuild_abi.h"
+#include "fable_string.h"
+#include "stlport/fable_containers.h"
+class CDataMarkerOutput {
+public:
+    class CElement {
+    public:
+        CCharString   VariableName;                          // +0x00
+        CCharString   DataAsString;                          // +0x04
+        unsigned long DataAsULONG;                           // +0x08
+    };
+    std::vector<CElement> Elements;                          // +0x00
+};
+FABLE_STATIC_ASSERT_AT(18, sizeof(CDataMarkerOutput::CElement) == 0xc);
+#endif
```
