#include "rebuild_abi.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
// Leaf: @FableDestVal_00a9c910@4

// _Dest_val<std::allocator<...>,...> @ 0x00a9c910
// Destructor forwarder: destroys the embedded member at +0x6c, then
// tail-jumps to the base/next destructor with this in ecx. Shape:
//   push esi; mov esi,ecx; lea ecx,[esi+0x6c]; call member_dtor;
//   mov ecx,esi; pop esi; jmp base_dtor.
class CChunkedFileSuperChunk {
public:
    virtual ~CChunkedFileSuperChunk();   // 0x00AA8490
};
struct FableDestHost_00a9c910 {
    char pad[0x6c];
    CCharString m_6c;   // +0x6c
};


extern "C" void FABLE_FASTCALL FableDestVal_00a9c910(FableDestHost_00a9c910* self)
{
    self->m_6c.~CCharString();
    ((CChunkedFileSuperChunk*)(self))->CChunkedFileSuperChunk::~CChunkedFileSuperChunk();
}
