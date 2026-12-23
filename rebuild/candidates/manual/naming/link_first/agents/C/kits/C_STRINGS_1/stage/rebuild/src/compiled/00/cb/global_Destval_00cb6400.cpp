#include "rebuild_abi.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
// Leaf: @FableDestVal_00cb6400@4

// _Dest_val<std::allocator<...>,...> @ 0x00cb6400
// Destructor forwarder: destroys the embedded member at +0xc, then
// tail-jumps to the base/next destructor with this in ecx. Shape:
//   push esi; mov esi,ecx; lea ecx,[esi+0xc]; call member_dtor;
//   mov ecx,esi; pop esi; jmp base_dtor.
struct FableDestHost_00cb6400 {
    CCharString m_0;   // +0x0
    char pad_4[0x8];
    CCharString m_c;   // +0xc
};


extern "C" void FABLE_FASTCALL FableDestVal_00cb6400(FableDestHost_00cb6400* self)
{
    self->m_c.~CCharString();
    self->m_0.~CCharString();
}
