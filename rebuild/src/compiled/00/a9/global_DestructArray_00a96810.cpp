// DestructArray(CAnimatedBlock* blocks, unsigned long count) -- run the destructor of each of a primitive's `count` animated blocks in place (the block memory is not freed)
// Leaf: ??$DestructArray@VCAnimatedBlock@N3DPrimitive@@@@YIXPAVCAnimatedBlock@N3DPrimitive@@K@Z
// Retail: Fable.exe @ 0x00A96810, 47 bytes, plain `ret`: __fastcall (blocks ecx, count edx). Only call site
// 0x00A9024D in C3DPrimitive2::FreeData (landed 0x00A901E0, which declares it `DestroyAnimatedBlocks`), passing
// AnimatedBlocks (+0x4C) and AnimatedBlockCount (+0x48); FreeData then just nulls the pointer.
// The catalog's `_Destroy_range<allocator<pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > > >` is
// propagated: the body steps 0x30 bytes (sizeof CAnimatedBlock) and takes a count, not a last pointer.
// Types (Ego_r.pdb): CAnimatedBlock (48 bytes): BoneConstantsFixupOffset +0xC, VertexCount +0x10, BonesPerVertex +0x14,
//   PalettedFlag +0x16, GroupCount +0x17, Groups[18] +0x18, Data CIVCountedPointer<N3DPrimitive::CAnimatedBlock::
//   CDeviceIndependent> +0x2C (the first 12 bytes are unnamed in the PDB).
// Callees: the pointee's virtual destroy (vtable slot 1, `call [eax+4]`) once its reference count (+4) hits zero.
// Shape: the null-pointer guard then the `0 < count` entry test (unsigned: `test edx,edx ; jbe`); the element
// destructor is the implicit ~CAnimatedBlock = the CIVCountedPointer release (local copy, `dec [ecx+4] ; jne`, the
// member zeroed only when it was set); VC7.1 rewrites the index loop into a `dec edi ; jne` countdown over the Data
// member's address (`lea esi,[ecx+2Ch]`).
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CANIMATEDBLOCK_DATA
#define FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS
#include "engine/C3DPrimitive2.h"

template <class T> void __fastcall DestructArray(T* p, unsigned long n)
{
    if (p) {
        for (unsigned long i = 0; i < n; ++i)
            p[i].~T();
    }
}
template void __fastcall DestructArray(N3DPrimitive::CAnimatedBlock*, unsigned long);
