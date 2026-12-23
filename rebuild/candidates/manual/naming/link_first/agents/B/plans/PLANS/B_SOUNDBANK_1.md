# B_SOUNDBANK_1 CSoundBankLH and CASoundBank take the names of the class record: READY, 25 rows; graded and tested 2026-12-23 (SR29)

The CSoundBankLH unit (0x00A0B630..0x00A0BDE0) takes the method names of its base class. Slots 1..10 of CASoundBank have their names, order and prototypes in the class record (LF_FIELDLIST) of Ego_r, FableWin and Ego_d; I read all three records: same list in each, and it agrees with table 0129c9ac (slots 1..8 pure, 9 and 10 with a body). CSoundBankLH itself is in no PDB (only RTTI): its overrides carry the names of the base slots; slot 11, the constructor's argument type and the members are descriptive.

**14 rows of the unit** (own text on the shared header, FABLE_RETAIL_CSOUNDBANKLH_CLASS): 00a0b630 00a0b6c0 00a0b6e0 00a0ba20 00a0b8d0 00a0b900 00a0b980 00a0b990 00a0ba40 00a0bde0 00a0b8e0 00a0bac0 (CSoundBankLH), 00a0bd20 00a0bd30 (CASoundBank).

**11 users of an old name:** 00a0b9a0 00a3e430 0042e17c 00991c10 00991750 00417a58 0066b080 0066a920 0066b120 0066b280 0066ace0. The self names of these rows stay, except 00a3e430 (return type CASoundBank*, as slot 1 of the CASoundManager record has it).

The old names LoadCompiledBank, UnloadCompiledBank, SetSourceLugPath, vfunc_5, vfunc_7, GetSampleLength, SetAtmos, IsSoundEventValid, IsAtmos and UnprovenSlot04_00a0ba20 leave the headers. No landed row outside the kit binds a retired name.

**Headers** (patch below): engine/CASoundBank.h, engine/CSoundBankLH.h, engine/LHA_CSystem.h, engine/CSoundManagerLH.h, new engine/LHA_CEventTriggers.h. The macros FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32 and FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES have no effect any more. The slots of CASoundBank.h are now unconditional, so every includer sees them.

**Rows outside the kit that include these headers:** I preprocessed all row and test sources that can reach one of the headers, with HEAD's headers and with the new ones. 62 rows get another text; I compiled all 62 both ways: every section has the same bytes and the same relocation names (only the numbers of local $L labels move). List: <lane>/sb_two.l; compare: `python3 cmp2.py ADDR..`.

**Tests of outside rows:** 0064a9c8 009919c0 009bd910 00aac5e0 PASS unchanged. **006e5a00 needs a new test text** (its SampleBank derives from CASoundBank and overrode the old names): `<plans>/src4t/006e5a00_test.cpp`, PASS; the row source stays. The kit must carry this test file, or the test of 006e5a00 does not compile after landing.

**Class tables:** `bash <lane>/vtp.sh B_SOUNDBANK_1` = "VTPRE OK 2 rows with a class table" (??_7CSoundBankLH in 00a0bac0 and 00a0b9a0). No VT_GONE line needed.

**Used differing copies** (0042e17c: CCountedPointer<CASoundBank>::ReleaseData and Reset; 00417a58: GetDef<CSoundDef>): byte for byte as at HEAD; their homes are not in the kit.

