// CCreatureAction_Undress::PerformAction() -- take every type-2 appearance modifier the creature wears whose object def's appearance-modifier sub def is removable, then for each (last first) take it off and drop the item as a thing at the head position, offset by a random +-0.2 in X/Y, and give it that offset (with 0.15 up) as its velocity
// Leaf: ?PerformAction@CCreatureAction_Undress@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00846410, length 580 bytes, plain `ret` (virtual).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020, malloc (CRT
//          import thunk) @ 0x00BFEA0E, CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierList(list<long>&,
//          EHeroAttachableAppearanceModifierType) const @ 0x00706800 / RemoveAppearanceModifier(long) @ 0x00706370, CCreatureActionBase::GetPDefinitionManager
//          @ 0x00692910 / GetPWorld @ 0x00692940 / GetPlayer @ 0x00692930, CDefinitionManager::GetDef(long,
//          CDefPointer*) @ 0x0042B040, CDefClassBase::GetSubDef(CDefPointer*) @ 0x0057FF92, CWorld random seed
//          @ 0x0049D810, GFFloatRandom @ 0x004978A0 (__fastcall), free @ 0x00BFEA14, CCharString @ 0x0099EBF0 / ~
//          @ 0x0099EAE0, CThingCreatureBase::GetHeadPos(bool) @ 0x00661B40, CThingObject::Create @ 0x00703210
//          (__fastcall), thing velocity setter @ 0x006A4DC0, ~list<long> @ 0x0042AB73.
// Name fix (agentNF 2026-11-10): the worn list is the shared STLport 4.6 list<long>; ~_List_base 0x0042AB73, GetAppearanceModifierList
//   0x00706800 and RemoveAppearanceModifier 0x00706370 bound under their PDB spellings (were ??1CLongList@@, GetModifiers(CLongList&),
//   AddAppearanceModifier_00706370; names: Ego_r/FableWin name sets, landed 0x005B4EBA / 0x007066A0 bindings).
// Shape: GetDef/GetSubDef have their real bodies visible (engine/CDefinitionManager.h, size mode as their homes; the out pointer does not escape), so the def pointers stay
//   in ebp/ebx across loop 1 (ebx is pushed around that loop only). The STLport list<long> ctor zero-inits its node
//   member, then links a fresh 12-byte sentinel through a local before storing it. The item offset is a 12-byte
//   C3DVector with only X/Y assigned (keeps retail's frame); the name, player, offset and position live in a block of
//   their own so the "" CCharString dies right after Create.
// agentNF164 (q5102): CCreatureActionBase::GetWorld 0x00692940 takes its PDB spelling ?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ (Ego_r.pdb +
//   FableWin.pdb protected, CWorld& return), respelled in place on this row's local CCreatureActionBase (was
//   ?GetPWorld@CCreatureActionBase@@QBEPAUCRandomSource@@XZ, cast to CWorld* at each use; the casts are gone).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY   // the copy of GetDef<CThingObjectDef> is its home 0x0042B040
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY   // the copy of GetSubDef<CAppearanceModifierDef> is its home 0x0057FF92
#define FABLE_RETAIL_CDEFPOINTER_CAPPEARANCEMODIFIERDEF_SETDYNAMICCAST_SIZE_BODY   // 0x00592E9E
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_POPBACK
#include "stlport/fable_containers.h"   // malloc 0x00BFEA0E / free 0x00BFEA14 (MSVCR71 import thunks) through allocator<_List_node<long> >
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CGameDefinitionManager.h"
class C3DVector { public:
    float X, Y, Z;
    C3DVector() { }
    C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) { }
};

class CRightHandedSet;
inline C3DVector operator+(const C3DVector& a, const C3DVector& b) { return C3DVector(b.X + a.X, b.Y + a.Y, a.Z); }
float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0

// STLport 4.6 list<long> (stlport/fable_containers.h): the constructor is expanded here, the _List_base destructor is called out of
// line (??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ 0x0042AB73): declared as an explicit specialisation, no body.
template<> std::_List_base<long, std::allocator<long> >::~_List_base();

class CWorld { public:
    unsigned long* GetWorldSeed() const;   // 0x0049D810 (Ego_r.pdb ?GetWorldSeed@CWorld@@QBEPAKXZ)
};
struct CRandomSource {
};
class CWorld;
class CPlayer { public:
    unsigned char _pad00[0x28];
    long          ID;                                        // +0x28
};
#define FABLE_RETAIL_CTHINGPHYSICAL_APPLYACCELERATION   // CX1: Ego_r.pdb / FableWin.pdb ?ApplyAcceleration@CThingPhysical@@QAEXABVC3DVector@@@Z (0x006A4DC0), the shared header
#include "engine/CThingPhysical.h"
class CThingObject { public:
    static CThingObject* __fastcall Create(long defIndex, const C3DVector& position, long player, const CRightHandedSet* orientation,
                                           unsigned long flags, const CCharString& name);   // 0x00703210 (Ego_r/FableWin ?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z)
};

