#include "rebuild_abi.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
// Leaf: @FableDestVal_00cd27b4@4

// _Dest_val<std::allocator<...>,...> @ 0x00cd27b4
// Destructor forwarder: destroys the embedded member at +0x4, then
// tail-jumps to the base/next destructor with this in ecx. Shape:
//   push esi; mov esi,ecx; lea ecx,[esi+0x4]; call member_dtor;
//   mov ecx,esi; pop esi; jmp base_dtor.
class CScriptGameResourceObjectScriptedThingBase {
public:
    virtual ~CScriptGameResourceObjectScriptedThingBase();   // 0x007E74D0
};
struct FableDestHost_00cd27b4 {
    CCharString m_0;   // +0x0
    CScriptGameResourceObjectScriptedThingBase m_4;   // +0x4
};


extern "C" void FABLE_FASTCALL FableDestVal_00cd27b4(FableDestHost_00cd27b4* self)
{
    self->m_4.CScriptGameResourceObjectScriptedThingBase::~CScriptGameResourceObjectScriptedThingBase();
    self->m_0.~CCharString();
}
