#pragma optimize("s",on)
// CTCSmashableBarrier::Alloc(CThing& thing) -- the registry factory: a new CTCSmashableBarrier for `thing` (operator new(0x18) 0x00BFEA1A, null-checked, then
//   the constructor 0x004DB024), returned as its CTCBase
// Leaf: ?Alloc@CTCSmashableBarrier@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DC6FE, oracle length 29 bytes.
// Retail bytes:  push esi ; push 0x18 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCSmashableBarrier::CTCSmashableBarrier ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb and FableWin.pdb ?Alloc@CTCSmashableBarrier@@SIPAVCTCBase@@AAVCThing@@@Z (public static __fastcall); its only retail reference is
//   CTCBase::RegisterTCs 0x004EE23F, whose landed row already binds this spelling here (reloc_bindings.tsv). The constructor is
//   ??0CTCSmashableBarrier@@QAE@AAVCThing@@@Z (FableWin name set; Ego_r inlines it: one-source best guess, ruling r455c), 0x004DB024, landed in the same unit.
// Naming (NF456, r454b unit with 0x004DB024): re-authored on shared headers as the 0x004D393C pattern, same bytes (CTCBase is the
//   first base, so the upcast needs no adjustment); since C_TCHOMES_1 the class derives from engine/CTCSmashableBase.h, which has all 0x18 bytes. Was the generated free function CTCSmashableBarrier_Alloc(void*) returning CTCSmashableBarrier*, calling the
//   constructor as (void*).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCSmashableBase.h"

class CTCSmashableBarrier : public CTCSmashableBase {        // Fable.exe RTTI; the base declares GetInterfaceType 0x004DB03C
public:
    CTCSmashableBarrier(CThing& thing);                     // 0x004DB024
    static CTCBase* __fastcall Alloc(CThing& thing);
    virtual CCharString GetClassTypeName() const;
};

CTCBase* __fastcall CTCSmashableBarrier::Alloc(CThing& thing)
{
    return new CTCSmashableBarrier(thing);
}
