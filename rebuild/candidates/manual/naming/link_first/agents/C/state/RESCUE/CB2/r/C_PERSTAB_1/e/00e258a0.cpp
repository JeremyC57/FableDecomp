// CPersistTraits<EscortTraderManagerPhase>::TransferBinaryIn(CMemoryDataInputStream&, EscortTraderManagerPhase&) -- binary persist read of one 4-byte enum: inlined CDataInputStream::Read, ReadWithSrcChunkOverflow @ 0x00993CA0 when the chunk runs out
// Leaf: ?TransferBinaryIn@?$CPersistTraits@W4EscortTraderManagerPhase@CQR_EscortTrader_ManagerScript@NScript@@@@QAEXAAVCMemoryDataInputStream@@AAW4EscortTraderManagerPhase@CQR_EscortTrader_ManagerScript@NScript@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E258A0, oracle length 129 bytes, `ret 8` (traits `this` unused).
// Identity: the only call in Fable.exe is the binary-load arm of CPersistContext::Transfer<EscortTraderManagerPhase> 0x00E257C0; Ego_r.pdb and FableWin.pdb name
//   this exact symbol. The row had no name before (a free function with the address in its name).
// Retail bytes:  mov ecx,[esp+4] ; mov eax,[ecx+4] ; push esi ; lea esi,[eax+4] ; xor eax,eax ; jl R ; jg B ; test lo,lo ; jb R ; B: test eax,eax ; jg R ; jl F ; cmp lo,7FFFFFFFh ; ja R ; F: mov edx,[ecx+14h] ; cmp edx,4 ; jl S ; mov eax,[ecx+0Ch] ; push edi ; mov edi,[eax] ; add eax,4 ; mov [ecx+0Ch],eax ; mov eax,[esp+10h] ; add edx,-4 ; mov [ecx+4],esi ; mov [ecx+14h],edx ; mov [eax],edi ; pop edi ; pop esi ; ret 8 ; S: push 4 ; lea edx,[esp+0Ch] ; push edx ; call ReadWithSrcChunkOverflow ; R: mov ecx,[esp+8] ; mov eax,[esp+0Ch] ; mov [eax],ecx ; pop esi ; ret 8  (two more copies of R for the range-check exits)
// Body: the generic template body (the shape of engine/CPersistTraits.h FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY): a local filled by the
//   inline CDataInputStream::Read and copied to the output.
// Model: the landed row's own CMemoryDataInputStream method view, as the landed row 0x007AD7F0 has it (its inline range predicate gives retail's
//   exit-tail order; the shared header's Read orders the tails the other way), with the generic template body written as this T's member specialisation.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

class CDataInputStream { friend class CMemoryDataInputStream;
    void ReadWithSrcChunkOverflow(unsigned char* buffer, long size);   // 0x00993CA0 (private: Ego_r ?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z)
};
class CMemoryDataInputStream : public CDataInputStream { public:
    void* m_pVtable;                       // +0
    unsigned long m_position;              // +4
    long StreamSize;
    const unsigned char* m_pData;          // +0xC  current chunk read pointer
    long SourceChunkStreamPos;
    long m_remaining;                      // +0x14 bytes left in the current chunk
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 position) { return position >= 0 && position <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        __int64 newPosition = (__int64)(m_position + size);
        if (!IsValidPosition(newPosition))
            return;
        if (m_remaining >= size) {
            memcpy(buffer, m_pData, size);
            m_pData += size;
            m_remaining -= size;
            m_position += size;
        }
        else
            ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
};
#include "engine/CQR_EscortTrader_ManagerScript.h"

template <> void CPersistTraits<NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase>::TransferBinaryIn(CMemoryDataInputStream& stream, NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase& value)
{
    NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase number;
    stream.Read(&number, sizeof(number));
    value = number;
}