**descriptive_names.tsv.** Out: 00a0b630 00a0b900 00a0ba40 00a3e430 00a0bd20 00a0bd30 00a0bde0 (old spellings). In, with these bases:
- 00a0bd20 `?IsCriteriaRegistered@CASoundBank@@UBE_NABVCCharString@@@Z`, 00a0bd30 `?IsAtmosBank@CASoundBank@@UBE_NXZ`: names, slots 9 and 10 and prototypes from the class records in three PDBs; no PDB lists a symbol line for them. If the tool takes a class record as proof, no line is needed.
- 00a0b630 00a0b6c0 00a0b6e0 00a0ba20 00a0b8d0 00a0b900 00a0b980 00a0b990 00a0ba40 00a0bde0: override of the CASoundBank slot named in three PDBs, in table 0129c9dc of RTTI class CSoundBankLH.
- 00a0b8e0 `?GetAudioDriverCount@CSoundBankLH@@UBEIXZ`: style; slot 11, in no base record; returns LHA::CBank::GetAudioDriverCount of the open bank.
- 00a0bac0 `??0CSoundBankLH@@QAE@PAVCSoundManagerLH@@@Z`: the constructor storing table 0129c9dc; its only caller 00a3e430 passes its own this (CSoundManagerLH).
- 00a3e430 `?CreateSoundBank@CSoundManagerLH@@UAEPAVCASoundBank@@ABVCWideString@@@Z`: override of slot 1 of the CASoundManager record.
The lines 329 330 332 334 335 (00a0b790 00a0b850 00a0b9a0 00a0bd00 00a0bd40) stay.

Still split after the kit: 0099a2f0 (binders 005177e0 006b4900 009d58d0 009e2e30, plan K1_A) and 0099af10 (00a3e4b0 00a3e800).
Not in the kit: 00a0bd00 (account C, C_CTABLES) and 00a0b710, landed as CShaderRenderManager::UpdateLightGlobals; it is unreferenced and stands between the CSoundBankLH members, so its class name is doubtful (looks like a non-virtual load member of the bank). No proof, not touched.
C_FOR_B: C's note on 00a0bac0 (spelling with PAU, caller 00a3e430; 0042e17c) is covered: both callers bind the new name.
Grading note: the constant 0129aaf4 in 00a0ba40 is CCharString::NullChar; HEAD's row had it unnamed.

**engine/CSoundManagerLH.h:** C holds it for C_CTABLES and lets B land its line first, so all 25 rows go. Only if that changes: only 00a3e430 needs our line there (the declaration of CreateSoundBank in the FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM block; without it the row does not compile). The other 13 rows that include the header (the 12 CSoundBankLH rows and 0042e17c) compile and match with HEAD's CSoundManagerLH.h; the remaining 11 rows do not include it. So the kit can go with 24 rows and 4 headers: leave out 00a3e430, its descriptive line and the CSoundManagerLH.h part of the patch. Then 00a0bac0 stays split, because 00a3e430 goes on binding `??0CSoundBankLH@@QAE@PAUCSoundManagerLH@@@Z`; nothing else changes. 00a3e430 follows alone when C has landed; if C's version of the header declares the slot already, drop our line.

Rows (25):

