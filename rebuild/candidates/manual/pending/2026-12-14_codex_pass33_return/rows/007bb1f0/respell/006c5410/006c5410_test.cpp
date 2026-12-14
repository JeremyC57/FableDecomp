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

class CThingAICreature;
class CFaction;
#include "engine/CWitnessesSearchingDeed.h"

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
            CThingAICreature* who = reinterpret_cast<CThingAICreature*>(object);
            const CFaction* faction = i & 2 ? reinterpret_cast<const CFaction*>(storage+64) : 0;
            bool reverse = (i & 4)!=0;
            EOpinionPostDeedType kind = static_cast<EOpinionPostDeedType>((i/8)%3);
            CWitnessesSearchingDeed deed(handle,type,who,kind,faction,reverse);
            assert(deed.DeedType == type && deed.DeedHandle == handle && deed.PostType == kind);
            assert(deed.Recipient.GetPItem() == object && deed.PFaction == faction);
            assert(deed.ReverseFactionSearch == reverse);
            assert(record.refcount == (object ? 1UL : 0UL));
        }
        assert(!record.refcount && created == i+2 && assigned == created && destroyed == created);
    }
    puts("8192 linked deed constructor cases PASS");
}
