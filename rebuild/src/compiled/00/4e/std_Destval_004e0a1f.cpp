#include "rebuild_abi.h"
// Leaf: @FableDestVal_004e0a1f@4

// std::_Dest_val<...> @ 0x004e0a1f
// push esi; mov esi,ecx; lea ecx,[esi+0x08]; call inner;
// mov ecx,esi; pop esi; jmp outer  (esi-saved, tail-jmp forwarder)
// C32X (h12 caller respell): the tail call goes to ~CInitBaseClass 0x0099A410 (Ego_r.pdb + FableWin.pdb ??1CInitBaseClass@@UAE@XZ,
// shared engine/CInitBaseClass.h), called directly (qualified), not the stand-in FableDestVal_004e0a1f_t::outer.
#include "engine/CInitBaseClass.h"
struct FableDestVal_004e0a1f_t : CInitBaseClass
{
    void FABLE_FASTCALL inner();
};

extern "C" void FABLE_FASTCALL FableDestVal_004e0a1f(FableDestVal_004e0a1f_t* self)
{
    FableDestVal_004e0a1f_t* inner_this =
        (FableDestVal_004e0a1f_t*)((char*)self + 0x8);
    inner_this->inner();
    self->CInitBaseClass::~CInitBaseClass();
}