- 00a0b630 `<plans>/src4/00a0b630.cpp`: RELOCATION_MATCH; test PASS; new self ?Open@CSoundBankLH@@UAEXABVCWideString@@@Z
- 00a0b6c0 `<plans>/src4/00a0b6c0.cpp`: MATCH; test PASS (new text src4t/); new self ?Close@CSoundBankLH@@UAEXXZ
- 00a0b6e0 `<plans>/src4/00a0b6e0.cpp`: RELOCATION_MATCH; test PASS; new self ?SetBinaryLocation@CSoundBankLH@@UAEXABVCWideString@@@Z
- 00a0ba20 `<plans>/src4/00a0ba20.cpp`: MATCH; test PASS; new self ?GetSoundData@CSoundBankLH@@UBE?AV?$CCountedPointer@$$CBVCASoundBankSoundData@@@@J_N@Z
- 00a0b8d0 `<plans>/src4/00a0b8d0.cpp`: MATCH; test PASS; new self ?IsSoundDataLoaded@CSoundBankLH@@UBE_NJ_N@Z
- 00a0b900 `<plans>/src4/00a0b900.cpp`: RELOCATION_MATCH; test PASS; new self ?GetSoundDuration@CSoundBankLH@@UBEMJ@Z
- 00a0b980 `<plans>/src4/00a0b980.cpp`: MATCH; test PASS; new self ?SetAtmosVolume@CSoundBankLH@@UAEXM@Z
- 00a0b990 `<plans>/src4/00a0b990.cpp`: MATCH; test PASS; new self ?SetAsAtmosBank@CSoundBankLH@@UAEXXZ
- 00a0ba40 `<plans>/src4/00a0ba40.cpp`: RELOCATION_MATCH; test PASS; new self ?IsCriteriaRegistered@CSoundBankLH@@UBE_NABVCCharString@@@Z
- 00a0bde0 `<plans>/src4/00a0bde0.cpp`: MATCH; test PASS; new self ?IsAtmosBank@CSoundBankLH@@UBE_NXZ
- 00a0b8e0 `<plans>/src4/00a0b8e0.cpp`: MATCH; test PASS; new self ?GetAudioDriverCount@CSoundBankLH@@UBEIXZ
- 00a0bd20 `<plans>/src4/00a0bd20.cpp`: MATCH; test PASS; new self ?IsCriteriaRegistered@CASoundBank@@UBE_NABVCCharString@@@Z
- 00a0bd30 `<plans>/src4/00a0bd30.cpp`: MATCH; test PASS; new self ?IsAtmosBank@CASoundBank@@UBE_NXZ
- 00a0bac0 `<plans>/src4/00a0bac0.cpp`: RELOCATION_MATCH; test PASS; new self ??0CSoundBankLH@@QAE@PAVCSoundManagerLH@@@Z
- 00a0b9a0 `<plans>/src4/00a0b9a0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00a3e430 `<plans>/src4/00a3e430.cpp`: RELOCATION_MATCH; test PASS; new self ?CreateSoundBank@CSoundManagerLH@@UAEPAVCASoundBank@@ABVCWideString@@@Z
- 0042e17c `<plans>/src4/0042e17c.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00991c10 `<plans>/src4/00991c10.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00991750 `<plans>/src4/00991750.cpp`: MATCH; test PASS; self stays
- 00417a58 `<plans>/src4/00417a58.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0066b080 `<plans>/src4/0066b080.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0066a920 `<plans>/src4/0066a920.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0066b120 `<plans>/src4/0066b120.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0066b280 `<plans>/src4/0066b280.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0066ace0 `<plans>/src4/0066ace0.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (19): 0066ace0 009922f0 00992510 00993310 009939b0 00a0b6c0 00a0b6e0 00a0b8d0 00a0b8e0 00a0b980 00a0b990 00a0ba20 00a0bac0 00a0bd20 00a0bd30 00a0bde0 00c08720 00c08750 00c08780.

Lines table: `<plans>/B_SOUNDBANK_1_lines.tsv` (25 self, 25 source, 25 test, 11 call, 15 descriptive, 19 move, 2 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.

Header patch: `<lane>/B_SOUNDBANK_1.diff`

```diff
--- a/rebuild/include/engine/CASoundBank.h
+++ b/rebuild/include/engine/CASoundBank.h
@@ -2,45 +2,47 @@
 #define FABLE_ENGINE_CASOUNDBANK_H
 #include "engine/CBaseClassNonCopyable.h"
 class CWideString;
-#if defined(FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX) || defined(FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES)
 class CCharString;
+class CCRCSymbolMap;
+class CASoundBankSoundData;
+template <class T> class CCountedPointer;
+#ifdef FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
+#include "engine/CCountedPointer.h"
 #endif
