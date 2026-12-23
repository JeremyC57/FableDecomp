# K_CONSOLELINE CConsoleCommandLine: table, constructors, list insert: READY, 7 rows; graded and tested 2026-12-23 (SR29)

The class table of CConsoleCommandLine 0129c400 on engine/CConsoleCommandLine.h. Split off from K_STRCTOR: 009ee180 emits the table, slot 0 (009ee390) had a private name, and with its right name the copies in the other five rows would differ. So the seven land together.

- **009ee180** = `std::_Construct<CConsoleCommandLine>` (instance in FableWin.pdb; the vtable stored is the one of the class, RTTI). Binds ??0CCharString@@QAE@ABV0@@Z now.
- **009ee390** = `??_GCConsoleCommandLine@@UAEPAXI@Z`, slot 0 of the table. Both PDBs flag the virtual destructor compiler-generated in the class record, and the body stores no vtable: implicit form, emitted by a marked harness in an anonymous namespace.
- **009ea2b0 009ea2e0 009eea10**: the three constructors, names stay; row-local class replaced by the header. Both PDBs list all three as written by hand (the copy constructor too; it calls CBaseClass() 0099a2d0).
- **009ecd80** CConsole::CConsole: name stays; only its local CCharString and CConsoleCommandLine are replaced by the shared headers (the local CConsole model stays, it is not new).
- **009eeb00** = list<CConsoleCommandLine>::insert, now an instance of the shared stlport/fable_containers.h; the name gets the full STLport arguments, which its caller 009eaf80 binds already.

**Header** engine/CConsoleCommandLine.h: two opt-ins, FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD (special members as in the PDB records) and FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES (two inline bodies for the rows where retail expands them). No text of another row or test changes (preprocessed both ways).

**Copies:** 009eb260 (account C, C_STRINGS_2) emits ??_GCConsoleCommandLine and ??0CConsoleCommandLine(const CCharString&); both are EQUAL to the homes. No used differing copy.

**Class tables:** VTPRE OK, 7 rows with a class table, with the VT_GONE.tsv of the kit: <lane>/VT_GONE.tsv (one line, for 009ee180).

To claim: 009ee180 009ee390 009ea2b0 009ea2e0 009eea10 009ecd80 009eeb00 (C's range) and engine/CConsoleCommandLine.h.

Rows (7):

- 009ee180 `<plans>/src4/009ee180.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Construct@VCConsoleCommandLine@@V1@@std@@YIXPAVCConsoleCommandLine@@ABV1@@Z
- 009ee390 `<plans>/src4/009ee390.cpp`: RELOCATION_MATCH; test PASS; new self ??_GCConsoleCommandLine@@UAEPAXI@Z
- 009ea2b0 `<plans>/src4/009ea2b0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 009ea2e0 `<plans>/src4/009ea2e0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 009eea10 `<plans>/src4/009eea10.cpp`: RELOCATION_MATCH; test PASS; self stays
- 009ecd80 `<plans>/src4/009ecd80.cpp`: RELOCATION_MATCH; test PASS; self stays
- 009eeb00 `<plans>/src4/009eeb00.cpp`: RELOCATION_MATCH; test PASS; new self ?insert@?$list@VCConsoleCommandLine@@V?$allocator@VCConsoleCommandLine@@@std@@@std@@QAE?AU?$_List_iterator@VCConsoleCommandLine@@U?$_Nonconst_traits@VCConsoleCommandLine@@@std@@@2@U32@ABVCConsoleCommandLine@@@Z

Names that become equal to the original (4): 009ee180 009ee390 009eeb00 0129c400.

Lines table: `<plans>/K_CONSOLELINE_lines.tsv` (7 self, 7 source, 7 test, 2 call, 1 stays_open, 4 move). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.

Header patch: `<lane>/K_CONSOLELINE.diff`

```diff
--- a/rebuild/include/engine/CConsoleCommandLine.h
+++ b/rebuild/include/engine/CConsoleCommandLine.h
@@ -7,7 +7,15 @@
 class CConsoleCommandLine : public CBaseClass {
 public:
     CConsoleCommandLine();
+#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
+    // Opt-in (the rows of the CConsoleCommandLine table 0x0129C400): the special members as the class records of Ego_r.pdb and FableWin.pdb
+    // flag them. Three constructors written by hand; the virtual destructor is compiler-generated, so it is not declared (its deleting form
+    // 0x009EE390 stores no vtable).
+    CConsoleCommandLine(const CConsoleCommandLine& other);                   // 0x009EA2E0
+    CConsoleCommandLine(const CCharString& entry);                           // 0x009EEA10
+#else
     virtual ~CConsoleCommandLine();
+#endif
 private:
     CCharString CurrentEntry;
     bool UserEntry;
@@ -23,4 +31,11 @@
 #endif
 };
 FABLE_STATIC_ASSERT_AT(16, sizeof(CConsoleCommandLine)==0x10);
+#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES
+// Opt-in, with FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD: the bodies of 0x009EA2B0 and 0x009EA2E0, which retail expands in other functions of the
+// same unit (0x009ECD80; 0x009EE180, 0x009EEB00). Both leave the base to CBaseClass() 0x0099A2D0.
+inline CConsoleCommandLine::CConsoleCommandLine() : CurrentEntry(""), UserEntry(false), CursorPosition(0) { }
+inline CConsoleCommandLine::CConsoleCommandLine(const CConsoleCommandLine& other)
+    : CurrentEntry(other.CurrentEntry), UserEntry(other.UserEntry), CursorPosition(other.CursorPosition) { }
+#endif
 #endif
```
