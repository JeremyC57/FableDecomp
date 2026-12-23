# K_LIBPK libpk: auto pointers, wide string, sound emitter and two visitor units: READY, 25 rows; graded and tested 2026-12-23 (SR29)

Six open names of the libpk sound library, with their callers. libpk is in none of the three PDB name sets and has no RTTI; the GameCODA SDK (reverb objects only) has none of these names. All names are descriptive: lines in K_LIBPK_descriptive.tsv.

- **00c16950** = `PKCWideString::operator=(const PKCWideString&)`: new header libpk/PKCWideString.h, class name as the landed assignment from text 00c16970. Callers 00c49100 and 00c2d5e0.
- **00c17740** = `PKCAutoDelete<CBankData>::GetChecked`, **00c2f070 00c2f190 00c2f2b0** = `PKCAutoDelete<SSampleHeader / SDriverRecord / CEventRecord>::Release`: instances of the landed libpk/PKCAutoDelete.h. Basis: the trace string in each body names libpk\PKCAutoDelete.h (lines 32 and 42). The record is the one of the list that the only caller fills: 00c2f7d0 00c2fa20 00c2fc70 = `CBankRecordList<T>::Transfer`, the spelling of the landed libpk/CBankProcessor.h.
- **00c3baf0** `SDriverRecord::SDriverRecord()`: its name is right today and would become split by 00c2fa20. The row matches only with its own model of the record (lmpre counts it as new, because it has a new name; HEAD's row has the same model as CAutoMapEntry00c3baf0): retail clears one 16-bit word at +0x20, where libpk/CBankProcessor.h has two byte members.
- **00c37bd0** = `CCreateEntryVisitor::CCreateEntryVisitor(CSoundEmitter*)`: new header libpk/CSoundEmitter.h. One unit, host 00c37c40 `CSoundEmitter::CreateEntriesForSource`; thin rows 00c37bd0 00c379f0 00c37f10 00c37f20 (K_LIBPK_OPTION_S.tsv). All five functions stand in the host once.
- **00c37990** = `CSoundEmitter::CreateEntry(void*)` (landed on a stand-in class CEntryHost_00c37990): the constructor 00c37c90 (table 0x012B5370) calls 00c37c40 on itself, which passes `this` to 00c37bd0 (kept at +4), and 00c379f0 loads ecx from +4 and jumps to 00c37990. Its only other caller is 00c2bab0, which compares +8 of the same object, the emitter's source.
- The sibling unit of `CAllocateVisitor` gets the same form: host 00c362f0 `CResourceWorld::AllocateForAll`, thin rows 00c36260 00c36270 00c36690 00c366a0; libpk/CAllocateVisitor.h declares the destructor. HEAD had the implicit destructor in 00c36690 without a type record, and a second body of the constructor 00c36270 in 00c362f0. All names stay.
- 00c17400 keeps `CScriptHost` (table 0x012B25A8). The class has a second landed name, CStreamSoundBank; a change of this row alone would split `CScriptHost::QueueEvent` 00c0e9e0. To be done later together with the header.

- 00c37c90 is the constructor of CSoundEmitter but keeps its landed name `COpinionState_00c37c90`: its caller 00c2bb10 has a third class name for it, so the three texts must change together. Not in this kit.

The class table 0x012B528C becomes `??_7CCreateEntryVisitor@@6B@` (K_LIBPK_VT_GONE.tsv names the old one). Its slots are 00c379f0 Visit and 00c37f20 (deleting destructor); so these two and the destructor 00c37f10 take the class's names.

**The destructors 00c37f10 `CCreateEntryVisitor::~CCreateEntryVisitor()` and 00c36690 `CAllocateVisitor::~CAllocateVisitor()`: written out, defined out of the class, STRONG. No MAY line needed** (00c37f10 is strong at HEAD too; 00c36690 was pick-any). For the README:
- They store 0x012B465C, the table of the abstract visitor. They are still not that class's own destructor: Fable.exe has the same seven bytes four times (00c2cd20 00c2cd40 00c36690 00c37f10), and the abstract class has only one table. Its inline destructor would be one pick-any function, of which the linker keeps one copy. So each derived visitor class has its own.
- The bytes cannot tell a written-out empty destructor from an implicit one. The written-out form is used because no type record of either class exists.
- 00c37f20 and 00c366a0 are deleting destructors (compiler functions, pick-any).

New tests (src4t/) for 00c379f0 00c37f10 00c37f20 00c36260 00c36270 00c36690 00c366a0: they build the visitor of the real header on a stand-in callee and go through its table. Before, 00c379f0 00c37f10 00c36260 only printed PASS and the others tested a copy of the text.

Unwind rows: 18 rows of 0121xxxx include texts of the kit. The unwind blocks of the ten texts they include have the same bytes and the same order as at HEAD (only names of callees change).
selpick.sh prints 22 STOP lines; none is a fault. 17 are for unwind rows that only include another row's text: the kit's (they follow by themselves) or 00c16d90 (01211dc1) and 00c174a0 (01211e57 01211e62 01211e6d). 00c16d90 00c16f00 00c17640 keep their own second bodies of `CBankDataOwner::~CBankDataOwner` and `GetChecked` (private names, EQUAL to 00c17910 and 00c17740). 00c174a0 keeps its own second body of `CAutoDeletePointer::GetChecked` (192 bytes): on a null pointer it builds the empty error string through CString(const char*) where 00c17740 does it in place; nothing else differs. Shown to do the same with a directed test (K_LIBPK_getchk_00c174a0.txt): pointer null and set, report function null and set, constructor run as retail code; same calls with the same values in all 4 cases, 3 of 3 deliberate mistakes found. All four are as at HEAD; they go with the CStreamSoundBank change. The 88 LOOK lines are copies of the wrong old name of 00c37f20 (CLandscapeBackgroundPatch), whose home is 00c3c810; nothing refers to them.
New copies: none has a strong home, and no landed object outside the kit defines one of the new pick-any names strongly (ncopy.py, ndef.py).
Pick-any becomes strong: 00c36690. No object outside the unit holds a copy: CAllocateVisitor stands only in libpk/CAllocateVisitor.h and in the five rows 00c362f0 00c36260 00c36270 00c36690 00c366a0, all in the kit (search in HEAD's sources; the census cache of 22 December agrees). The unwind row 01214425 includes the text of 00c362f0 and follows by itself.
Strong becomes pick-any: 00c17740, an instance of a class template. Its other copy, in 00c17940, is EQUAL.
All rows are B's by claim (libpk/CAllocateVisitor.h too).

Rows (25):

- 00c16950 `<plans>/src4/K_LIBPK/00c16950.cpp`: RELOCATION_MATCH; test PASS; new self ??4PKCWideString@@QAEAAV0@ABV0@@Z
- 00c49100 `<plans>/src4/K_LIBPK/00c49100.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00c2d5e0 `<plans>/src4/K_LIBPK/00c2d5e0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00c17740 `<plans>/src4/K_LIBPK/00c17740.cpp`: RELOCATION_MATCH; test PASS; new self ?GetChecked@?$PKCAutoDelete@UCBankData@@@@QAEPAUCBankData@@XZ
- 00c2f070 `<plans>/src4/K_LIBPK/00c2f070.cpp`: RELOCATION_MATCH; test PASS; new self ?Release@?$PKCAutoDelete@USSampleHeader@@@@QAEPAUSSampleHeader@@XZ
- 00c2f190 `<plans>/src4/K_LIBPK/00c2f190.cpp`: RELOCATION_MATCH; test PASS; new self ?Release@?$PKCAutoDelete@USDriverRecord@@@@QAEPAUSDriverRecord@@XZ
- 00c2f2b0 `<plans>/src4/K_LIBPK/00c2f2b0.cpp`: RELOCATION_MATCH; test PASS; new self ?Release@?$PKCAutoDelete@UCEventRecord@@@@QAEPAUCEventRecord@@XZ
- 00c2f7d0 `<plans>/src4/K_LIBPK/00c2f7d0.cpp`: RELOCATION_MATCH; test PASS; new self ?Transfer@?$CBankRecordList@USSampleHeader@@@@QAE_NPAVPKSerialiseCParser@@@Z
- 00c2fa20 `<plans>/src4/K_LIBPK/00c2fa20.cpp`: RELOCATION_MATCH; test PASS; new self ?Transfer@?$CBankRecordList@USDriverRecord@@@@QAE_NPAVPKSerialiseCParser@@@Z
- 00c2fc70 `<plans>/src4/K_LIBPK/00c2fc70.cpp`: RELOCATION_MATCH; test PASS; new self ?Transfer@?$CBankRecordList@UCEventRecord@@@@QAE_NPAVPKSerialiseCParser@@@Z
- 00c37bd0 `<plans>/src4/K_LIBPK/00c37bd0.cpp`: RELOCATION_MATCH; test PASS; new self ??0CCreateEntryVisitor@@QAE@PAVCSoundEmitter@@@Z
- 00c37c40 `<plans>/src4/K_LIBPK/00c37c40.cpp`: RELOCATION_MATCH; test PASS; new self ?CreateEntriesForSource@CSoundEmitter@@QAEXXZ
- 00c17400 `<plans>/src4/K_LIBPK/00c17400.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00c37c90 `<plans>/src4/K_LIBPK/00c37c90.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00c3baf0 `<plans>/src4/K_LIBPK/00c3baf0.cpp`: RELOCATION_MATCH; test PASS; new self ??0SDriverRecord@@QAE@XZ
- 00c379f0 `<plans>/src4/K_LIBPK/00c379f0.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); new self ?Visit@CCreateEntryVisitor@@UAEXPAX@Z
- 00c37f10 `<plans>/src4/K_LIBPK/00c37f10.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); new self ??1CCreateEntryVisitor@@UAE@XZ
- 00c37f20 `<plans>/src4/K_LIBPK/00c37f20.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); new self ??_GCCreateEntryVisitor@@UAEPAXI@Z
- 00c37990 `<plans>/src4/K_LIBPK/00c37990.cpp`: RELOCATION_MATCH; test PASS; new self ?CreateEntry@CSoundEmitter@@QAEXPAX@Z
- 00c2bab0 `<plans>/src4/K_LIBPK/00c2bab0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00c362f0 `<plans>/src4/K_LIBPK/00c362f0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00c36260 `<plans>/src4/K_LIBPK/00c36260.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); self stays
- 00c36270 `<plans>/src4/K_LIBPK/00c36270.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); self stays
- 00c36690 `<plans>/src4/K_LIBPK/00c36690.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); self stays
- 00c366a0 `<plans>/src4/K_LIBPK/00c366a0.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); self stays

Names that become equal to the original (16): 00c16950 00c17740 00c2f070 00c2f190 00c2f2b0 00c36180 00c36260 00c36690 00c366a0 00c37990 00c379f0 00c37bd0 00c37c40 00c37f20 00c3baf0 012b528c.

Lines table: `<plans>/K_LIBPK_lines.tsv` (25 self, 25 source, 25 test, 29 call, 5 flags, 8 option_s, 28 descriptive, 22 stays_open, 16 move). lmpre.sh: 1 new models, OK. closes.py: no name that is right today becomes split.

Header patch: `<lane>/K_LIBPK.diff`

```diff
--- a/rebuild/include/libpk/CAllocateVisitor.h
+++ b/rebuild/include/libpk/CAllocateVisitor.h
@@ -12,6 +12,8 @@
 struct CAllocateVisitor : public CVtable_012b465c {              // 8 bytes
     CResourceWorld* m_pWorld;                                    // +0x04
     CAllocateVisitor(CResourceWorld* world);                     // 0x00C36270
-    virtual void Visit(void* owner);
+    virtual void Visit(void* owner);                             // 0x00C36260
+    virtual ~CAllocateVisitor();                                 // 0x00C36690, deleting destructor 0x00C366A0. The bytes also fit an implicit destructor; a
+                                                                 // class without a PDB type record gets the written-out one.
 };
 #endif // FABLE_LIBPK_CALLOCATEVISITOR_H
