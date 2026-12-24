// Test for 0x007748E0 CTCShop::AddSaleItemPlacesFromThing: a shop thing owning a dead thing and a stall whose graphic
// appearance answers four of the twenty dummy-object names; checks recursion, the name sequence and the collected places.
// Links the row's object: the function, its STLport string members and LowerBound come from there.
#include "fable_compiler.h"
#include <string.h>

#include <stdlib.h>
#include <stdio.h>
#ifndef _MSC_VER
#define __forceinline inline
#define __declspec(x)
#define __cdecl
#endif

class CTCBase;
class CCharString {
public:
    CCharString(const char* text, long length);                 // 0x0099EBF0
    ~CCharString();                                             // 0x0099EAE0
    const CCharString& operator=(const char* text);             // 0x0099EFE0
    void* PStringData;
};
class C3DVector { public: float X, Y, Z; };
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
namespace NGraphicAppearance {
class CTCGraphicAppearance {
public:
    bool GetDummyObject(const CCharString& name, long index, unsigned long flags, C3DVector& pos, CRightHandedSet& set,
                        float scale) const;                     // 0x004C08C0
};
}
struct CInterfaceMap {                                  // CVectorMap<ETCInterfaceType, CTCBase*>
    struct SEntry { long type; CTCBase* component; };
    SEntry* first;
    SEntry* last;
};
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                     // +0x20 interface-present bitset (bitset<274>)
    CInterfaceMap m_interfaces;                         // +0x44 Components
    unsigned char _pad4c[0x91 - 0x4c];
    unsigned char Dead : 1;                             // +0x91 bit 0
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                         // vtable + PData (Ego_r: 8 bytes)
public:
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
public:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
};
struct CObjectNode {                                    // STLport list node of CIntelligentPointer<CThing>
    CObjectNode* _M_next;
    CObjectNode* _M_prev;
    CIntelligentPointer<CThing> _M_data;                // +0x08
};
class CTCThingOwner { public:                           // interface 0x21
    virtual void v00();
    CThing* ParentThing;                                // +0x04 (CTCBase)
    bool ToBeRemoved;                                   // +0x08
    bool IsInGlobalUpdateTCs;                           // +0x09
    unsigned char _pad0a[2];
    CObjectNode* ObjectList;                            // +0x0c (header node)
};
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {   // three words; push_back is the test's own
    void* _M_start; void* _M_finish; void* _M_end_of_storage;
public:
    void push_back(const T& value);
};
}
class CTCShop { public:
    struct GoodsPlace {                                 // 36 bytes (Ego_r.pdb)
        C3DVector       pos;                            // +0x00
        CRightHandedSet rhset;                          // +0x0c
    };
    virtual void v00();
    CThing*           ParentThing;                      // +0x04 (CTCBase)
    unsigned char     _pad08[0x28 - 0x08];
    std::vector<GoodsPlace> GoodsPlaces;                      // +0x28
    void AddSaleItemPlacesFromThing(const CThing* thing);
};

// ---- test doubles -------------------------------------------------------------------------------------------------------
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)PData; }
CCharString::CCharString(const char* text, long length) { PStringData = strdup(text); if (length != -1) ((char*)PStringData)[length] = 0; }
CCharString::~CCharString() { free(PStringData); }
const CCharString& CCharString::operator=(const char* text) { free(PStringData); PStringData = strdup(text); return *this; }
static char g_requested[64][20]; static int g_requestCount = 0;
bool NGraphicAppearance::CTCGraphicAppearance::GetDummyObject(const CCharString& name, long index, unsigned long flags,
                                                               C3DVector& pos, CRightHandedSet& set, float scale) const
{
    const char* text = (const char*)name.PStringData;
    if (g_requestCount < 64) strcpy(g_requested[g_requestCount], text);
    g_requestCount++;
    if (index != 0 || flags != 0 || scale != 1.0f) return false;
    float which = 0.0f;
    if (strcmp(text, "GoodsPlace1") == 0) which = 1.0f;
    else if (strcmp(text, "GOODS_PLACE_02") == 0) which = 2.0f;
    else if (strcmp(text, "GoodsPlace3") == 0) which = 3.0f;
    else if (strcmp(text, "GoodsPlace10") == 0) which = 10.0f;
    else return false;
    pos.X = which; pos.Y = which * 2.0f; pos.Z = which * 3.0f;
    set.Up.X = 0.0f; set.Up.Y = 1.0f; set.Up.Z = 0.0f;
    set.Forward.X = which; set.Forward.Y = 0.0f; set.Forward.Z = 0.0f;
    return true;
}
static CTCShop::GoodsPlace g_places[16]; static int g_placeCount = 0;
template<> void std::vector<CTCShop::GoodsPlace>::push_back(const CTCShop::GoodsPlace& place) {   // 0x00778210
    if (g_placeCount < 16) g_places[g_placeCount] = place; g_placeCount++; }
