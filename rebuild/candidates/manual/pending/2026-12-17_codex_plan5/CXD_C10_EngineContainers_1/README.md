# CXD_C10_EngineContainers_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2. Seven proposals accepted against 171 ledger entries. Three deferred cases. All proposed addresses were free. No staged edits, header claim or verified moves. The caller 0043024e belongs to P3 and remains outside this handback.

## Map constructors

The 00430022 allocator base is the child of the CCharString to long tree in ListAndTreeOperations. New type evidence supersedes the earlier LEFT record for 004301c9. The unsigned long to unsigned long serializer at 004312b4 and tree assignment at 00432a35 both call the cleanup at 00430046. It precedes the base constructor at 0043006f. The corresponding tree constructor at 004301c9 calls the latter, and the adjacent cleanup at 004301f3 calls the former. The 0043024e caller uses both paths.

## Engine list and GUI text

CEngineManager::Engines is a list of CIEngine pointers at +4 in the Ego_r layout. The destructor at 00437040 calls 00436900 on that field. The paired 00436a00 jump links the two adjacent constructor and destructor sequences. The clear operation at 004367c0 is inferred from the same linked-list free loop. Its type has lower confidence because no direct call remains.

The CScriptScreenText destructor is a one-PDB name in FableWin. The layout, reverse member destruction and nearby copy constructor in NPlayerGui support its placement.

## Additional address references

- 004368e0  `??0?$_List_base@PAVCIEngine@@V?$allocator@PAVCIEngine@@@std@@@std@@QAE@ABV?$allocator@PAVCIEngine@@@1@@Z`  
  std. CEngineManager::~CEngineManager at 00437040 calls the 00436900 list cleanup at 00437056 on Engines at +4. The list destructor jumps there at 00436a00. The adjacent constructors each allocate a 12-byte sentinel.
- 004369e0  `??0?$list@PAVCIEngine@@V?$allocator@PAVCIEngine@@@std@@@std@@QAE@ABV?$allocator@PAVCIEngine@@@1@@Z`  
  std. CEngineManager::~CEngineManager at 00437040 calls the 00436900 list cleanup at 00437056 on Engines at +4. The list destructor jumps there at 00436a00. The adjacent constructors each allocate a 12-byte sentinel.
- 0043f3a0  `??1CScriptScreenText@NPlayerGui@@QAE@XZ`  
  one-pdb:FableWin. FableWin 01a7c2b0. Ego_r layout CScriptScreenText identifies CWideString Text at +0 and CCharString FontName at +16. Retail destroys these in reverse order. The copy constructor is at 0043f490.
