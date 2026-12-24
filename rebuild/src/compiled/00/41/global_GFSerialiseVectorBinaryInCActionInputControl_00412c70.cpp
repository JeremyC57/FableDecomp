// _global::GFSerialiseVectorBinaryIn<CActionInputControl>(CMemoryDataInputStream& stream, std::vector<CActionInputControl>& out) -- read the element count (inline checked 4-byte read), resize with default bindings, then TransferBinaryIn every element
// Leaf: ??$GFSerialiseVectorBinaryIn@VCActionInputControl@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCActionInputControl@@V?$allocator@VCActionInputControl@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00412C70, 171 bytes (+5 int3 pad). Callees:
// CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (count slow path), vector<CActionInputControl>::
// resize(n, const T&) 0x004129F0 (manifest label vector<CBrainBehaviour>::resize, propagated),
// CActionInputControl::TransferBinaryIn 0x00410120.
//
// Retail bytes:  sub esp,0x20 ; push ebx ; push ebp ; push esi ; mov esi,ecx ; mov eax,[esi+4] ;
//   push edi ; lea ecx,[eax+4] ; xor edi,edi ; xor eax,eax ; <__int64 range check> ;
//   <fast read into ebx | ReadWithSrcChunkOverflow(&count, 4)> ; lea ecx,[temp] ; push ecx ;
//   push ebx ; mov ecx,ebp ; <temp = CActionInputControl(): five `mov [..],edi`, two float zero
//   immediates> ; call resize ; cmp ebx,edi ; jle X ; L: mov ecx,[ebp] ; push esi ; add ecx,edi ;
//   call TransferBinaryIn ; add edi,0x1c ; dec ebx ; jne L ; X: ... add esp,0x20 ; ret
// Identity: FableWin.pdb `??$GFSerialiseVectorBinaryIn@VCActionInputControl@@@@YIXAAVCMemoryDataInputStream@@...`;
// the manifest's <CBrainUpdateZone> is propagated: the element is 28 bytes (edi += 0x1C), its
// TransferBinaryIn is CActionInputControl's 0x00410120, and the only caller is the
// CPersistContext::TransferVector<CActionInputControl> body at 0x00412DB0 whose binary-out arm calls
// GFSerialiseVectorBinaryOut<CActionInputControl> 0x0040FCA0. CPersistTraits<T>::TransferBinaryIn
// forwards to the element's own member (inline, so the block-scoped traits object vanishes); the
// default binding is the zeroing user constructor (Ego_r.pdb layout: five enum longs, C2DVector +0x14).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // 0x004129F0 is called out of line
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/C2DVector.h"
class CActionInputControl {
public:
    long GameAction;
    long ControllerType;
    long KeyboardKey;
    long XboxButton;
    long MouseButton;
    C2DVector ControlDirection;
    CActionInputControl() : GameAction(0), ControllerType(0), KeyboardKey(0), XboxButton(0), MouseButton(0), ControlDirection(0.0f, 0.0f) { }
    void TransferBinaryIn(CMemoryDataInputStream& stream);   // 0x00410120 (Ego_r + FableWin ?TransferBinaryIn@CActionInputControl@@QAEXAAVCMemoryDataInputStream@@@Z)
};

template <class T> struct CPersistTraits {
    void TransferBinaryIn(CMemoryDataInputStream& stream, T* out) const { out->TransferBinaryIn(stream); }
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
            traits.TransferBinaryIn(stream, &out[i]);
    }
}
template void __fastcall GFSerialiseVectorBinaryIn<CActionInputControl>(CMemoryDataInputStream& stream, std::vector<CActionInputControl>& out);
