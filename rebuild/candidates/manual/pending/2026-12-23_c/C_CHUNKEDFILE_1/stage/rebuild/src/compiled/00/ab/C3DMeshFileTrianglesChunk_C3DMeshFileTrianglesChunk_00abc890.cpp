// C3DMeshFileTrianglesChunk::~C3DMeshFileTrianglesChunk() -- store the own vtable, free TriangleList's element block (the STLport vector destructor inline: trivial elements, then `if (_M_start) free(_M_start)`), then the CChunkedFileSuperChunk destructor as a tail jump
// Leaf: ??1C3DMeshFileTrianglesChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABC890, 33 bytes (+ int3 padding to 48), thiscall, tail `jmp` to the base destructor.
// Identity (proven): C3DMeshFileTrianglesChunk::~C3DMeshFileTrianglesChunk() (Ego_r.pdb / FableWin.pdb ??1C3DMeshFileTrianglesChunk@@UAE@XZ); evidence: it stores the C3DMeshFileTrianglesChunk vtable 0x0129ED34 first (RTTI .?AVC3DMeshFileTrianglesChunk@@; bases CChunkedFileSuperChunk <- CChunkedFileChunk <- CBaseClassNonCopyable <- CBaseClass) and tail-jumps to the parent's destructor
// Label: the manifest's "OnDie" is propagated across byte-identical bodies (family J023: six destructors of a class
//   that adds one STLport vector of trivially destroyed elements; one retail address is one class's destructor, named
//   from the vtable it stores first).
// Callees: free 0x00BFEA14, CChunkedFileSuperChunk::~CChunkedFileSuperChunk() 0x00AA8490 (catalog-bound ??1CChunkedFileSuperChunk@@UAE@XZ (Ego_r.pdb; QAE / OnDie stand-ins also)).
// Option S thin row: the unit 0x00ABC860 defines this function in retail's source order; it is included below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileTrianglesChunk_C3DMeshFileTrianglesChunk_00abc860.cpp"
