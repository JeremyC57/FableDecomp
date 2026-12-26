// CACompressor::CACompressor(long) -- construct a compressor that owns a zero-filled workspace of the given size
// Leaf: ??0CACompressor@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3AEA0, length 68 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (vtable 0x01231710), std::vector<unsigned char>::resize(n,
// const value&) @ 0x00486189. Vtable 0x0129B424 = CACompressor (RTTI); Ego_r.pdb ??0CACompressor@@QAE@J@Z.
// Identity: the manifest label CPreallocTexturePool::CPreallocTexturePool is propagated.
// Layout (Ego_r.pdb): Workspace +4, WorkspaceSize +8, CompressionOn +0xc (not touched), OwnWorkspace +0x10.
// The engine header CACompressor.h flattens the vptr into a plain member and the vector into opaque PDB bytes,
// so the constructor (base call, vtable, member constructor) is modelled locally on the same offsets.
// Shape: the vector's inline constructor zeroes its three words through edi; the `0` fill value is a byte
// temporary in the `push ecx` frame slot (`mov [esp+0Fh],al`); Workspace = the vector's first pointer and
// WorkspaceSize stored after the resize.
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CACompressor.h"

namespace {
// Scaffolding, not retail: with one expanded use VC7.1 expands the destructor in the deleting destructor 0x009C6F40 of the class table too, as Fable.exe has it.
void KillOne(CACompressor* compressor) { compressor->CACompressor::~CACompressor(); }
}

CACompressor::CACompressor(long workspace_size)
{
    OwnWorkspace.resize(workspace_size, 0);
    Workspace = OwnWorkspace.begin();
    WorkspaceSize = workspace_size;
}
