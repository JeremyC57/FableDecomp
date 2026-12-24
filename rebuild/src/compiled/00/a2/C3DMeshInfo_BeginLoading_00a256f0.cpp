// C3DMeshInfo::BeginLoading(unsigned long, bool, bool) -- touch an already-loaded LOD, or create the mesh data and start the asynchronous read of the requested LOD's bytes
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A256F0, length 640 bytes (`ret 0Ch`; the second argument is unused).
// Callees: CResource::ListRemove @ 0x009FBFB0 / ListInsert @ 0x009FBF90 (the inline Touch), operator new @ 0x00BFEA1A,
//          CResource::CResource @ 0x009FBEC0, CBankFileAsync::GetAsyncEntry @ 0x009D58D0, CBankFileAsyncEntry::
//          BeginReadDataAutoAlloc @ 0x009D6100, CResourceBank::AddToLoadingQueue @ 0x009FC3D0, C3DMesh2::Sizeof @ 0x00A893C0,
//          CBankFileAsyncData::Sizeof @ 0x009D5620, CResource::SetResourceSize @ 0x009FBF20, operator delete @ 0x00BFE9BC.
// Shape: the LOD is clamped to 3 and walked down to one with data; a loaded LOD is only touched (the landed resource-list
// move-to-tail, 0x00A42FC0). Otherwise: the mesh data is created on first use (inline CMeshData ctor:
// four empty LOD pointers and the stats pointer) and numbered from the global mesh counter; the bank entry is opened,
// the offset summed over the lower LODs, a new C3DMeshLODInfo stored in the LOD slot (a reference local), its file read
// started (priority 4 when urgent), the resource added to the bank's list and its size recorded -- the landed
// CPhysicsMeshInfo::BeginLoading 0x00A25BD0 family.
// Layout: C3DMeshInfo Bank +4, Index +8, MeshData +0xc, LODDataSizes[4] +0x50 (engine/C3DMeshInfo.h with its CMeshData; engine/C3DMeshLODInfo.h,
// whose inline constructor is kept at 0x00A24430).
// Leaf: ?BeginLoading@C3DMeshInfo@@QBEXK_N0@Z
// NF79 (round 7, q10974): the member is const in both PDBs (Ego_r.pdb 0x00B618A0 + FableWin.pdb 0x0313D800 ?BeginLoading@C3DMeshInfo@@QBEXK_N0@Z;
//   engine/C3DMeshInfo.h ISLOADED declares it so for 0x00A256F0; Ego_r donor order IsLoaded 0x00B60090 / BeginLoading 0x00B618A0 / GetMesh
//   0x00B62470 = retail 0x00A23E40 / 0x00A256F0 / 0x00A25E70; the landed caller 0x00A25E70 already binds the const spelling). Was ?BeginLoading@C3DMeshInfo@@QAEXK_N0@Z.
// Unit: the function stands in the file of the constructor 0x00A24430, which is included below (no code of its own).
#include "../src/compiled/00/a2/C3DMeshLODInfo_C3DMeshLODInfo_00a24430.cpp"