void CTCThingOwner::v00() { }
void CTCShop::v00() { }

static void SetInterface(CThing& thing, CInterfaceMap::SEntry* entries, int count, long type, void* component)
{
    thing.m_presentBits[type >> 5] |= (1UL << (type & 31));
    entries[count].type = type; entries[count].component = (CTCBase*)component;
    thing.m_interfaces.first = entries; thing.m_interfaces.last = entries + count + 1;
}

int main(void)
{
    int ok = 1;
    static CThing shop, deadThing, stall;
    static CTCThingOwner owner;
    static NGraphicAppearance::CTCGraphicAppearance appearance;
    static CInterfaceMap::SEntry shopEntries[2], stallEntries[2];
    static CObjectNode header, nodeDead, nodeStall;
    static CTCShop tcShop;
    memset(&shop, 0, sizeof(shop)); memset(&deadThing, 0, sizeof(deadThing)); memset(&stall, 0, sizeof(stall));
    memset(&tcShop, 0, sizeof(tcShop));
    deadThing.Dead = 1;
    // the shop owns the dead thing and the stall (sorted interface maps: 0x21 only on the shop, 0x5b only on the stall)
    SetInterface(shop, shopEntries, 0, 0x21, &owner);
    SetInterface(stall, stallEntries, 0, 0x5b, &appearance);
    header._M_next = &nodeDead; header._M_prev = &nodeStall;
    nodeDead._M_next = &nodeStall; nodeDead._M_prev = &header; nodeDead._M_data.PData = (CBaseObjectPointer*)&deadThing;
    nodeStall._M_next = &header; nodeStall._M_prev = &nodeDead; nodeStall._M_data.PData = (CBaseObjectPointer*)&stall;
    owner.ObjectList = &header;

    tcShop.AddSaleItemPlacesFromThing(0);
    tcShop.AddSaleItemPlacesFromThing(&deadThing);
    if (g_requestCount != 0 || g_placeCount != 0) ok = 0;
    tcShop.AddSaleItemPlacesFromThing(&shop);
    // 10 first tries + 7 retries (the misses 2, 4, 5, 6, 7, 8, 9; 2 is found on the retry)
    if (g_requestCount != 17) ok = 0;
    const char* expected[17] = { "GoodsPlace1", "GoodsPlace2", "GOODS_PLACE_02", "GoodsPlace3", "GoodsPlace4", "GOODS_PLACE_04",
        "GoodsPlace5", "GOODS_PLACE_05", "GoodsPlace6", "GOODS_PLACE_06", "GoodsPlace7", "GOODS_PLACE_07", "GoodsPlace8",
        "GOODS_PLACE_08", "GoodsPlace9", "GOODS_PLACE_09", "GoodsPlace10" };
    for (int i = 0; i < 17 && i < g_requestCount; i++)
        if (strcmp(g_requested[i], expected[i]) != 0) ok = 0;
    if (g_placeCount != 4) ok = 0;
    float which[4] = { 1.0f, 2.0f, 3.0f, 10.0f };
    for (int j = 0; j < 4 && j < g_placeCount; j++) {
        if (g_places[j].pos.X != which[j] || g_places[j].pos.Y != which[j] * 2.0f || g_places[j].pos.Z != which[j] * 3.0f) ok = 0;
        if (g_places[j].rhset.Up.Y != 1.0f || g_places[j].rhset.Forward.X != which[j]) ok = 0;
    }
    printf(ok ? "007748e0_TEST PASS\n" : "007748e0_TEST FAIL\n");
    return 0;
}