-// Audio module has no PDB method names. Native bank vtable0129c9ac has destructor and abstract slots1..4;
-// InitSound calls slot3 with the source .lug path. Method names below are explicitly descriptive.
+// Virtual slots 1..10: names, order and prototypes of the class record (LF_FIELDLIST) in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; they agree with the
+// table 0x0129C9AC (slots 1..8 pure, 9 and 10 with a body). The destructor and the constructor are compiler-generated in the PDBs.
 class CASoundBank : public CBaseClassNonCopyable {
 public:
 #ifdef FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
     void InitSymbols(const CWideString& fileName); // FableWin and retail 00A01950.
 #endif
+#ifndef FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
     virtual ~CASoundBank();
-    // CSoundBankLH slot1 00a0b630 opens the compiled file through its backend (ret4).
-    virtual void LoadCompiledBank(const CWideString&)=0;
-    // Slot2 00a0b6c0 closes that backend handle and clears it.
-    virtual void UnloadCompiledBank()=0;
-    virtual void SetSourceLugPath(const CWideString&)=0;
-#ifdef FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32
-    // These intervening abstract slots preserve the order in the TLC base vtable.
-    // Only slot 8 is used by RegisterAtmosSoundBank. The TLC PDBs omit this interface.
-    virtual class CUnprovenValue_00a0ba20 UnprovenSlot04_00a0ba20(long, long) = 0;
-    virtual bool vfunc_5(long, long) = 0;
-    virtual float GetSampleLength(long sample) = 0;
-    virtual void vfunc_7(long) = 0;
-    virtual void SetAtmos() = 0; // Descriptive: CSoundBankLH slot 8 sets its atmosphere flag.
-#ifdef FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES
-    // Opt-in (rows 0x00A0BD20, 0x00A0BD30; CSoundBankLH's overrides 0x00A0BA40, 0x00A0BDE0): slots 9 and 10, not pure in the base (both return
-    // false). Descriptive names; the return type follows the landed slot 9. No layout change.
-    virtual unsigned char IsSoundEventValid(const CCharString& name);        // 9 0x00A0BD20
-    virtual unsigned char IsAtmos();                                         // 10 0x00A0BD30
-#endif
 #endif
+    virtual void Open(const CWideString& fileName) = 0;                                        // slot 1
+    virtual void Close() = 0;                                                                  // slot 2
+    virtual void SetBinaryLocation(const CWideString& location) = 0;                           // slot 3
+    virtual CCountedPointer<const CASoundBankSoundData> GetSoundData(long sound, bool wait) const = 0;   // slot 4 (the parameter names are descriptive)
+    virtual bool IsSoundDataLoaded(long sound, bool wait) const = 0;                           // slot 5
+    virtual float GetSoundDuration(long sound) const = 0;                                      // slot 6
+    virtual void SetAtmosVolume(float volume) = 0;                                             // slot 7
+    virtual void SetAsAtmosBank() = 0;                                                         // slot 8
+    virtual bool IsCriteriaRegistered(const CCharString& criteria) const;                      // slot 9  0x00A0BD20
+    virtual bool IsAtmosBank() const;                                                          // slot 10 0x00A0BD30
 #ifdef FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX
     // Opt-in (agentSND, 2026-11-10, rows 0x005F64DD / 0x005F6793): FableWin.pdb ?GetSoundIndexFromSymbol@CASoundBank@@QBEJABVCCharString@@@Z
     // (and the Fable Anniversary 360 PDB public of the same name, lib_sound_bank_base.cpp), out of line in retail at 0x00A01920.
     long GetSoundIndexFromSymbol(const CCharString& symbol) const;          // 0x00A01920
 #endif
+#ifdef FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
+    // Opt-in (row 0x00A0BAC0 and the rest of the CSoundBankLH unit): the only member with its type (all three PDBs, protected, +4).
+protected:
+    CCountedPointer<CCRCSymbolMap> PSymbolMap;                                                 // +0x04
+#else
 private:
     // Native constructor00a0bd00 zeros both owned-handle words; native dtor00a0bd40 releases them.
     unsigned char ResourceHandle[8];
+#endif
 };
 FABLE_STATIC_ASSERT_AT(27, sizeof(CASoundBank)==12);
 #endif
