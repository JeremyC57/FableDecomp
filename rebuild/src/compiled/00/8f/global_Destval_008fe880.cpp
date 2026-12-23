#include "rebuild_abi.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
// Leaf: @FableDestVal_008fe880@4

// _Dest_val<std::allocator<...>,...> @ 0x008fe880
// Destructor forwarder: destroys the embedded member at +0x24, then
// tail-jumps to the base/next destructor with this in ecx. Shape:
//   push esi; mov esi,ecx; lea ecx,[esi+0x24]; call member_dtor;
//   mov ecx,esi; pop esi; jmp base_dtor.
class CAIStateGroupBase {
public:
    virtual ~CAIStateGroupBase();   // 0x008FD288
};
struct FableDestHost_008fe880 {
    char pad[0x24];
    CCharString m_24;   // +0x24
};


extern "C" void FABLE_FASTCALL FableDestVal_008fe880(FableDestHost_008fe880* self)
{
    self->m_24.~CCharString();
    ((CAIStateGroupBase*)(self))->CAIStateGroupBase::~CAIStateGroupBase();
}
