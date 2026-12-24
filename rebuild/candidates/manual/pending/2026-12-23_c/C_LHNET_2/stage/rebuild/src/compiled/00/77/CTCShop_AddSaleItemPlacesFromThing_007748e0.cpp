// CTCShop::AddSaleItemPlacesFromThing(const CThing* thing) -- add the goods places of a shop thing: recurse into every object the thing owns (CTCThingOwner), then read its "GoodsPlace1".."GoodsPlace10" (or "GOODS_PLACE_01".."GOODS_PLACE_10") dummy objects from its graphic appearance into GoodsPlaces
// Leaf: ?AddSaleItemPlacesFromThing@CTCShop@@QAEXPBVCThing@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007748E0, 596 bytes, thiscall `ret 4`.
// Identity (proven): Ego_r.pdb ?AddSaleItemPlacesFromThing@CTCShop@@QAEXPBVCThing@@@Z (CTCShop TU); the landed
//   CTCShop::GetFreeSaleItemPlaces 0x00774B40 calls it on the parent thing right after erasing GoodsPlaces (it named the
//   callee "InitGoodsPlaces": NAME_FIXES); the GoodsPlaces vector (+0x28; Ego_r +0x2c) receives the places; literals
//   "GoodsPlace" 0x0126A9CC and "GOODS_PLACE_" 0x0126A9BC. The catalog "CTCGraphicAppearance_InitGoodsPlaces" is descriptive.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const 0x004365B0 (inlined const GetTC of 0x21 = CTCThingOwner and
//   0x5b = CTCGraphicAppearance), CBaseIntelligentPointer::GetPItem const 0x00A01B50, itself 0x007748E0, malloc 0x00BFEA0E /
//   memmove 0x00BFEAE6 / free 0x00BFEA14 (the inlined STLport string constructor and destructor), basic_string<char>::
//   push_back 0x00777F80, basic_string<char>::reserve 0x00777DB0 (inside the one inlined push_back), basic_string<char>::
//   assign(const char*, const char*) 0x005693B0 (operator=(const char*)), CCharString(const char*, long) 0x0099EBF0,
//   CCharString::operator=(const char*) 0x0099EFE0, ~CCharString 0x0099EAE0, NGraphicAppearance::CTCGraphicAppearance::
//   GetDummyObject 0x004C08C0, vector<CTCShop::GoodsPlace>::push_back 0x00778210.
// Layout: CThing interface bitset +0x20, map +0x44, Dead bit 0 of +0x91; CTCThingOwner ObjectList +0x0c (STLport list header
//   node of CIntelligentPointer<CThing>, item at node +8); CTCShop::GoodsPlace {C3DVector pos; CRightHandedSet rhset} 36
//   bytes (Ego_r.pdb); CTCShop GoodsPlaces +0x28.
// Shape: the thing-owner recursion first, then `for (long i = 0; i < 10; i++)` with `number = i + 1` (VC7.1 keeps the
//   substituted induction variable in the frame beside a 10-down counter; `for (i = 1; i <= 10)` compares instead)
//   building a STLport std::string name ("GoodsPlace" + the decimal digits of number, the tens digit only when non-zero),
//   a CCharString copy of it handed to GetDummyObject with the place's position and orientation; on failure the name is
//   rebuilt as "GOODS_PLACE_" + two zero-padded digits and retried. VC7.1 inlines only the second push_back (the others
//   call 0x00777F80), as retail. The lookup keys, the CCharString and the dead `thing` argument share one frame word; the
//   same-TU bodies of reserve and assign keep the string's address from escaping (no dead constructor stores).
// Source: std::string from the shared stlport/fable_string.h (link-first, C_LHNET_2); its row-local model is gone.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
#define FABLE_RETAIL_STLP_STRING_APPEND_RETAIL
#define FABLE_RETAIL_STLP_STRING_RESERVE_RETAIL
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE                                    // vector<GoodsPlace>::push_back 0x00778210 is called
#include "engine/ETCInterfaceType.h"
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> > CThingComponentMap;

#include <string.h>
#pragma intrinsic(memcpy, strlen)
extern "C" void* __cdecl malloc(unsigned int size);                                   // 0x00BFEA0E
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

class CTCBase;
class CCharString {
public:
    CCharString(const char* text, long length);                 // 0x0099EBF0
    ~CCharString();                                             // 0x0099EAE0
    const CCharString& operator=(const char* text);             // 0x0099EFE0
    void* PStringData;
};
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
namespace NGraphicAppearance {
class CTCGraphicAppearance {
public:
    bool GetDummyObject(const CCharString& name, long index, unsigned long flags, C3DVector& pos, CRightHandedSet& set,
                        float scale) const;                     // 0x004C08C0
};
}
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                     // +0x20 interface-present bitset (bitset<274>)
    CThingComponentMap m_interfaces;                         // +0x44 Components
    unsigned char _pad54[0x91 - 0x54];
    unsigned char Dead : 1;                             // +0x91 bit 0
    FABLE_FORCEINLINE unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    FABLE_FORCEINLINE CTCBase* GetTC(long interfaceType) const
    {
        ETCInterfaceType type=(ETCInterfaceType)interfaceType;
        const CThingComponentMap* map = &m_interfaces;
        CThingComponentMap::const_iterator it=map->LowerBound(type);
        return (it == map->end() || interfaceType < it->first ? map->end() : it)->second;
    }
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                         // vtable + PData (Ego_r: 8 bytes)
public:
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* Get() const { return (T*)CBaseIntelligentPointer::GetPItem(); }          // FableWin: Get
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
class CTCShop { public:
    struct GoodsPlace {                                 // 36 bytes (Ego_r.pdb)
        C3DVector       pos;                            // +0x00
        CRightHandedSet rhset;                          // +0x0c
    };
    virtual void v00();
    CThing*           ParentThing;                      // +0x04 (CTCBase)
    unsigned char     _pad08[0x28 - 0x08];
    std::vector<GoodsPlace> GoodsPlaces;                // +0x28
    void AddSaleItemPlacesFromThing(const CThing* thing);
};

void CTCShop::AddSaleItemPlacesFromThing(const CThing* thing)
{
    if (thing == 0 || thing->Dead)
        return;
    if (thing->HasTC(0x21)) {
        const CTCThingOwner* owner = (const CTCThingOwner*)thing->GetTC(0x21);
        for (CObjectNode* node = owner->ObjectList->_M_next; node != owner->ObjectList; node = node->_M_next)
            AddSaleItemPlacesFromThing(node->_M_data.Get());
    }
    if (thing->HasTC(0x5b)) {
        const NGraphicAppearance::CTCGraphicAppearance* appearance =
            (const NGraphicAppearance::CTCGraphicAppearance*)thing->GetTC(0x5b);
        for (long i = 0; i < 10; i++) {
            long number = i + 1;
            std::string name("GoodsPlace");
            if (number / 10)
                name.push_back((char)('0' + (number / 10) % 10));
            name.push_back((char)('0' + number % 10));
            CCharString placeName(name.c_str(), -1);
            GoodsPlace place;
            if (appearance->GetDummyObject(placeName, 0, 0, place.pos, place.rhset, 1.0f)) {
                GoodsPlaces.push_back(place);
            } else {
                name = "GOODS_PLACE_";
                name.push_back((char)('0' + (number / 10) % 10));
                name.push_back((char)('0' + number % 10));
                placeName = name.c_str();
                if (appearance->GetDummyObject(placeName, 0, 0, place.pos, place.rhset, 1.0f))
                    GoodsPlaces.push_back(place);
            }
        }
    }
}