--- a/rebuild/include/engine/CSoundBankLH.h
+++ b/rebuild/include/engine/CSoundBankLH.h
@@ -1,20 +1,48 @@
 #ifndef FABLE_ENGINE_CSOUNDBANKLH_H
 #define FABLE_ENGINE_CSOUNDBANKLH_H
+#ifdef FABLE_RETAIL_CSOUNDBANKLH_CLASS
+// Opt-in (the rows of the CSoundBankLH unit): the whole class. RTTI .?AVCSoundBankLH@@ : CASoundBank; table 0x0129C9DC, 0x20 bytes (operator new in
+// 0x00A3E430). The class is in no PDB: the overrides take the names of the CASoundBank record; the constructor's argument type, slot 11 and the
+// members are descriptive. The library side (LHA::CSystem, CBank, CEventTriggers, CDriver) is the public interface in FableWin.pdb / Ego_r.pdb.
+#define FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
+#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
+#define FABLE_RETAIL_LHA_CLOADBANKOPTIONS_CTOR
+#endif
 #include "engine/CASoundBank.h"
+#ifdef FABLE_RETAIL_CSOUNDBANKLH_CLASS
+#include "engine/LHA_CBank.h"
+#include "engine/CSoundManagerLH.h"
+class CSoundBankResource_00a0b9a0;                                           // target of the counted pointer at +0x14 (descriptive)
+class CSoundBankLH : public CASoundBank {
+public:
+    CSoundBankLH(CSoundManagerLH* manager);                                  // 0x00A0BAC0
+    virtual ~CSoundBankLH();                                                 // 0x00A0B9A0
+    virtual void Open(const CWideString& fileName);                          // slot 1  0x00A0B630
+    virtual void Close();                                                    // slot 2  0x00A0B6C0
+    virtual void SetBinaryLocation(const CWideString& location);             // slot 3  0x00A0B6E0
+    virtual CCountedPointer<const CASoundBankSoundData> GetSoundData(long sound, bool wait) const;   // slot 4  0x00A0BA20
+    virtual bool IsSoundDataLoaded(long sound, bool wait) const;             // slot 5  0x00A0B8D0
+    virtual float GetSoundDuration(long sound) const;                        // slot 6  0x00A0B900
+    virtual void SetAtmosVolume(float volume);                               // slot 7  0x00A0B980
+    virtual void SetAsAtmosBank();                                           // slot 8  0x00A0B990
+    virtual bool IsCriteriaRegistered(const CCharString& criteria) const;    // slot 9  0x00A0BA40
+    virtual bool IsAtmosBank() const;                                        // slot 10 0x00A0BDE0
+    virtual unsigned int GetAudioDriverCount() const;                        // slot 11 0x00A0B8E0 (descriptive: returns LHA::CBank::GetAudioDriverCount)
+private:
+    CSoundManagerLH* Manager;                                                // +0x0c
+    LHA::CBank* BackendBank;                                                 // +0x10
+    CCountedPointer<CSoundBankResource_00a0b9a0> Resource;                   // +0x14
+    bool Atmos;                                                              // +0x1c
+};
+FABLE_STATIC_ASSERT_AT(20, sizeof(CSoundBankLH) == 0x20);
+#else
 class CSoundSystem;
 // CSoundBankLH (vtable 0129C9DC) stores the system and the backend bank returned by slot 10.
 class CSoundBankLH : public CASoundBank {
 public:
-#ifdef FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES
-    // Opt-in (row 0x00A0BDE0): the slot-10 override (vtable 0x0129C9DC), which returns the flag slot 8 sets. Descriptive names.
-    virtual unsigned char IsAtmos();                                         // 10 0x00A0BDE0
-#endif
     CSoundSystem* SoundSystem;
     void* BackendBank;
-#ifdef FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES
-    unsigned char _unmodelled_14[8];                                         // +0x14
-    unsigned char Atmos;                                                     // +0x1c, set by SetAtmos (slot 8)
-#endif
 };
 FABLE_STATIC_ASSERT_AT(11, offsetof(CSoundBankLH, BackendBank)==0x10);
 #endif
