// CThingCreatureBase::SetBodyReorienterActive(bool active) -- create the creature's body reorienter on demand, or destroy it
// Leaf: ?SetBodyReorienterActive@CThingCreatureBase@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00663490, 113 bytes.
// Callees: operator new @ 0x00BFEA1A (0x28 bytes), CThingBodyReorienter::CThingBodyReorienter(CThing&)
//   @ 0x00863750, CThingBodyReorienter::~CThingBodyReorienter @ 0x00863790, operator delete @ 0x00BFE9BC.
// Layout: PDB scoped_ptr<CThingBodyReorienter> BodyReorienter is at +0x164 in Ego_r.pdb; retail keeps it at +0x140
//   (0x24 lower, like PCreatureInteraction +0x12c vs PDB +0x150), so the class is modelled locally.
// Shape: boost::scoped_ptr::reset inlined on both arms (old pointer read, new stored, old deleted); the two
//   deletes share one tail. Active with a reorienter already present returns at once.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGBODYREORIENTER_CTOR
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#include "engine/CThingBodyReorienter.h"

#include "engine/CThing.h"

void* operator new(unsigned int size);      // 0x00BFEA1A
void operator delete(void* p);              // 0x00BFE9BC

template<class T> struct scoped_ptr {
    T* px;
    T* get() const { return px; }
    void reset(T* p = 0)
    {
        T* old = px;
        px = p;
        delete old;
    }
};

class CThingCreatureBase : public CThing { public:
    unsigned char _pad94[0x140 - sizeof(CThing)];
    scoped_ptr<CThingBodyReorienter> BodyReorienter;    // +0x140
    void SetBodyReorienterActive(bool active);
};

void CThingCreatureBase::SetBodyReorienterActive(bool active)
{
    if (active) {
        if (BodyReorienter.get() == 0)
            BodyReorienter.reset(new CThingBodyReorienter(*this));
    } else {
        BodyReorienter.reset();
    }
}