enum EHeroAttachableAppearanceModifierType { };      // Ego_r enum (value 2 used here)
class CTCHeroAttachableAppearanceModifiers { public:
    void GetAppearanceModifierList(std::list<long>& out, EHeroAttachableAppearanceModifierType type) const;   // 0x00706800
    void RemoveAppearanceModifier(long def);                 // 0x00706370
};
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                          // +0x20
    CInterfaceMap m_interfaces;                              // +0x44
    FABLE_FORCEINLINE CTCBase* FindTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return it->second;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)(it == map->end() || interfaceType < it->first ? map->end() : it)->second;
            return true;
        }
        return false;
    }
    FABLE_FORCEINLINE bool HasTC(long interfaceType) const
    {
        return (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) != 0;
    }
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
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00692910 ?PeekDefinitionManager@CCreatureActionBase@@IBEABVCGameDefinitionManager@@XZ (was ?GetPDefinitionManager@CCreatureActionBase@@QBEPAVCDefinitionManager@@XZ)
class CGameDefinitionManager;
struct CCreatureAction_Undress;
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char           _pad04[4];
    CIntelligentPointer<CThing> PCreature;                       // +0x08
    CThing* GetCreature() const { return PCreature.GetPItem(); }
protected:
    // NF155 (q4745 follow-up): Ego_r.pdb 0x00519290 + FableWin.pdb 0x01DB6430 ?GetPlayer@CCreatureActionBase@@IAEAAVCPlayer@@XZ (protected,
    // returns a reference; out of line at 0x00692930, the self row re-ported in the same hand-back).
    CPlayer& GetPlayer();                                    // 0x00692930
    CWorld& GetWorld();                                      // 0x00692940 (Ego_r / FableWin protected IAE; NF164 q5102)
public:
 protected: CGameDefinitionManager const& PeekDefinitionManager() const; public: friend struct ::CCreatureAction_Undress; };
struct CCreatureAction_Undress : CCreatureActionBase {
    virtual void PerformAction();
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00661B40 ?GetHeadPos@CThingCreatureBase@@QBE?AVC3DVector@@_N@Z (was ?GetHeadPos@CThing@@QAE?AVC3DVector@@_N@Z)
class CThingCreatureBase { public: C3DVector GetHeadPos(bool) const; };
void CCreatureAction_Undress::PerformAction()
{
    CTCHeroAttachableAppearanceModifiers* modifiers;
    if (!GetCreature()->GetInterface(&modifiers, 0x5e))
        return;
    std::list<long> worn;
    modifiers->GetAppearanceModifierList(worn, (EHeroAttachableAppearanceModifierType)2);
    for (std::list<long>::iterator it = worn.begin(); it != worn.end(); ) {
        CDefPointer<const CThingObjectDef> def;
        CDefPointer<const CAppearanceModifierDef> modifier;
        if (((CDefinitionManager*)(&reinterpret_cast<const CCreatureActionBase*>(this)->PeekDefinitionManager()))->GetDef(*it, &def) && def->GetSubDef(&modifier) && !modifier->IsRemoveable)
            it = worn.erase(it);
        else
            ++it;
    }
    while (!worn.empty()) {
        long item = worn.back();
        modifiers->RemoveAppearanceModifier(item);
        C3DVector velocity;
        velocity.X = 0.2f - GFFloatRandom(0.4f, GetWorld().GetWorldSeed());
        velocity.Y = 0.2f - GFFloatRandom(0.4f, GetWorld().GetWorldSeed());
        velocity.Z = 0.15f;
        CThingObject* thing;
        {
            CCharString name("");
            long player = GetPlayer().ID;
            C3DVector offset;
            offset.X = velocity.X;
            offset.Y = velocity.Y;
            C3DVector position = reinterpret_cast<const CThingCreatureBase*>(GetCreature())->GetHeadPos(true) + offset;
            thing = CThingObject::Create(item, position, player, 0, 0, name);
        }
        if (thing)
            reinterpret_cast<CThingPhysical*>(thing)->ApplyAcceleration(velocity);
        worn.pop_back();
    }
}