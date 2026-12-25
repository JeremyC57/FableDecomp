// Behaviour test for 0x0075D9A0 CTCCameraPointBuilding::Validate(CCharString&) const. It links the row's own object.
// From the code in Fable.exe: the tests in their order and the text that each writes; the position of the point is asked of its thing, and the building is the owner in the owned-entity component of that thing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_VT_CTCCAMERAPOINT
#define FABLE_RETAIL_VT_CTCCAMERAPOINTBUILDING
class CTCBase;
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/CThingBuilding.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCCameraPointBuilding.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_object[0x400], g_blob[0x400], g_thing[0x100]; static char g_log[2048];
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
static bool Only(int from, int to) { for (int i = 0; i < (int)sizeof g_object; ++i) if ((i < from || i >= to) && g_object[i] != 0xAB) return false; return true; }    // nothing else in the object changed
static void Log(const char* what, const void* where)            // what ran, and for which offset of the object
{
    unsigned offset = (unsigned)((const char*)where - (const char*)g_object);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
typedef std::pair<ETCInterfaceType, CTCBase*> Entry;
static Entry g_entries[2]; static bool g_member;
static void SetComponent(ETCInterfaceType type, void* component)         // the thing has this one component, or none
{
    unsigned long* bits = &At<unsigned long>(g_thing, 0x20); memset(bits, 0, 36); if (component) bits[type >> 5] = 1UL << (type & 31);
    g_entries[0].first = type; g_entries[0].second = (CTCBase*)component; At<void*>(g_thing, 0x44) = g_entries; At<void*>(g_thing, 0x48) = g_entries + 1; At<void*>(g_thing, 0x4c) = g_entries + 1;
}
static const char* g_text; static CBaseObject* g_owner; static bool g_inside; static C3DVector g_position; static unsigned char g_building[0x100], g_owned[0x20];
const CCharString& CCharString::operator=(const char* text) { CHECK((void*)this == (void*)g_blob); g_text = text; return *this; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { CHECK((void*)this == (void*)(g_owned + 0xd)); return g_owner; }
const C3DVector& CThing::GetPos() const { CHECK((void*)this == (void*)g_thing); return g_position; }
bool CThingBuilding::IsPointInside(const C3DVector& point) const { CHECK((void*)this == (void*)g_building && &point == &g_position); return g_inside; }
int main()
{
    memset(g_object, 0xAB, sizeof g_object);
    CTCCameraPointBuilding* point = (CTCCameraPointBuilding*)g_object; At<void*>(g_object, 4) = g_thing;
    for (int i = 0; i < 256; ++i) {
        bool owned = i & 1, exit = (i & 2) != 0, start = (i & 4) != 0, owner = (i & 8) != 0, dead = (i & 16) != 0, building = (i & 32) != 0; g_inside = (i & 64) != 0;
        SetComponent(TCI_OWNED_ENTITY, owned ? g_owned : 0); g_owner = owner ? (CBaseObject*)g_building : 0; g_building[0x91] = dead; At<unsigned long>(g_building, 0x6c) = building ? 0x40 : 0xBF;
        At<bool>(g_object, 0x40) = (i & 128) != 0; At<bool>(g_object, 0x41) = exit; At<bool>(g_object, 0x42) = start; g_text = "";
        const char* expected = !owned ? "CAMERA_POINT_BUILDING is not attached to a building!" : start && exit ? "CAMERA_POINT_BUILDING is both start and end point!"
            : !owner || dead || !building ? "CAMERA_POINT_BUILDING is attached to something other than a building!" : exit && g_inside ? "point is inside building but flagged as an exit point!"
            : start && !g_inside ? "point is not inside building but is flagged as a start point!" : "";
        CHECK(point->CTCCameraPointBuilding::Validate(*(CCharString*)g_blob) == (*expected == 0) && strcmp(g_text, expected) == 0);
    }
    CHECK(Only(4, 0x43));
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("0075d9a0_TEST PASS\n");
    return 0;
}
