// Behaviour test for 0x007F98E0 CTCTargetingSpirit::OnInitialActivate(). It links the row's own object; the base's function 0x007F59C0, the search of the definition and
// std::_Rb_tree::find 0x007F9830 are stand-ins.
// Expected from Fable.exe: the base's function first, on this object; then +0x38 is the distance for the targeting type 0x10 in the map at +0x74 of the definition, 0 when the map has
// none; the reference to the definition is given back, and the definition is deleted when it was the last.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#include "fable_compiler.h"
class CThing;
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE   // nfb21 (DEF64): the STLport const member-template find (0x007F9830 self, longfind1)
#include "stlport/fable_map.h"
enum ETargetingType { TARGETING_TYPE_ANY };
static FABLE_FORCEINLINE float FindDistance(const std::map<ETargetingType, float>& map, ETargetingType key)
{
    std::map<ETargetingType, float>::const_iterator it = map.find(key);
    return it != map.end() ? it->second : 0.0f;
}
struct CTargetingSpiritDef {
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long RefCount;                              // +0x04
    unsigned char _pad08[0x74 - 0x08];
    std::map<ETargetingType, float> Distances;  // +0x74 (CTargetingDef::TargetingRanges)
};
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
};
class CDefClassBase { public:
    bool GetSubDef(CDefPointer<CTargetingSpiritDef>* out) const;   // 0x007EA960
};
void* FindDef_CDefClassBase_GetSubDef_0();   // stand-in callee of the stand-in body below
struct CThingDefHolder {
    unsigned char _pad00[0x70];
    CDefClassBase* PDef;                        // +0x70
};
class CTCTargetingBase { public:
    virtual void v00();                              // +0x00 (CTCBase)
    CThingDefHolder* ParentThing;               // +0x04
    unsigned char _pad08[0x38 - 0x08];
    virtual void OnInitialActivate();           // 0x007F59C0
};
struct CTCTargetingSpirit : CTCTargetingBase {
    float MaxTargetingDistance;                 // +0x38
    virtual void OnInitialActivate();
};
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_component[0x40], g_holder[0x74]; static char g_log[64]; static bool g_found; static CTargetingSpiritDef g_def;
typedef std::pair<const ETargetingType, float> Range;
static std::_Rb_tree_node<Range> g_header, g_node;
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void CTargetingSpiritDef::v00() { }
void CTargetingSpiritDef::Destroy() { CHECK(this == &g_def); strcat(g_log, "definition "); }
void CTCTargetingBase::v00() { }
void CTCTargetingBase::OnInitialActivate() { CHECK((void*)this == (void*)g_component && At<unsigned long>(g_component, 0x38) == 0xABABABAB); strcat(g_log, "base "); }
void* FindDef_CDefClassBase_GetSubDef_0() { strcat(g_log, "sub "); return &g_def; }
template<> template<> std::_Rb_tree<ETargetingType, Range, std::_Select1st<Range>, std::less<ETargetingType>, std::allocator<Range> >::const_iterator
std::_Rb_tree<ETargetingType, Range, std::_Select1st<Range>, std::less<ETargetingType>, std::allocator<Range> >::find<ETargetingType>(const ETargetingType& key) const
{
    CHECK((void*)this == (void*)((char*)&g_def + 0x74) && (int)key == 0x10); strcat(g_log, "find "); return const_iterator(g_found ? &g_node : &g_header);
}
static float Run(bool found, long references, const char* log)
{
    memset(g_component, 0xAB, sizeof g_component); memset(g_log, 0, sizeof g_log); At<void*>(g_component, 4) = g_holder; At<void*>(g_holder, 0x70) = &g_def;
    At<void*>(&g_def, 0x74) = &g_header; g_def.RefCount = references; g_found = found; At<float>(&g_node, 0x14) = 12.5f; At<float>(&g_header, 0x14) = 99.0f;
    ((CTCTargetingSpirit*)g_component)->CTCTargetingSpirit::OnInitialActivate();
    CHECK(strcmp(g_log, log) == 0 && g_def.RefCount == references - 1);
    if (g_fails) printf("log %s\n", g_log);
    return At<float>(g_component, 0x38);
}
int main()
{
    CHECK(Run(true, 2, "base sub find ") == 12.5f);
    CHECK(Run(false, 2, "base sub find ") == 0.0f);
    CHECK(Run(true, 1, "base sub find definition ") == 12.5f);
    if (g_fails) return 1;
    printf("007f98e0_TEST PASS\n");
    return 0;
}
