// C3DMeshFileGroupChunk::~C3DMeshFileGroupChunk() -- store the own vtable, free VertexList's element block (the STLport vector destructor inline: trivial elements, then `if (_M_start) free(_M_start)`), then the CChunkedFileSuperChunk destructor as a tail jump
// Leaf: ??1C3DMeshFileGroupChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABC680, 33 bytes (+ int3 padding to 48), thiscall, tail `jmp` to the base destructor.
// Identity (proven): C3DMeshFileGroupChunk::~C3DMeshFileGroupChunk() (Ego_r.pdb / FableWin.pdb ??1C3DMeshFileGroupChunk@@UAE@XZ); evidence: it stores the C3DMeshFileGroupChunk vtable 0x0129ECB8 first (RTTI .?AVC3DMeshFileGroupChunk@@; bases CChunkedFileSuperChunk <- CChunkedFileChunk <- CBaseClassNonCopyable <- CBaseClass) and tail-jumps to the parent's destructor
// Label: the manifest's "OnDie" is propagated across byte-identical bodies (family J023: six destructors of a class
//   that adds one STLport vector of trivially destroyed elements; one retail address is one class's destructor, named
//   from the vtable it stores first).
// Callees: free 0x00BFEA14, CChunkedFileSuperChunk::~CChunkedFileSuperChunk() 0x00AA8490 (catalog-bound ??1CChunkedFileSuperChunk@@UAE@XZ (Ego_r.pdb; QAE / OnDie stand-ins also)).
// Option S thin row: the unit 0x00ABC650 defines this function in retail's source order; it is included below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileGroupChunk_C3DMeshFileGroupChunk_00abc650.cpp"
