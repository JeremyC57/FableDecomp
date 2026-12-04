#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCUNHOLYPOWER_IMPLICIT_INFO_DTORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "engine/CThing.h"
#include "engine/CTCUnholyPower.h"


#include <stdio.h>
#include <string.h>

static int failures;
static int alive;
static int stores;
static void verify(bool pass, int line)
{
    if (!pass) { printf("failure line %d\n",line); ++failures; }
}
#define CHECK(value) verify((value), __LINE__)
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { ++alive; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { --alive; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    return reinterpret_cast<CBaseObject*>(PData);
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* value)
{
    ++stores;
    PData = reinterpret_cast<CBaseObjectPointer*>(value);
}
CTCUnholyPower::PerEffectInfo::PerEffectInfo() {}


// The fixture sees only the declared copy constructor. Calling it here
// checks the original 65-byte production copy even at /Od.
ETCInterfaceType FABLE_FASTCALL CTCUnholyPower::StatGetInterfaceType()
{
    unsigned char marker;
    {
        PerEffectInfo source;
        source.Position.X=11.5f; source.Position.Y=-26.0f; source.Position.Z=7.25f;
        source.Effect.SetPItem(reinterpret_cast<CBaseObject*>(&marker));
        {
            PerEffectInfo copy(source);
            CHECK(copy.Position.X==11.5f && copy.Position.Y==-26.0f && copy.Position.Z==7.25f);
            CHECK(copy.Effect.GetPItem()==reinterpret_cast<CBaseObject*>(&marker));
            CHECK(stores==2 && alive==2);
            copy.Position.Z=1.0f;
            copy.Effect.SetPItem(0);
            CHECK(source.Position.Z==7.25f);
            CHECK(source.Effect.GetPItem()==reinterpret_cast<CBaseObject*>(&marker));
        }
        CHECK(alive==1);
        source.Effect.SetPItem(0);
        PerEffectInfo nullCopy(source);
        CHECK(nullCopy.Effect.GetPItem()==0 && alive==2);
    }
    CHECK(alive==0);
    return static_cast<ETCInterfaceType>(0);
}
int main()
{
    CTCUnholyPower::StatGetInterfaceType();
    if (failures) return 1;
    puts("00793b60_TEST PASS positioned, null and non-null copies, independent pointer and lifetime");
    return 0;
}
namespace std {
template void vector<CTCUnholyPower::PerEffectInfo>::_M_insert_overflow(
    iterator, const value_type&, const __false_type&, size_type, bool);
}
