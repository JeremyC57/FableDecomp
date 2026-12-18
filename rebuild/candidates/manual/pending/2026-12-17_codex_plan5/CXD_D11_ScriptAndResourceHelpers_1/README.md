# CXD_D11_ScriptAndResourceHelpers_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f

11 decisions only. No staged files, header claims or verified moves. 7 unresolved entries.

The four virtual overrides at 00cfcb20, 00e4a000, 00e4a250 and 00e4a990 require F1-H1. The allocation units 00cfca60, 00e49f10, 00e4a190 and 00e4a890 install the correct vtables but declare local models without these overrides. Their current bindings only name the tables. No binding of an assigned method spelling authorizes an edit to those outside rows. Coordinate the emitting units, guarded declarations and vtable checks before landing.

For 00de8300 the forwarded CScriptThing depends on 01238c8c and 01231710. For the scripted-object array copies coordinate 00cd2bf1 and 00cd2c7c with B. The resource helpers share callers with B, and 00f3faa0 also touches A at 00a87090. The resource entry is private. Avoid adding a public stand-in. The two Ransom Victim predicates and the Bandit Camp Path persistence method moved to the independent ScriptEntities scope.

## Evidence

- 00cd2eb6  STLport fable_containers.h and 00cd2bf1. The caller keeps first and last in ECX and EDX, passes result, the iterator tag address and a null int distance pointer to the landed __copy specialization for CScriptGameResourceObjectScriptedThingBase. The false tag selects the element-wise dispatch.
- 00cd3119  STLport fable_containers.h and 00cd2c7c. The caller keeps first and last in ECX and EDX, passes result, the iterator tag address and a null int distance pointer to the landed __copy_backward specialization for CScriptGameResourceObjectScriptedThingBase. The false tag selects the element-wise dispatch.
- 00cd4e30  FableWin 0309bb40. The placement copy initializes the two CCharString members at +0 and +4 via 0099ec30 and copies the value at +8, the CSymbolMap::CSymbolInfo layout.
- 00cfcb20  FableWin 0367db90. Alloc 00cfca60 installs 012c7c94. CEntityScriptBase slot 5 precedes OnInterrupted. CNecropolisEnemy decrements TotalSpawnedCreaturesAlive at parent +68. Ego_r 00cfcd80 confirms the private override.
- 00de8300  FableWin 03b198b0. The 012dd860 table installed at 00de6d7e has CSpawnedFunc1<CQ_RansomVictimScript, CScriptThing> deleting wrapper 00de8340 and this entry in slot 4. The method calls Func with a copy of Par1 and sets StopRunning.
- 00e4a000  FableWin 0397a880. Alloc 00e49f10 installs 012e4ef8. CEntityScriptBase slot 5 precedes OnInterrupted. CReluctantTrader sets TraderDead at parent +4c after Me.MsgIsKilledBy.
- 00e4a250  FableWin 0397ad00. Alloc 00e4a190 installs 012e4f14. CEntityScriptBase slot 5 precedes OnInterrupted. CSafeTrader sets SafeTraderAppeared at parent +4d. Ego_r 00e9d7a0 confirms.
- 00e4a990  FableWin 0397bb60. Alloc 00e4a890 installs 012e4fc4. CEntityScriptBase slot 5 precedes OnInterrupted. CBanditLeader sets LeaderDead at parent +4e after Me.MsgIsKilledBy. Ego_r 00e9e070 confirms.
- 00f37a30  00f37b30, 00f37a00 and CGPUScratchBufferTextureManager.h. The opposite direction of the same 44-byte copy as 00f37b30 uses random-access iterators, an int distance and the advanced result. The matching typed fill at 00f37a00 follows the entry copy constructor at 00f37970.
- 00f38410  FableWin 03176870. The 1ch-byte CResourcePage placement copy includes the embedded CArray<long> through 00514160. Adjacent copy and fill operations 00f38440 and 00f384e0 use the same type.
- 00f3faa0  00f3f890 overflow and 00f3faf0 resize. The 12-byte element is placement-copied via 00a87090 or passed to 00f3f890. That overflow method and adjacent resize both name the vector of CArray<unsigned short>.
