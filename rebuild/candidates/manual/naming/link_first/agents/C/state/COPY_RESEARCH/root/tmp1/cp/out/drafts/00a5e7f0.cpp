// _global::UninitCopy_CStreamInfo_00a5e7f0(const CStreamInfo* first, const CStreamInfo* last, CStreamInfo* result, const __false_type&) -- STLport __uninitialized_copy<CVertexShaderInput::CStreamInfo*>: placement copy-construct stream infos (index, then the vertex stream format with its element array), return the advanced result
// Leaf: UninitCopy_CStreamInfo_00a5e7f0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5E7F0, length 61 bytes, `ret 8`.
// Callers: 0x00A5E8CC (the landed SGI `__copy` neighbour 0x00A5E830, catalog `_Copy_impl<CTCSkeletalMorph::CSkeletalMorph*>`,
//   whose 0x14-byte element is the same long + polymorphic vector holder) and 0x00A5EA30 / 0x00A5EB02 (vector assign
//   0x00A5E9C0).
// Callees: CArray<CVertexStreamFormat::CDataElement>::CArray(const CArray&) @ 0x00A5E0A0.
// Identity: the catalog label `_Uninit_copy<_Vector_const_iterator<..unsigned int..>, ...>` is propagated. Vtable
//   0x0129D578 is CVertexStreamFormat (rtti-vtables.tsv, slot 0 = deleting dtor 0x00A5E670). Layout as the landed
//   caller: CStreamInfo (20 bytes) = StreamIndex +0, StreamFormat +4; CVertexStreamFormat (16) = vptr +0, DataElements
//   (12-byte retail CArray) +4. Byte twin of 0x00AB4450 (the same instance in the vertex-shader TU).
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)`, `__fastcall` (first in ecx -> edi,
//   last in edx -> ebx, result + the tag reference on the stack, result -> esi). The inline copy constructors store the
//   index, the derived vtable (the CBaseClass vtable store is dead), then call the array's out-of-line copy
//   constructor on `this+8`; placement-new null test on the destination. The named `cur = result` copy makes VC7.1 load
//   result into esi before the empty-range test and return it from one shared epilogue (GOTCHAS 009f6c00); looping on
//   `result` itself gives a second epilogue that reloads the argument.
#include "fable_compiler.h"

struct __false_type { __false_type() { } };     // STLport empty tag; passed by const reference (one stack slot)

#include "engine/CVertexStreamFormat.h"                 // vtable 0x0129D578; DataElements CArray<CDataElement> +0x04

// The array's copy constructor 0x00A5E0A0 is called out of line in retail: declared only.
namespace std { template<> vector<CVertexStreamFormat::CDataElement>::vector(const vector<CVertexStreamFormat::CDataElement>&); }

struct CStreamInfo {                            // CVertexShaderInput::CStreamInfo, 20 bytes
    unsigned int        StreamIndex;            // +0x00
    CVertexStreamFormat StreamFormat;           // +0x04
    FABLE_FORCEINLINE CStreamInfo(const CStreamInfo& o) : StreamIndex(o.StreamIndex), StreamFormat(o.StreamFormat) { }
};

CStreamInfo* __fastcall UninitCopy_CStreamInfo_00a5e7f0(const CStreamInfo* first, const CStreamInfo* last, CStreamInfo* result, const __false_type&)
{
    CStreamInfo* cur = result;
    for (; first != last; ++first, ++cur)
        new (cur) CStreamInfo(*first);
    return cur;
}