--- /dev/null
+++ b/rebuild/include/libpk/PKCWideString.h
@@ -0,0 +1,15 @@
+#ifndef FABLE_LIBPK_PKCWIDESTRING_H
+#define FABLE_LIBPK_PKCWIDESTRING_H
+// libpk's wide string over an owned character array. Identity (descriptive; libpk has no PDB or RTTI and the GameCODA SDK does not name
+// the class): the spelling of the landed assignment from text, 0x00C16970; Assign writes its text through the array whose trace strings
+// name libpk\PKCAutoDeleteArray.h. No destructor is declared here: 0x00C169A0 is the array's.
+class PKCWideString {
+public:
+    unsigned short* m_pData;                                // +0x00 the array: characters
+    unsigned long m_count;                                  // +0x04 and length + 1
+    void Assign(const unsigned short* text);                // 0x00C16820
+    const unsigned short* GetText() const;                  // 0x00C16800
+    PKCWideString& operator=(const PKCWideString& other);   // 0x00C16950
+    PKCWideString& operator=(const unsigned short* text);   // 0x00C16970
+};
+#endif
--- /dev/null
+++ b/rebuild/include/libpk/CSoundEmitter.h
@@ -0,0 +1,65 @@
+// libpk sound emitter (vtable 0x012B5370, constructor 0x00C37C90, destructor 0x00C37DA0) and the visitor it walks its source with.
+// Identity (descriptive; libpk has no PDB or RTTI, and the GameCODA SDK does not name these classes): CSoundEmitter and its slot
+// names are the landed spellings (0x00C37A00, 0x00C37A10, 0x00C37A30, 0x00C37A40, 0x00C37AD0); the abstract visitor has the name of its
+// landed deleting destructor 0x00C2CD70; CCreateEntryVisitor says what its slot 0 does.
+#ifndef FABLE_LIBPK_CSOUNDEMITTER_H
+#define FABLE_LIBPK_CSOUNDEMITTER_H
+#include "libpk/PKCTRList.h"
+#include "libpk/CAllocateVisitor.h"                        // CVtable_012b465c, the abstract item visitor
+
+class CSoundEmitter;
+class CInstanceRegistry;
+
+class CCreateEntryVisitor : public CVtable_012b465c {       // vtable 0x012B528C
+public:
+    CCreateEntryVisitor(CSoundEmitter* emitter);            // 0x00C37BD0
+    virtual void Visit(void* item);                         // 0x00C379F0
+    virtual ~CCreateEntryVisitor();                         // 0x00C37F10, deleting destructor 0x00C37F20. Not the base's destructor: retail has the
+                                                            // same 7 bytes four times (0x00C2CD20 0x00C2CD40 0x00C36690 0x00C37F10), one for each visitor class
+    CSoundEmitter* m_pEmitter;                              // +0x04
+};
+
+// The source's item list. PKCTRList<T> is abstract; a member needs the concrete list with its four comparators.
+class CEmitterSourceItems : public PKCTRList<void> {
+public:
+    virtual int IsEqual(const void* a, const void* b) const;
+    virtual int IsLess(const void* a, const void* b) const;
+    virtual int IsKeyEqual(const void* key, const void* item) const;
+    virtual int IsKeyLess(const void* key, const void* item) const;
+};
+
+struct CEmitterSource {                                     // the object the emitter plays (+0x08 of the emitter)
+    unsigned char _00[8];
+    CEmitterSourceItems m_items;                            // +0x08 (only slot 10, ForEach, is proven here)
+};
+
+struct SEmitterSourceItem {                                 // an item of the visitor of 0x00C2BAB0 (only its source is read)
+    void* _00;
+    CEmitterSource* m_pSource;                              // +0x04
+};
+
+struct SEmitterPosition {
+    float x, y, z, w;
+};
+
+class CSoundEmitter {
+public:
+    virtual void* v00();
+    virtual void ReleaseA(long handle);                     // 0x00C37A00
+    virtual void SetScalar(long handle, float value);       // 0x00C37A10
+    virtual void v03(long handle, long value);
+    virtual void ReleaseB(long handle);                     // 0x00C37A30
+    virtual void SetPosition(long handle, const SEmitterPosition& position);    // 0x00C37A40
+    void SyncVoice3D();                                     // 0x00C37AD0
+    void CreateEntry(void* item);                           // 0x00C37990
+    void CreateEntriesForSource();                          // 0x00C37C40
+
+    CInstanceRegistry* m_pOwner;                            // +0x04
+    CEmitterSource* m_pSource;                              // +0x08
+    long m_handle;                                          // +0x0c
+    float m_scalar;                                         // +0x10
+    SEmitterPosition m_position;                            // +0x14
+    bool m_positionDirty;                                   // +0x24
+    // +0x28 the entry list, +0x58, +0x5c the parameter flags: see 0x00C37C90
+};
+#endif
```
