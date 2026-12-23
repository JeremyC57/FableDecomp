#include "rebuild_abi.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
// Leaf: @FableDestVal_00a9c980@4

// _Dest_val<std::allocator<...>,...> @ 0x00a9c980
// Destructor forwarder: destroys the embedded member at +0x40, then
// tail-jumps to the base/next destructor with this in ecx. Shape:
//   push esi; mov esi,ecx; lea ecx,[esi+0x40]; call member_dtor;
//   mov ecx,esi; pop esi; jmp base_dtor.
class CChunkedFileSuperChunk {
public:
    virtual ~CChunkedFileSuperChunk();   // 0x00AA8490
};
struct FableDestHost_00a9c980 {
    char pad[0x40];
    CCharString m_40;   // +0x40
};


extern "C" void FABLE_FASTCALL FableDestVal_00a9c980(FableDestHost_00a9c980* self)
{
    self->m_40.~CCharString();
    ((CChunkedFileSuperChunk*)(self))->CChunkedFileSuperChunk::~CChunkedFileSuperChunk();
}
