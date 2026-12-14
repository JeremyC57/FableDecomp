#include <cassert>
#include <cstdio>
#define FABLE_RETAIL_POST_DEED_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CBaseObjectPointer.h"
#include "engine/CIntelligentPointer.h"

static unsigned created, assigned, destroyed;
static CBaseObjectPointer record;
inline CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { ++created; }
inline CBaseIntelligentPointer::~CBaseIntelligentPointer()
{
    if (PData) --PData->refcount;
    ++destroyed;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p)
{
    assert(!PData && !record.refcount);
    if (p) {
        record.object = p;
        record.refcount = 1;
        PData = &record;
    }
    ++assigned;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    return PData ? PData->object : 0;
}

#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
class CThing;
#include "engine/CWorld.h"
#include "engine/COpinionDeed.h"
static long tick;
inline long __fastcall CWorld::GetFrame() { return tick; }

int main()
{
    {
        CBaseIntelligentPointer empty;
        empty.SetPItem(0);
        assert(!empty.GetPItem());
    }
    assert(created == 1 && assigned == 1 && destroyed == 1);
    unsigned long storage[128] = {0};
    for (unsigned i=0; i<8192; ++i) {
        long handle = long(i)-4096;
        EOpinionDeedType type = static_cast<EOpinionDeedType>(i%64);
        CBaseObject* object = i & 1 ? reinterpret_cast<CBaseObject*>(storage) : 0;
        {
            tick = 50000 + handle;
            C3DVector p(float(i), 0.5f, float(-handle));
            const CThing* owner = reinterpret_cast<const CThing*>(object);
            bool happening = (i & 2)!=0, crime = (i & 4)!=0;
            COpinionDeed deed(type, handle, p, owner, happening, crime, -handle);
            assert(deed.DeedType == type && deed.DeedHandle == handle && deed.ExtraData == -handle);
            assert(deed.FrameHappened == CWorld::GetFrame() && deed.PTarget.GetPItem() == object);
            assert(deed.Position.X == p.X && deed.Position.Y == p.Y && deed.Position.Z == p.Z);
            assert(deed.IsStillHappening == happening && deed.WasSearchingForWitnesses == happening);
            assert(deed.IsCrime == crime && !deed.IsCrimeReportedToVillage);
            assert(record.refcount == (object ? 1UL : 0UL));
        }
        assert(!record.refcount && created == i+2 && assigned == created && destroyed == created);
    }
    puts("8192 linked deed constructor cases PASS");
}
