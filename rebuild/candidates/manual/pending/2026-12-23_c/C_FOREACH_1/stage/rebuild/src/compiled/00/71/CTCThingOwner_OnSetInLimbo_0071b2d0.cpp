// CTCThingOwner::SetAsDrawable(bool) -- forwards the drawable flag to every owned object: std::for_each over the object list with a functor
// Leaf: ?SetAsDrawable@CTCThingOwner@@QAEX_N@Z
// Name fix (NF382): was the virtual OnSetInLimbo. The only retail caller CThing::SetAsDrawable 0x004C8E50 calls
//   CTCThingOwner::SetAsDrawable in FableWin and Ego_r (thing.obj); this address is in no vtable, while OnSetInLimbo is the
//   vtable slot 16 body at 0x0071B2A0 (vtable 0x012412A4 holds it). FableWin order in tc_thing_owner.obj: OnSetInLimbo <
//   SetAsDrawable, as in retail. FableWin pairs SetAsDrawable with
//   for_each<CSetThingAsDrawable>. Same bytes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071B2D0, length 35 bytes.
// Callees: std::for_each<list iterator, CSetThingAsDrawable> @ 0x0071B700, whose functor calls the virtual slot 28 (__fastcall: hidden functor result in ecx,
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

class CSetThingAsDrawable { public:
    bool m_drawable;
    CSetThingAsDrawable(bool drawable) : m_drawable(drawable) { }
};

struct CThingComponent {
    virtual void v00();
    unsigned char _pad_0x04[0x8];           // +0x04 .. +0x0B
};

class CTCThingOwner : public CThingComponent { public:
    std::list<CIntelligentPointer<CThing> > ObjectList;                  // +0x0C
    bool CallOnDie;                         // +0x10
    void SetAsDrawable(bool drawable);
};

void CTCThingOwner::SetAsDrawable(bool drawable)
{
    std::for_each(ObjectList.begin(), ObjectList.end(), CSetThingAsDrawable(drawable));
}
