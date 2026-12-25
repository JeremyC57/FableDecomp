// public: virtual void * __thiscall CCreatureAction_ShowLove::`scalar deleting dtor'(unsigned int)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084B460.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
#pragma optimize("", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCreatureActionBase { public:
    virtual ~CCreatureActionBase();
};
class CCreatureAction_ShowLove : public CCreatureActionBase { public:
    unsigned char _pad04[0xa4];
    CBaseIntelligentPointer PTarget;     // +0xa8
    CCreatureAction_ShowLove() { }
};

// The new-expression emits the class table, and with it the compiler's scalar deleting destructor.
namespace {
void* MakeOne() { return new CCreatureAction_ShowLove; }
}