+#endif
--- a/rebuild/include/engine/LHA_CSystem.h
+++ b/rebuild/include/engine/LHA_CSystem.h
@@ -18,6 +18,14 @@
 class CLoadBankOptions {
 public:
     enum EEventTriggerScope { E_SCOPE_NONE, E_SCOPE_GLOBAL, E_SCOPE_LOCAL };
+#ifdef FABLE_RETAIL_LHA_CLOADBANKOPTIONS_CTOR
+    // Opt-in (row 0x00A0B630 CSoundBankLH::Open): both PDB records have the user-written default constructor. The defaults are read from its
+    // expansion there (0x00A0B64B..0x00A0B663): both scopes local, every flag clear.
+    CLoadBankOptions()
+        : TextEventTriggerScope(E_SCOPE_LOCAL), NumericEventTriggerScope(E_SCOPE_LOCAL)
+        , GenerateEventTriggersFromWavNames(false), StoreFullText(false), AllowSubEventDecoding(false), Preload2LocalCache(false)
+        , ProcessGainSendFaderFlags(false), ProcessPitchSendFaderFlags(false), ProcessEnvironmentFlags(false) { }
+#endif
     unsigned int TextEventTriggerScope, NumericEventTriggerScope;
     bool GenerateEventTriggersFromWavNames, StoreFullText, AllowSubEventDecoding;
     bool Preload2LocalCache;
--- a/rebuild/include/engine/CSoundManagerLH.h
+++ b/rebuild/include/engine/CSoundManagerLH.h
@@ -102,6 +102,7 @@
     typedef CVectorMap<CCharString, CSoundAtmosLH*> AtmosMapByName;
 #endif
 #ifdef FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
+    virtual CASoundBank* CreateSoundBank(const CWideString& fileName);                    // slot  1 0x00A3E430
     virtual CASoundEmitter& Get2DEmitter();                                               // slot  9 0x00A3E3A0
     virtual CASoundReceiver& GetReceiver();                                               // slot 11 0x00A3E3B0
     virtual void SetOutputPCMBufferCount(unsigned long count);                            // slot 19 0x00A3E560
--- /dev/null
+++ b/rebuild/include/engine/LHA_CEventTriggers.h
@@ -0,0 +1,25 @@
+#ifndef FABLE_ENGINE_LHA_CEVENTTRIGGERS_H
+#define FABLE_ENGINE_LHA_CEVENTTRIGGERS_H
+// LHA::CEventTriggers, slot 8 of LHA::CSystem. FableWin.pdb and Ego_r.pdb class records: eight pure slots, 4 bytes; the names, the order and
+// the prototypes are theirs.
+#include "engine/LHA_CET.h"
+namespace LHA {
+class CDriver;
+class CEventTriggers {
+public:
+    class CCallback {
+    public:
+        virtual void NumericEventTrigger(unsigned int id) = 0;
+        virtual void TextEventTrigger(unsigned int hash, const char* text) = 0;
+    };
+    virtual unsigned int GetHashCode(const char* text) = 0;
+    virtual CDriver* GetDriver(const CET& event, unsigned int subEvent, unsigned int variation) = 0;
+    virtual int GetSubEventCount(const CET& event) = 0;
+    virtual int GetVariationCount(const CET& event, unsigned int subEvent) = 0;
+    virtual float GetRange(const CET& event) = 0;
+    virtual int GetEventTriggers(CBank* bank, CCallback& callback) = 0;
+    virtual int GetTextEventTriggerCount(CBank* bank) = 0;
+    virtual int GetNumEventTriggerCount(CBank* bank) = 0;
+};
+}
+#endif
```
