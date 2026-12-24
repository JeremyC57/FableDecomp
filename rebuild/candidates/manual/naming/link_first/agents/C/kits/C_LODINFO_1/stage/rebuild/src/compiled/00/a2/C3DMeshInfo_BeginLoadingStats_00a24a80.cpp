// C3DMeshInfo::BeginLoadingStats(bool) -- create the mesh data if needed and, unless a LOD is already loaded, start the asynchronous read of the stats block that follows the LODs
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A24A80, length 592 bytes (`ret 4`; the flag is unused).
// Callees: operator new @ 0x00BFEA1A, CResource::CResource @ 0x009FBEC0, CBankFileAsync::GetAsyncEntry @ 0x009D58D0,
//          CBankFile::GetEntryDataSize @ 0x009CC240, CBankFileAsyncEntry::BeginReadDataAutoAlloc @ 0x009D6100,
//          CResourceBank::AddToLoadingQueue @ 0x009FC3D0, C3DMesh2::Sizeof @ 0x00A893C0, CBankFileAsyncData::Sizeof @ 0x009D5620,
//          CResource::SetResourceSize @ 0x009FBF20, operator delete @ 0x00BFE9BC.
// Shape: the sibling of BeginLoading 0x00A256F0. New mesh data is numbered from the global counter; existing mesh data
// with any loaded LOD (the inline first-loaded-LOD search, -1 when none) needs nothing. The stats block is the entry's
// bytes after every present LOD: offset = the LOD sizes summed, size = entry size minus them; a C3DMeshLODInfo with
// LOD index 4 goes into MeshStats, its read is started at the normal priority, then the bank add and the size record.
// Layout: the shared classes C3DMeshInfo (CMeshData: MeshStats +0x18, MeshID +0x1c), C3DMeshLODInfo and CMeshDataBank (AllocateMeshID, inline).
// Loop/order: both LOD walks test the inline HasLOD(i) predicate (the landed GetMeshStats 0x00A25530 idiom keeps them
//   unrotated); `offset = 0` is declared before the size call (retail zeroes edi first); the counted-pointer copy reads
//   Info before Object.
// Leaf: ?BeginLoadingStats@C3DMeshInfo@@QBEX_N@Z
// Unit: the function stands in the file of the constructor 0x00A24430, which is included below (no code of its own).
#include "../src/compiled/00/a2/C3DMeshLODInfo_C3DMeshLODInfo_00a24430.cpp"
