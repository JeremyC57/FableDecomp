// NF196 (2026-11-20, q6447): the 0x00436380 call is IS_THING_ALIVE<const CThing*> (FableWin.pdb 0x01AE3C10
//   ??$IS_THING_ALIVE@PBVCThing@@@@YI_NABQBVCThing@@@Z; was the renamed stand-in template ??$IS_THING_ALIVE_00436380@PBVCThing@@..). Its body
//   stays visible in this TU, now the retail body as an inline explicit specialisation (the declaration-only form grades DIFFER 301v301:
//   VC7.1 then assumes the address-taken local escapes); its COMDAT is byte-identical to the landed owner 0x00436380 (cmpbody, 21 bytes).
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
// NPlayerGui::CDrawPerceivers::Update() -- rebuild the perceiver summary: for each perceiving thing still alive, its perception component raises State to 2 (hostile perception) or 1 (aware) and counts it; each counted thing makes the allegiance 2 (an enemy of the hero) or else 1 (an ally); dead things are erased from the list
// Leaf: Update
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064A1AE, length 301 bytes (frame pointer).
// Callees: CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::PeekPControlledCreature @ 0x00487DD0, IS_THING_ALIVE @ 0x0043DBF0 (the
// hero) and @ 0x00436380 (each thing) -- `__fastcall`, by reference, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, std::bitset::test
// @ 0x00410DE0, the interface map LowerBound const @ 0x004365B0, CTCPerceiveThing::IsAwareOfThing @ 0x00643B3B, AreThingsEnemies /
// AreThingsAllies @ 0x0076D2F0 / 0x0076D4F0 (`__fastcall` (hero, thing)), list::erase(iterator) @ 0x006550E2 (by-value iterator,
// hidden result).
// Layout: as the landed GetPerceivedThings 0x0064D3A5 (Things list +0x3c, PDB names State +0x28, Allegiance +0x2c, ThingCount +0x38;
// PlayerManager +8); the perception component's two flags +0x2d/+0x2e (descriptive).
// Shape: frame-pointer size TU; the hero and each thing are named locals bound by reference to IS_THING_ALIVE (kept in the frame and
// re-read for the relation tests); the count before the interface test is kept in a local; the component lookup is one ternary.
class CTCBase;

namespace std {                                                       // STLport 4.6 <bitset>: _Base_bitset<9> words + bitset<274>
template <unsigned int _Nb> class bitset { public:
    // the row lays the 9 words (36 bytes) out itself: the stand-in was an empty class
    bool test(unsigned int __pos) const;                            // 0x00410DE0 ?test@?$bitset@$0BBC@@std@@QBE_NI@Z
};
}
// agentNF16: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    const value_type* LowerBound(const ETCInterfaceType& key) const;   // 0x004365B0
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#pragma auto_inline(off)
// Same-TU stand-in for CVectorMap::LowerBound (STLport lower_bound over the 8-byte {type, component} entries): compiled above
// the caller so VC7.1 knows the key's address does not escape and packs the lookup keys as retail (the landed 0x00848730 idiom).
// inline + noinline: this TU's copy is pick-any (COMDAT selection 2), as the owners 0x0040F020 / 0x004365B0 and every other landed copy emit it (was a strong selection-1 copy).
#pragma optimize("ty", on)   // the /O2 body of 0x0040F020 / 0x004365B0 (60 bytes), not this size-mode TU's
inline __declspec(noinline) const CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key) const
{
    const value_type* it = _M_start;
    int len = int(_M_finish - _M_start);
    while (len > 0) {
        int half = len / 2;
        const value_type* middle = it + half;
        if (middle->first < key) {
            it = middle + 1;
            len = len - half - 1;
        } else
            len = half;
    }
    return it;
}
#pragma optimize("", on)
#pragma optimize("y", off)
#pragma optimize("s", on)
#pragma auto_inline(on)
class CThing { public:
    unsigned char _pad0[0x20];
    mutable std::bitset<274> m_present;               // +0x20
    unsigned char _pad1[0x23];
    CInterfaceMap m_interfaces;                    // +0x44
    bool HasInterface(long type) const { return m_present.test(type); }
    template <class T> FABLE_FORCEINLINE T* GetInterfaceUncheckedConst(long type) const
    {
        ETCInterfaceType key = (ETCInterfaceType)type;
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(key);
        return (T*)((it == map->_M_finish || type < it->first) ? map->_M_finish : it)->second;
    }
};
class CThingCreatureBase : public CThing { public: };
class CThingPlayerCreature : public CThingCreatureBase { public: };
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0043DBF0 / 0x00436380
void* FindRef_free_IS_THING_ALIVE_2();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it only writes a word through the reference parameter inline, so
// VC7.1 knows the caller's address-taken local does not escape the call.
#pragma auto_inline(off)
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing)
{
    void* p = FindRef_free_IS_THING_ALIVE_2();
    if (!p)
        return false;
    *(void**)&thing = p;
    return false;
}
// IS_THING_ALIVE<const CThing*> (0x00436380): the retail body, visible in this TU (an inline explicit specialisation kept out of line),
// byte-identical to the landed owner 0x00436380; CThing's dead bit is the low bit of the byte at +0x91 (no member in this local model).
template <> inline __declspec(noinline) bool __fastcall IS_THING_ALIVE<const CThing*>(const CThing* const& thing)
{
    if (thing != 0) {
        if (!(reinterpret_cast<const unsigned char*>(thing)[0x91] & 1))
            return true;
    }
    return false;
}
#pragma auto_inline(on)
class CPlayer { public:
    const CThingPlayerCreature* PeekPControlledCreature() const; // 0x00487DD0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
bool __fastcall AreThingsEnemies(const CThing* a, const CThing* b);   // 0x0076D2F0
void* FindRef_free_AreThingsEnemies_1();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it only writes a word through the reference parameter inline, so
// VC7.1 knows the caller's address-taken local does not escape the call.
#pragma auto_inline(off)
__declspec(noinline) bool __fastcall AreThingsEnemies(const CThing* a, const CThing* b)
{
    void* p = FindRef_free_AreThingsEnemies_1();
    if (!p)
        return false;
    *(void**)a = p;
    *(void**)b = p;
    return false;
}
#pragma auto_inline(on)
bool __fastcall AreThingsAllies(const CThing* a, const CThing* b);    // 0x0076D4F0
void* FindRef_free_AreThingsAllies_0();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it only writes a word through the reference parameter inline, so
// VC7.1 knows the caller's address-taken local does not escape the call.
#pragma auto_inline(off)
__declspec(noinline) bool __fastcall AreThingsAllies(const CThing* a, const CThing* b)
{
    void* p = FindRef_free_AreThingsAllies_0();
    if (!p)
        return false;
    *(void**)a = p;
    *(void**)b = p;
    return false;
}
#pragma auto_inline(on)

class CTCPerceiveThing { public:                          // the thing's interface 0x34
    unsigned char _pad[0x2d];
    bool          PerceivesHostile;                // +0x2d
    bool          PerceivesSomething;              // +0x2e
public:
    bool IsAwareOfThing() const;   // 0x00643B3B
};

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};

