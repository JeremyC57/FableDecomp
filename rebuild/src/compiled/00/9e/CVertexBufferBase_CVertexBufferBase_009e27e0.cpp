// CVertexBufferBase::CVertexBufferBase() -- CBaseClassNonCopyable(), no D3D buffer, zero length/type/stride, own vtable, identity compression params (scale 1, bias 0)
// Leaf: ??0CVertexBufferBase@@IAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E27E0, length 61 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0 (manifest label "CBase").
// Vtable 0x0129BA08 = CVertexBufferBase (rtti-vtables.tsv); the manifest's "CCompressedMemory
// DataInputStream" label is propagated. Layout = Ego_r.pdb CVertexBufferBase (52 bytes):
// PVertexBuffer +4, Length +8, Type +0xc, Stride +0x10 (uchar), CompressionParams +0x14
// (CVertexCompressionParams: PosScale XYZW +0x14..+0x20, PosBias XYZW +0x24..+0x30). The four
// init-list scalars are stored before the vtable; the params member has an inline constructor
// (bias zeroes share the zero register, scales are the 1.0f immediate loaded once), so its stores
// sink below the vtable store.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
#define FABLE_RETAIL_CVERTEXBUFFERBASE_CTOR_FULL
#include "engine/CVertexBufferBase.h"

// The constructor is a protected member of an abstract class, with its body in the class. A derived class without a table of its own makes the compiler write it out of line.
#pragma inline_depth(0)
class __declspec(novtable) CVertexBufferBaseScaffold : public CVertexBufferBase { public: CVertexBufferBaseScaffold(); };   // Fidelity: scaffolding, not retail
CVertexBufferBaseScaffold::CVertexBufferBaseScaffold() { }   // Fidelity: scaffolding, not retail; the use of the constructor
#pragma inline_depth()
