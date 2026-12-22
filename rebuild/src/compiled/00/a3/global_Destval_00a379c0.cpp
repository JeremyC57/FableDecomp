#include "rebuild_abi.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_containers.h"
// Leaf: @FableDestVal_00a379c0@4

// _Dest_val<std::allocator<...>,...> @ 0x00a379c0
// Destructor forwarder: destroys the embedded member at +0x10, then
// tail-jumps to the base/next destructor with this in ecx. Shape:
//   push esi; mov esi,ecx; lea ecx,[esi+0x10]; call member_dtor;
//   mov ecx,esi; pop esi; jmp base_dtor.
class CClass;
typedef std::_List_base<CClass*, std::allocator<CClass*> > CClassListBase;   // ~_List_base 0x00A376A0
struct FableDestHost_00a379c0;


extern "C" void FABLE_FASTCALL FableDestVal_00a379c0(FableDestHost_00a379c0* self)
{
    ((CCharString*)((char*)self + 0x10))->~CCharString();
    ((CClassListBase*)self)->~CClassListBase();
}