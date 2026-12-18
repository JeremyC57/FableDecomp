# CXD_C8_DefaultAllocator_1

Base: 0ab6acb68b85a525c01acd98462766f60b37aa34

Seven decisions covering four standin and three split_unknown records. Pending check passed against 817 ledger lines and the kit reservation check passed. The 12-row binder scan identifies 01224b40 as P2:E:008. The related destructor callers 0122adf0 and 00c16730 are P2:E:013 and parked D4 respectively. No staged source, header claims, builds or measured moves.

## Interface and slots

The retail locator at 0135774c, referenced by 0129d260, points to 013975f4. Its RTTI spelling .?AVCAllocator@LHA@@ establishes the class for 0129d264. The table has scalar deleting destructor 00a3e290 and two 00bfea08 pure calls. FableWin 70c79 with fields 70c78 and Ego_r 62d4d with fields 62d4c agree on ~CAllocator, Malloc and Free at offsets 0, 4 and 8. The first pure signature is void* Malloc(unsigned int), with FableWin 70c6e and Ego_r 62d42. The second is void Free(void*), with 70c6f and 62d43. The class at the three-slot fallback table 012b2ab8 uses both typed CRT overrides and the same base destructor via 00c16730. CDefaultAllocator retains the descriptive owner of 00c166f0 without its address suffix. No PDB or RTTI name found for that concrete class. Insufficient naming evidence for a proven concrete name.

## Lifetime and callers

01224b40 invokes 00c166f0 on 0143bb34 and registers 0122adf0. The stores in AudioStorage select this singleton on a null input for general, physical and temporary allocation. Both general pool helpers load 0139c960, forward ECX to a virtual call, and agree with the typed HandlePool callers at 00c28240 and 00c27e60. Preserve those source signatures. The public size argument at PoolAlloc is unsigned long and its virtual dispatch takes unsigned int.

Resolve the two P2 rows and D4 wrapper before integrating. Keep CXD_D8_SharedT_1's disposition on 00c16620. The two table restore sites are clear, but its destructor self has 175 homes. Coordinate the current agree_std 00a3e290 owner and both 0129d264 binders before a class-first table change. The RTTI and PDB evidence applies to the interface. The derived table and all emitted slots require a separate proof with the final source. Refresh the tracker and repeat pending and reservation checks first.

## Additional address references

- 00c16670  `?PoolAlloc@@YIPAXK@Z`  
  one-source:00c28240 PKCHandleBasedMemoryPool::Initialise. Loads the general allocator at 0139c960 and returns slot 1 Malloc on the size in ECX. The typed caller passes poolSize plus 16 and keeps UnalignedBuffer.
- 00c16680  `?PoolFree@@YIXPAX@Z`  
  one-source:00c27e60 PKCHandleBasedMemoryPool::ReleaseBuffer. Loads 0139c960 and dispatches slot 2 Free on the block in ECX. The typed caller supplies UnalignedBuffer.
- 00c16700  `?Malloc@CDefaultAllocator@@UAEPAXI@Z`  
  one-source:012b2ab8 slot 1 and LHA::CAllocator FableWin 70c78. Calls imported malloc through 01440158 and returns the result. Slot 1 has unsigned int argument 0075 and void pointer result 0403 in both PDBs.
- 00c16720  `?Free@CDefaultAllocator@@UAEXPAX@Z`  
  one-source:012b2ab8 slot 2 and LHA::CAllocator FableWin 70c78. Calls imported free through 01440154. The second pure method has void pointer argument 0403 and void result 0003 in both PDBs.
