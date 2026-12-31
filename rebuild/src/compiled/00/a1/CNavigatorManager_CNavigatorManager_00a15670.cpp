// CNavigatorManager::CNavigatorManager(unsigned long number_of_layers, unsigned long* seed, const CNavigatorManagerExternalInterface& external_interface) -- the base constructed with 5 (0x00A373B0), this class's vtable (0x0129CA84), the seed pointer at +0x1c, the capacity 800 at +0x20, the two sentinel lists at +0x24 (0x28-byte nodes) and +0x2c (0x10-byte nodes) built (malloc @ 0x00BFEA0E, each node linked to itself before it is stored), then the external interface's virtual slot 2 answers the dword at +0x28
// Leaf: ??0CNavigatorManager@@QAE@KPAKABVCNavigatorManagerExternalInterface@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A15670, length 96 bytes.
// Callees: 0x00A373B0 (the base constructor; the manifest label is propagated), malloc @ 0x00BFEA0E. Vtable 0x0129CA84 names the class. Shape: `this` in esi, the two mallocs' stack cleanup merged into one `add esp,8`, `ret 0Ch`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER_MEMBERS
#define FABLE_RETAIL_CNAVIGATORQUEUEMANAGER_REMOVE_DECL
#define FABLE_RETAIL_CNAVQUADTREEMAP_LIST_DTOR_ONE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CNavQuadTreeMap.h"
#include "engine/CGameNavigatorManagerExternalInterface.h"
#include "engine/CNavigatorManager.h"

CNavigatorManager::CNavigatorManager(unsigned long number_of_layers, unsigned long* seed, const CNavigatorManagerExternalInterface& external_interface)
    : CClassFactory(5), Seed(seed), NumberOfNodeExaminationsLeftThisFrame(800)
{
    PInterface = external_interface.Clone();
}
