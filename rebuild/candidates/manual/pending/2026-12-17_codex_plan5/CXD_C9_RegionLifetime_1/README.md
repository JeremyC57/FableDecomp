# CXD_C9_RegionLifetime_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2. Thirteen proposed names with two dependent EH slices deferred. The pending check accepted all thirteen against 177 records, using 21 prospective addresses. No staged edits, header claims or verified moves.

## Snapshot copy

The landed CRegionSnapshot constructor at 00c46400 declares the abstract CRegionVisitor and concrete CRegionCopier. The base table 012b7d50 has a pure first slot and the deleting destructor at 00c46520. The derived table 012b7d58 supplies Visit at 00c46360 and a deleting thunk at 00c46500. The actual Visit copies three words per destination. Use the declared SRegionEntry reference for that payload. The node in the region tree has an additional flag preceding its twelve-byte key.

## Region list

The three neighboring list tables 012b7d68, 012b7db0 and 012b7df8 share slot 10 at 00c46af0. The adjacent typed getter slots take SRegionNode. The stack visitor passed to the container implementation at slot 13 installs 012b7da8. Its deleting thunk and the ForEach cleanup both call 00c46b40, which restores 012b1c90. The list cleanup instead restores 012b1ab0, the CTypedListBase table in libpk/PKCTRList.h. The concrete CRegionList destroys its embedded tree separately at 00c46d30. Slot 16 is identical at 012b7db0 and 012b7df8. TransferAllFrom follows the concrete list naming used for other PKCTRList specializations.

## Application boundary

Apply with RegionMap and RegionKeys. The existing caller 00c466f0 supplies the signatures for InternVector and ScaleGridVector. Reconcile the two-component CGridVector views with C2DVector where the grid and key units meet. The shared T spelling has many other owners. Keep the parked 00c46b70 and 00c46cc0 thunks outside this handback and coordinate the cleanup rows at 012155d0 and 012155f0 with the earlier region kit. Pipeline5 routed twelve proposals H and one A.

## Additional address references

- 00c46550  `??0SRegionLookupKey@@QAE@ABVC2DVector@@@Z`  
  one-source:CRegionMap::ForEach at 00c465b0 and RegionKeys. Copies the two components and stores GetLength at +8. The 12-byte key and the ordering tests at 00c466c0 agree with the comparator slots in RegionKeys.
- 00c46570  `??0SRegionNode@@QAE@ABVC2DVector@@@Z`  
  one-source:CRegionMap::ForEach at 00c465b0 and RegionKeys. Clears the flag and writes the same 12-byte lookup key at +4. The 16-byte SRegionNode is the element used by GetFirst at 00c46a70 and the comparator at 00c46c40.
- 00c465f0  `?InternVector@CGridCornerAccumulator@@QAEXPBUCGridVector@@H@Z`  
  one-source:CGridCornerAccumulator::AddGridCorners at 00c466f0. Retain the binding at 00c466f0. The four corner calls create or find an SRegionNode by position and length. Only the first passes 1 to set the leading flag.
- 00c46ae0  `??1?$PKCTRList@USRegionNode@@@@UAE@XZ`  
  one-source:libpk/PKCTRList.h and region list table 012b7df8. The deleting thunk at 00c46cc0 is slot 4 at 012b7db0. It calls this destructor, which restores the CTypedListBase table 012b1ab0. The constructor and destructor cleanups at 012155d0 and 012155f0 use the same list base.
- 00c46bb0  `?TransferAllFrom@CRegionList@@UAEXPAV?$PKCTRList@USRegionNode@@@@@Z`  
  one-source:libpk/PKCTRList.h and region list table 012b7df8. Extended slot 16 in 012b7db0 and 012b7df8. It reserves combined capacity then repeatedly fetches and detaches the first item of the source and adds it to this list.
- 00c46e90  `?GetLength@C2DVector@@QBEMXZ`  
  one-source:CGridCornerAccumulator::AddGridCorners at 00c466f0. Keep the registered self. The constructors at 00c46550 and 00c46570 and both paths in 00c465f0 compute the length of a two-component vector as the key suffix.
- 00c46f20  `?ScaleGridVector@@YIPAUCGridVector@@PAU1@PBU1@M@Z`  
  one-source:CGridCornerAccumulator::AddGridCorners at 00c466f0. Retain the binder spelling at 00c46725. The caller passes a distinct destination in ECX, source in EDX and Step on the stack. The helper writes the two scaled coordinates and returns the destination.
