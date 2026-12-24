// Leaf: ?OnSetInLimbo@CTCThingOwner@@UAEX_N@Z
// CTCThingOwner::OnSetInLimbo(bool) -- vtable slot 16 (0x012412A4): forwards the in-limbo flag to every owned object, std::for_each over the object list with a CSetThingInLimbo functor
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071B2A0, length 35 bytes.
// Callees: std::for_each<list iterator, CSetThingInLimbo> @ 0x0071B690, whose functor calls CThing::SetInLimbo 0x004C8CF0 (__fastcall: hidden functor result in ecx,
// first/last/functor on the stack, `ret 0Ch`).
// Shape: VC evaluates the arguments right to left: the 1-byte functor (a user constructor, no copy constructor) is
// built in the dead argument slot and pushed as a dword, then end() and begin() are 4-byte iterator classes with a
// user copy constructor, so each is built in its reserved argument slot (`push ecx ; mov eax,esp ; mov [eax],edx`).
// The functor returned by for_each (non-POD -> hidden pointer) is dropped; its temporary reuses the argument slot
// (`lea ecx,[esp+10h]`). The retail list is the one-pointer VC6-era Dinkumware list (landed ctor 0x004DDAED).
class CThing;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

class CSetThingInLimbo { public:
    bool m_inLimbo;
    CSetThingInLimbo(bool in_limbo) : m_inLimbo(in_limbo) { }
};

struct CThingComponent {
    virtual void v00();
    unsigned char _pad_0x04[0x8];           // +0x04 .. +0x0B
};

class CTCThingOwner : public CThingComponent { public:
    std::list<CIntelligentPointer<CThing> > ObjectList;                  // +0x0C
    bool CallOnDie;                         // +0x10
    virtual void OnSetInLimbo(bool in_limbo);
};

void CTCThingOwner::OnSetInLimbo(bool in_limbo)
{
    std::for_each(ObjectList.begin(), ObjectList.end(), CSetThingInLimbo(in_limbo));
}
