# K1_H HEADER KIT: READY, 10 rows; graded and tested 2026-12-23 (SR29)

Closes 5 names: 00401490 0041c830 0042b144 00437a30 00519230. 00436ac0 (HOT) closes when 008e60d0 (O2_5A) and K1_17 are in as well.

Header edits, all behind new macros (without the macro no unit changes); the edited files stand in <lane>/include:
1. engine/CScriptedMapBrush.h: FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME (0082e250, 004ff900).
2. engine/CWorldMap.h: FABLE_RETAIL_CWORLDMAP_REGISTERSCRIPTEDMAPBRUSH (004ff900, 00820f80).
3. engine/CTCActivationReceptorBase.h: FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ADDTRIGGER (007f7810).
fable_string.h is NOT touched.

**For the README:** 0041e6d3 includes fable_string.h itself between `#pragma optimize("t", on)` and `#pragma optimize("s", on)`. Fidelity: scaffolding, not retail. Reason: a copy takes the optimize setting in force where the inline function is defined (EXTRA_RULES, 2026-12-22, new-self scan), and the used copy of GFStringsAreEqual in this unit must equal its home 0x00401490 (16 bytes, speed form). Compared before and after: the row itself and all its other used copies are byte for byte the same; two UNUSED copies change size (??8CWideString@@QBE_NPBG@Z 43 to 50, ??8CWideStringData@@QBE_NPBG@Z 15 to 17), neither name has a home row.


**0041e6d3 needs about 30 s to compile: give it a limit of 300 s.** Its copies of 0042b144 0042af3c 0042b040 0041c830 00401490 equal their homes now; the other used copies that differ are byte for byte as in the object of B4 of Dec 22.
0082e250 takes its PDB name ?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ (Ego_r and FableWin). Rows that still bind a stand-in for it: 0081e960 0081e9f0 00820c90 00820b80 (not HOT, later).
0047547d: caller 00475453 still binds a private name; later.
Order: 007f7810 before 0077b1c0; 0082e250 before 004ff900 before 00820f80.
Out: 006d41f0 (matches only with two local models). 00567240 with 00567a40 (not HOT): they match only when CWideStringData::operator== in fable_string.h compares without its named reference (text var/567240_hdr.cpp in SR29/p4).

Rows (10):

- 0041e6d3 `<plans>/src4/0041e6d3.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00401490 `<plans>/src4/00401490.cpp`: RELOCATION_MATCH; test PASS; new self ?GFStringsAreEqual@@YI_NPBG0@Z
- 0042b144 `<plans>/src4/0042b144.cpp`: RELOCATION_MATCH; test PASS; new self ??$GetDef@VCDefClassBase@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCDefClassBase@@@@@Z
- 0041c830 `<plans>/src4/0041c830.cpp`: MATCH; test PASS; new self ??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z
- 00519230 `<plans>/src4/00519230.cpp`: RELOCATION_MATCH; test PASS; new self ??A?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEAAJABVCCharString@@@Z
- 004ff900 `<plans>/src4/004ff900.cpp`: RELOCATION_MATCH; test PASS; new self ?RegisterScriptedMapBrush@CWorldMap@@QAEXJABVCScriptedMapBrush@@@Z
- 00820f80 `<plans>/src4/00820f80.cpp`: RELOCATION_MATCH; test PASS; self stays
- 007f7810 `<plans>/src4/007f7810.cpp`: RELOCATION_MATCH; test PASS; new self ?AddTrigger@CTCActivationReceptorBase@@QAEXAAVCTCActivationTrigger@@@Z
- 0077b1c0 `<plans>/src4/0077b1c0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0082e250 `<plans>/src4/0082e250.cpp`: MATCH; test PASS; new self ?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ

Names that become equal to the original (8): 00401490 0041c830 0042b144 00437a30 004ff900 00516af0 00519230 007f7810.

Lines table: `<plans>/K1_H_lines.tsv` (10 self, 10 source, 10 test, 8 call, 1 descriptive, 8 move, 3 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.

Header patch: `<lane>/K1_H.diff`

```diff
--- a/rebuild/include/engine/CScriptedMapBrush.h
+++ b/rebuild/include/engine/CScriptedMapBrush.h
@@ -67,6 +67,11 @@
     void SetThingToMove(unsigned __int64,const C3DVector&,const C3DAngles&);
     void SetThingToDelete(unsigned __int64);
     void SetThingToAdd(unsigned __int64);
+#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME
+    // Opt-in (row 0x004FF900 CWorldMap::RegisterScriptedMapBrush): Ego_r.pdb ?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ, out of line in retail
+    // (0x0082E250). Declaration only: no layout change.
+    const CCharString& GetName() const;                         // 0x0082E250
+#endif
 #ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
     // FIX1 opt-in: Ego_r.pdb ?GetThemeBlend@CScriptedMapBrush@@QBEEJJK@Z (retail 0x0082E3D0; caller 0x008203A0 binds it).
     unsigned char GetThemeBlend(long,long,unsigned long) const;
--- a/rebuild/include/engine/CWorldMap.h
+++ b/rebuild/include/engine/CWorldMap.h
@@ -41,6 +41,11 @@
     // FableWin 01C83300 and the call at 00642B3F both take the three-component position.
     C3DVector ConvertLocalCoordsToWorldMapCoords(long map, const C3DVector& pos) const;
 #endif
+#ifdef FABLE_RETAIL_CWORLDMAP_REGISTERSCRIPTEDMAPBRUSH
+    // Opt-in (row 0x004FF900): Ego_r.pdb ?RegisterScriptedMapBrush@CWorldMap@@QAEXJABVCScriptedMapBrush@@@Z; its caller is CMap::CreateScriptedMapBrush
+    // 0x00820F80. Declaration only: no layout change.
+    void RegisterScriptedMapBrush(long map, const class CScriptedMapBrush& brush);   // 0x004FF900
+#endif
 #ifdef FABLE_RETAIL_CWORLDMAP_SETREGIONSASCONNECTED
     // Opt-in (NF433, row 0x0088E3D0 CGameScriptInterface::MiniMapAllowRouteBetweenRegions): Ego_r.pdb / FableWin.pdb
     // ?SetRegionsAsConnectedInGraph@CWorldMap@@QAEXABVCCharString@@0_N@Z, out of line in retail at 0x004FC970 (the row's call on
--- a/rebuild/include/engine/CTCActivationReceptorBase.h
+++ b/rebuild/include/engine/CTCActivationReceptorBase.h
@@ -63,6 +63,12 @@
     unsigned char _pad_0x21[0x3];                            // +0x21
     unsigned long FramesAfterActivationToDeactivate;         // +0x24
     unsigned long FrameAtLastActivation;                     // +0x28
+#ifdef FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ADDTRIGGER
+// Opt-in (row 0x007F7810): Ego_r.pdb / FableWin.pdb ?AddTrigger@CTCActivationReceptorBase@@QAEXAAVCTCActivationTrigger@@@Z; CTCActivationTrigger::OnInitialActivate
+// 0x0077B1C0 calls it with the trigger. Declaration only: no layout change.
+public:
+    void AddTrigger(class CTCActivationTrigger& trigger);                 // 0x007F7810
+#endif // FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ADDTRIGGER
 #ifdef FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_REMOVETRIGGER
 // agentFAM05 (2026-11-11): Ego_r.pdb / FableWin.pdb ?RemoveTrigger@CTCActivationReceptorBase@@QAEXAAVCTCActivationTrigger@@@Z, out of line at
 // 0x007F7750 (CTCActivationTrigger::OnKill 0x0077B0B0 calls it with the trigger). Declaration only: no layout change.
```
