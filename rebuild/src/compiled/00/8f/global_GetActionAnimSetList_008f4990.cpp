// GetActionAnimSetList(vector<CAnimSet*>& anim_set_list, CThingCreatureBase& creature, long action) -- collect the creature's anim sets playing the given action: for a combination anim every combination set (type 1) whose first anim is the action, otherwise the main anim set when it plays the action as a type-1 set
// Leaf: ?GetActionAnimSetList@?A0x12e81ffb@@YIXAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F4990, 272 bytes incl. int3 padding, /Gr `__fastcall` (list in ecx,
//   creature in edx, action on the stack), `ret 4`.
// Identity: FableWin/Ego_r PDB, anonymous namespace (two TUs carry a copy):
//   `?GetActionAnimSetList@?A0x...@@YIXAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@AAVCThingCreatureBase@@J@Z`;
//   the FableWin image places CAnimSet::GetAnimIndex() const and CAnimSet::GetType() const right after it.
// Callees: CTCAnimationComplex::GetAnimation() 0x0070B460 (returns the CAnimateThing& at +0xC; catalog
//   "DrawGetEnvironment"), CThingCreatureBase::IsAnimCombinationAnim(long) 0x00662820, CAnimateThing::
//   GetAllCombinationAnimsFromType(long, vector<CAnimSet*>&) 0x0070D0A0, vector<CAnimSet*>::_M_insert_overflow 0x0066C3F0
//   (inlined push_back's grow path), vector<CAnimSet*>::push_back 0x0066C4D0 (the second push_back stays out of line),
//   free 0x00BFEA14 (the local vector's storage).
// Layout: CThing interface bitset +0x20 (type 0x5A = CTCAnimationComplex: word 2 bit 26), interface map +0x44; retail
//   CAnimSet (Ego_r with 12-byte STLport vectors): Anims vector<short> +4, Type +0x50; CAnimateThing starts with
//   CurrentAnim.MainAnimSet.
// Shape: `if (creature.HasTC(0x5A)) complex = GetTC(0x5A);` into an otherwise unset pointer (the absent path reads the
//   dead `action` slot; the out-pointer lookup form adds `mov ecx,eax`), GetAnimation, then
//   `if (creature.IsAnimCombinationAnim(action))` a local vector filled by
//   GetAllCombinationAnimsFromType(1, ...) and walked with a named `CAnimSet*` (address taken by push_back, homed in the
//   dead `action` slot, which the __true_type temporary shares); else the main anim set by address.
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:                                      // CVectorMap<ETCInterfaceType, CTCBase*> {first, last}
    typedef std::pair<ETCInterfaceType, CTCBase*> SEntry;
    SEntry* first;                                          // +0x00
    SEntry* last;                                           // +0x04
    SEntry* LowerBound(const ETCInterfaceType& type);                   // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CAnimSet {                                            // retail 0x54 bytes
public:
    long                 UpdateMode;                        // +0x00
    std::vector<short>   Anims;                             // +0x04
    unsigned char        _pad10[0x50 - 0x10];
    unsigned char        Type;                              // +0x50
    long GetAnimIndex() const { return Anims[0]; }
    long GetType() const { return Type; }
};

class CAnimateThing {
public:
    CAnimSet MainAnimSet;                                   // +0x00 CurrentAnim.MainAnimSet
    void GetAllCombinationAnimsFromType(long type, std::vector<CAnimSet*>& out);   // 0x0070D0A0
};

class CTCAnimationComplex {                                 // interface type 0x5A
public:
    CAnimateThing& GetAnimation();                          // 0x0070B460
};

class CThing {
public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                         // +0x20 UsingComponents bitset
    CInterfaceMap m_interfaces;                             // +0x44 Components
    bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE CTCBase* GetTC(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::SEntry* it = map->LowerBound(key);
        CInterfaceMap::SEntry* end = map->last;
        return (it == end || type < it->first ? end : it)->second;
    }
};

class CThingCreatureBase : public CThing {
public:
    bool IsAnimCombinationAnim(long action) const;          // 0x00662820 (PDB: const)
};

namespace {
void __fastcall GetActionAnimSetList(std::vector<CAnimSet*>& anim_set_list, CThingCreatureBase& creature, long action);
}

void GetActionAnimSetList_Use(std::vector<CAnimSet*>& anim_set_list, CThingCreatureBase& creature, long action)
{
    GetActionAnimSetList(anim_set_list, creature, action);
}

namespace {
void __fastcall GetActionAnimSetList(std::vector<CAnimSet*>& anim_set_list, CThingCreatureBase& creature, long action)
{
    CTCAnimationComplex* complex;
    if (creature.HasTC(0x5a))
        complex = (CTCAnimationComplex*)creature.GetTC(0x5a);
    CAnimateThing& animator = complex->GetAnimation();
    if (creature.IsAnimCombinationAnim(action)) {
        std::vector<CAnimSet*> combination_anims;
        animator.GetAllCombinationAnimsFromType(1, combination_anims);
        for (std::vector<CAnimSet*>::iterator it = combination_anims.begin(); it != combination_anims.end(); ++it) {
            CAnimSet* anim_set = *it;
            if (anim_set->GetAnimIndex() == action)
                anim_set_list.push_back(anim_set);
        }
    }
    else {
        CAnimSet& main_set = animator.MainAnimSet;
        if (main_set.GetAnimIndex() == action && main_set.GetType() == 1)
            anim_set_list.push_back(&main_set);
    }
}
}