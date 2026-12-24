// _global::GFSerialiseVectorBinaryIn<ETutorialCategory>(CMemoryDataInputStream& stream, std::vector<ETutorialCategory>& out) -- read the element count (inline checked 4-byte read), resize the vector with zeros, then read every element through CPersistTraits
// Leaf: ??$GFSerialiseVectorBinaryIn@W4ETutorialCategory@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00412D20, 140 bytes (+4 int3 pad). Callees:
// CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (count slow path),
// vector<ETutorialCategory>::resize(n, const T&) 0x00412A50, CPersistTraits<ETutorialCategory>::TransferBinaryIn
// 0x0040FEF0 (manifest label CPersistTraits<float>; the bodies are interchangeable 4-byte copies).
//
// Retail bytes:  push ecx ; push ebx ; push ebp ; push esi ; mov esi,ecx ; mov eax,[esi+4] ; push edi ;
//   lea ecx,[eax+4] ; xor edi,edi ; xor eax,eax ; <__int64 range check of position+4: jl/jg/jb ...
//   cmp ecx,0x7fffffff ; ja> ; mov edx,[esi+0x14] ; cmp edx,4 ; jl S ; <fast read: ebx = *chunkBase,
//   chunkBase += 4, chunkLength -= 4, position = position+4> ; jmp C ; S: push 4 ; lea eax,[slot] ;
//   push eax ; call ReadWithSrcChunkOverflow ; F: mov ebx,[slot] ; C: lea ecx,[slot] ; push ecx ;
//   push ebx ; mov ecx,ebp ; mov [slot],edi ; call resize ; cmp ebx,edi ; jle X ;
//   L: mov edx,[ebp] ; lea eax,[edx+edi*4] ; push eax ; push esi ; lea ecx,[slot] ;
//   call TransferBinaryIn ; inc edi ; cmp edi,ebx ; jl L ; X: ... ret
// Identity: FableWin.pdb `??$GFSerialiseVectorBinaryIn@W4ETutorialCategory@@@@YIXAAVCMemoryDataInputStream@@...`. Its only caller is
// the CPersistContext::TransferVector body at 0x00412E80, which binds that name, and its two callees carry the same element.
// __fastcall (stream ecx,
// vector edx). One frame word serves three lifetimes: the inline count read's block-scoped value
// (the landed 0x006194A0 ReadCount helper), the resize(n) default temporary `T()` (stored 0 from the
// zero edi), and the block-scoped traits object whose `this` is the same word.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // 0x00412A50 is called out of line
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"

enum ETutorialCategory { };
template <class T> struct CPersistTraits {
    void TransferBinaryIn(CMemoryDataInputStream& stream, T& out);   // 0x0040FEF0
};

FABLE_FORCEINLINE void ReadCount(CMemoryDataInputStream& stream, long* out)
{
    long value;
    stream.Read(&value, sizeof(value));
    *out = value;
}

template <class T>
void __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, std::vector<T>& out)
{
    long count;
    ReadCount(stream, &count);
    out.resize(count);
    {
        CPersistTraits<T> traits;
        for (long i = 0; i < count; ++i)
            traits.TransferBinaryIn(stream, out[i]);
    }
}
template void __fastcall GFSerialiseVectorBinaryIn<ETutorialCategory>(CMemoryDataInputStream& stream, std::vector<ETutorialCategory>& out);