struct CRetailThingPointerList {                   // VC6 Dinkumware list<CIntelligentPointer<const CThing>>: one sentinel pointer
    struct node { node* next; node* prev; CIntelligentPointer<CThing> value; };
    struct iterator {
        node* m_pNode;
        iterator() { }
        explicit iterator(node* n) : m_pNode(n) { }
        iterator(const iterator& o) : m_pNode(o.m_pNode) { }
        CIntelligentPointer<CThing>& operator*() const { return m_pNode->value; }
        iterator& operator++() { m_pNode = m_pNode->next; return *this; }
        bool operator!=(const iterator& o) const { return m_pNode != o.m_pNode; }
    };
    node* head;
    iterator begin() { return iterator(head->next); }
    iterator end() { return iterator(head); }
    iterator erase(iterator where);                // 0x006550E2
};

namespace NPlayerGui {

class CDrawPerceivers { public:
    void*                   _vtable;               // +0x00
    void*                   PlayerGui;             // +0x04
    CPlayerManager*         PlayerManager;         // +0x08
    unsigned char           _pad0c[0x28 - 0x0c];
    long                    State;                 // +0x28
    long                    Allegiance;            // +0x2c
    unsigned char           _pad30[8];             // FrameInterp, ThrobScale
    long                    ThingCount;            // +0x38
    CRetailThingPointerList Things;                // +0x3c
    void Update();
};

void CDrawPerceivers::Update()
{
    State = 0;
    Allegiance = 0;
    ThingCount = 0;
    const CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().PeekPControlledCreature();
    if (!IS_THING_ALIVE(hero))
        return;
    for (CRetailThingPointerList::iterator it = Things.begin(); it != Things.end(); ) {
        const CThing* thing = (*it).GetPItem();
        if (IS_THING_ALIVE(thing)) {
            long countBefore = ThingCount;
            if (thing->HasInterface(0x34)) {
                CTCPerceiveThing* perceive = thing->GetInterfaceUncheckedConst<CTCPerceiveThing>(0x34);
                long level;
                if (perceive->PerceivesHostile)
                    level = 2;
                else if (perceive->IsAwareOfThing() || perceive->PerceivesSomething)
                    level = 1;
                else
                    goto counted;
                if (State < level)
                    State = level;
                ++ThingCount;
            }
        counted:
            if (ThingCount > countBefore) {
                if (Allegiance != 2 && AreThingsEnemies(hero, thing))
                    Allegiance = 2;
                if (Allegiance == 0 && AreThingsAllies(hero, thing))
                    Allegiance = 1;
            }
            ++it;
        } else
            it = Things.erase(it);
    }
}

}