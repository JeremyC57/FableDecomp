// Behaviour test for 0x0075D8F0 CTCCameraPointShapeActivationBase::IsLeafCriteriaMet(). It links the row's own object.
// From the code in Fable.exe: false when the global switch is off or the thing has no shape manager; otherwise the byte at +0x1c of that component. Nothing is written.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_VT_CTCCAMERAPOINT
#define FABLE_RETAIL_CTCSHAPEMANAGER_ISACTIVATED
#include "engine/CTCCameraPointGeneralCase.h"
class CTCBase;
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/CTCShapeManager.h"
extern bool g_cameraPointsEnabled;                 // 0x013BAD7C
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
bool g_cameraPointsEnabled;
typedef std::pair<ETCInterfaceType, CTCBase*> Entry;
static Entry g_entries[2]; static bool g_member;
static void SetComponent(ETCInterfaceType type, void* component)         // the thing has this one component, or none
{
    unsigned long* bits = &At<unsigned long>(g_thing, 0x20); memset(bits, 0, 36); if (component) bits[type >> 5] = 1UL << (type & 31);
    g_entries[0].first = type; g_entries[0].second = (CTCBase*)component; At<void*>(g_thing, 0x44) = g_entries; At<void*>(g_thing, 0x48) = g_entries + 1; At<void*>(g_thing, 0x4c) = g_entries + 1;
}
int main()
{
    memset(g_object, 0xAB, sizeof g_object);
    CTCCameraPointShapeActivationBase* point = (CTCCameraPointShapeActivationBase*)g_object; At<void*>(g_object, 4) = g_thing; static unsigned char manager[0x40];
    for (int i = 0; i < 8; ++i) {
        g_cameraPointsEnabled = (i & 1) != 0; memset(manager, 0xFF, sizeof manager); manager[0x1c] = (i & 2) != 0; SetComponent(TCI_SHAPE_MANAGER, i & 4 ? manager : 0);
        CHECK(point->CTCCameraPointShapeActivationBase::IsLeafCriteriaMet() == (i == 7));
    }
    CHECK(Only(4, 8));
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("0075d8f0_TEST PASS\n");
    return 0;
}
