// C3DMeshFileVerticesChunk::~C3DMeshFileVerticesChunk() -- store the own vtable, free VertexList's element block (the STLport vector destructor inline: trivial elements, then `if (_M_start) free(_M_start)`), then the CChunkedFileChunk destructor as a tail jump
// Leaf: ??1C3DMeshFileVerticesChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABC7B0, 33 bytes (+ int3 padding to 48), thiscall, tail `jmp` to the base destructor.
// Identity (proven): C3DMeshFileVerticesChunk::~C3DMeshFileVerticesChunk() (Ego_r.pdb / FableWin.pdb ??1C3DMeshFileVerticesChunk@@UAE@XZ); evidence: it stores the C3DMeshFileVerticesChunk vtable 0x0129ECF8 first (RTTI .?AVC3DMeshFileVerticesChunk@@; bases CChunkedFileChunk <- CBaseClassNonCopyable <- CBaseClass) and tail-jumps to the parent's destructor
// Label: the manifest's "OnDie" is propagated across byte-identical bodies (family J023: six destructors of a class
//   that adds one STLport vector of trivially destroyed elements; one retail address is one class's destructor, named
//   from the vtable it stores first).
// Callees: free 0x00BFEA14, CChunkedFileChunk::~CChunkedFileChunk() 0x00AA75C0 (catalog-bound ??1CChunkedFileChunk@@UAE@XZ (Ego_r.pdb; a QAE stand-in also)).
// Option S thin row: the unit 0x00ABC780 defines this function in retail's source order; it is included below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileVerticesChunk_C3DMeshFileVerticesChunk_00abc780.cpp"
