// Leaf: ??_GCEventHeroHasBeenSpokenToByVillagers@NEntityEvents@@UAEPAXI@Z
// NEntityEvents::CEventHeroHasBeenSpokenToByVillagers::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit
//   empty ~CEventHeroHasBeenSpokenToByVillagers and the inline empty ~CEventBase leave only the CEventBase vtable store (0x0124F2C4), then operator delete when bit 0
//   of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00864E00, 31 bytes (speed form).
// Identity (LF8_EVTGDEL_1): slot 0 of the CEventHeroHasBeenSpokenToByVillagers vftable 0x01276E00 (RTTI .?AVCEventHeroHasBeenSpokenToByVillagers@NEntityEvents@@, rebuild/manifest/rtti-vtables-full.tsv;
//   the body fills only that slot). Was the global stand-in ??_GCEventBase@@UAEPAXI@Z, a wrong landed name shared by 11 addresses; only 0x0057A502 is the
//   CEventBase deleting destructor itself (vtable 0x0124F2C4). The class name is the RTTI type descriptor's.
// Name: FableWin.pdb ??_E (0x02817900) + Ego_d ??_G (egod_carved_names.tsv); VC7.1 emits the body as ??_G with ??_E
//   a weak alias (no array new in the unit), so the leaf is the defined ??_G (as 0x0057A502).
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#include "engine/NEntityEvents_CEventCreatureCharging.h"   // NEntityEvents::CEventBase with its inline empty destructor (as 0x0057A502)
// CEventHeroHasBeenSpokenToByVillagers has no shared header; RTTI gives its base (NEntityEvents::CEventBase) and its overrides (slots 1 and 3). Members are not modelled (the deleting destructor
//   touches none: retail stores the base vtable and frees the object).
namespace NEntityEvents {
class CEventHeroHasBeenSpokenToByVillagers : public CEventBase {
public:
    virtual EEventType GetType() const;
    virtual long GetLifeTime() const;                    // slot 3 override, 0x00810EA0 (Ego_r.pdb + FableWin.pdb ?GetLifeTime@CEventHeroHasBeenSpokenToByVillagers@NEntityEvents@@UBEJXZ)
};
}

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that uses it; this helper is that use, nothing more
//   (file-local: it was the external ?MakeOne@@YAPAXXZ that the landed scaffolding rows defined strongly).
namespace {
void* MakeOne()
{
    return new NEntityEvents::CEventHeroHasBeenSpokenToByVillagers;
}
}
