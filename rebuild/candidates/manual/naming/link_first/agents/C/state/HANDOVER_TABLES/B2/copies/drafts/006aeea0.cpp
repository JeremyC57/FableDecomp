// CTCRegionFollower::IsCreatureFollowingHeroAcrossRegions(const CThingAICreature& creature) const -- children follow when their creature def allows it; a wife follows only when permitted; summoned creatures and the ghostly sword always follow; otherwise ask the parent's followed component
// Leaf: ?IsCreatureFollowingHeroAcrossRegions@CTCRegionFollower@@QBE_NABVCThingAICreature@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AEEA0, 429 bytes, `ret 4`; Ego_r.pdb ?IsCreatureFollowingHeroAcrossRegions@CTCRegionFollower@@
//   QBE_NABVCThingAICreature@@@Z (the creature is a const CThingAICreature&; the old draft had a CThingCreatureBase pointer).
// Callees: CThingCreatureBase::IsChild const 0x00661F70, CDefClassBase::GetSubDef<CCreatureDef> const 0x00485815, CVectorMap<
//   ETCInterfaceType,CTCBase*>::LowerBound const 0x004365B0 (TCI_WIFE 215, TCI_SUMMONABLE_CREATURE 160, TCI_FOLLOWED 188),
//   CTCWife::IsMarriedToThePlayer const 0x006CEC80, CCharString ctor/dtor 0x0099EBF0/0x0099EAE0, CThing::GetDefName const
//   0x004C7CC0, CDefStringTable::GetStringAsCharArray const 0x009D49F0 (GDefStringTable 0x013CA828), _stricmp 0x00BFEBA8,
//   CTCFollowed::IsCreatureValidFollower(CThing*, bool*) 0x006D4E60.
// Fix (chunk 759): the three component lookups are the PeekTC(ETCInterfaceType, T**) const shape over the real engine/CVectorMap.h
//   (key copied into a local, explicit LowerBound / end() test, the header's same-TU noinline LowerBound); with that the eax/ecx/edx
//   rotation of the old HasTC + GetTC form (7 diff lines) is gone. GetSubDef<CCreatureDef> is the shared body of
//   engine/CDefinitionManager.h: an external declaration splits the def
//   release into two blocks (21 diff lines). CCharString is fable_string.h (GetAsCharArray, NullChar 0x0129AAF4).
#include "fable_compiler.h"
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#define FABLE_RETAIL_CDEFSTRINGTABLE_ASCHARARRAY
#define FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE   // retail compares with _stricmp, expanded here
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
extern "C" int __cdecl _stricmp(const char* a, const char* b);   // 0x00BFEBA8
#include "engine/CDefString.h"
inline bool CDefString::EqualsCaseInsensitive(const CCharString& text) const   // the text of 0x006AEB10, expanded here
{
    return _stricmp(GDefStringTable.GetStringAsCharArray(TablePos), text.GetAsCharArray()) == 0;
}
class CTCBase { public: virtual ~CTCBase(); };
class CThing;
class CThingCreatureBase;
class CTCWife : public CTCBase { public:                                        // interface 0xD7
    unsigned char _pad04[0x1c - 0x04];
    bool PermittedToRegionFollow;                       // +0x1c
    bool IsMarriedToThePlayer() const;                  // 0x006CEC80
};
class CTCSummonableCreature : public CTCBase { public:                          // interface 0xA0
    unsigned char _pad04[0x10 - 0x04];
    bool HasBeenSummoned;                               // +0x10
};
// Naming (NF480 gen, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x006D4E60 ?IsCreatureValidFollower@CTCFollowed@@QBE_NABVCThingAICreature@@PA_N@Z (was ?IsCreatureValidFollower@CTCFollowed@@QAE_NPAVCThing@@PA_N@Z)
class CThingAICreature;
class CTCFollowed : public CTCBase { public:                                    // interface 0xBC
    bool IsCreatureValidFollower(CThingAICreature const&, bool*) const;   // 0x006D4E60
};
class CThing {
public:
    unsigned char  _pad00[0x20];
    std::bitset<274> UsingComponents;               // +0x20
    CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > Components;   // +0x44
    unsigned char  _pad54[0x70 - 0x54];
    CDefClassBase* PDef;                            // +0x70
    bool HasTC(ETCInterfaceType type) const { return UsingComponents.test(type); }
    template<class T> FABLE_FORCEINLINE bool PeekTC(ETCInterfaceType id, T** ptc) const
    {
        if (HasTC(id)) {
            ETCInterfaceType type = id;
            const CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >* map = &Components;
            const std::pair<ETCInterfaceType, CTCBase*>* it = map->LowerBound(type);
            if (it == map->end() || id < it->first)
                it = map->end();
            *ptc = static_cast<T*>(it->second);
            return true;
        }
        return false;
    }
    CDefString GetDefName() const;                  // 0x004C7CC0
};
class CThingCreatureBase : public CThing {
public:
    bool IsChild() const;                           // 0x00661F70
};
class CThingAICreature : public CThingCreatureBase { };
class CTCRegionFollower { public:
    virtual void v00();
    CThing* ParentThing;                            // +0x04 (CTCBase)
    bool IsCreatureFollowingHeroAcrossRegions(const CThingAICreature& creature) const;
};

bool CTCRegionFollower::IsCreatureFollowingHeroAcrossRegions(const CThingAICreature& creature) const
{
    if (creature.IsChild()) {
        CDefPointer<const CCreatureDef> def;
        creature.PDef->GetSubDef(&def);
        if (!def.IsNull() && def->ChildThatCanRegionFollow)
            return true;
        return false;
    }
    CTCWife* wife;
    if (creature.PeekTC(TCI_WIFE, &wife)) {
        if (wife->IsMarriedToThePlayer() && !wife->PermittedToRegionFollow)
            return false;
    }
    CTCSummonableCreature* summonable;
    if (creature.PeekTC(TCI_SUMMONABLE_CREATURE, &summonable)) {
        if (summonable->HasBeenSummoned)
            return true;
    }
    if (creature.GetDefName().EqualsCaseInsensitive("GHOSTLY_SWORD"))
        return true;
    CTCFollowed* followed;
    ParentThing->PeekTC(TCI_FOLLOWED, &followed);
    return followed->IsCreatureValidFollower(*reinterpret_cast<CThingAICreature const*>(const_cast<CThingAICreature*>(&creature)), 0);
}