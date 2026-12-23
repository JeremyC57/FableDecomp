// NGraphicAppearance::CTCGraphicAppearance::ClearMeshEffect(void* owner) -- remove the mesh effect registered by the owner, first clearing it from the appearance of every carried thing it spread to (weapons only when it affects weapons), then re-render
// Leaf: ClearMeshEffect
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
//
// Retail 0x004BFE20, 320 bytes incl. padding (`ret 4`). Ego_r.pdb `?ClearMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@
// QAEXPAX@Z`.
// Callees: the MeshEffects map's find(const key&) @ 0x004C3760 (iterator by hidden pointer; the
// STLport member template, its body visible so VC7.1 knows the key's address does not escape), CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (inlined out-parameter
// GetInterface with the end/hit ternary in the store: CTCCarrying type 0x46, the carried thing's CTCGraphicAppearance type
// 0x5B; the weapon test is type 0x48, `test dh,1`), CTCCarrying::GetAllCarriedThings @ 0x006A2220, itself recursively, free
// @ 0x00BFEA14, the map's erase(iterator) @ 0x004C4C70 (iterator by value, built in its argument slot),
// CThing::AddToRenderList @ 0x004C7AC0.
// Layout: retail CTCGraphicAppearance MeshEffects +0x0c (STLport map: header-node pointer first), ParentThing +0x04,
// UpdatePrimitiveReasons +0x58; the map node holds the key at +0x10 and CMeshEffectPriorityEntry at +0x14
// (EffectsCarriedItems +0x1c, EffectsWeapons +0x1d), as the landed InheritMeshEffectsFromCarrier 0x004C0430.
// Shape: the SetLightingChannel (0x004BFB40) carried-thing walk, guarded by the found entry's EffectsCarriedItems and
// re-reading the iterator (a frame local) for the weapons flag each pass; the iterator class has a user copy ctor so the
// erase argument is built in its stack slot (`push ecx ; mov eax,esp ; mov [eax],ebp`).
extern "C" void __cdecl free(void* p);                      // 0x00BFEA14

class CTCBase;

#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE   // the find's body visible but called out of line (0x004C3760)
#define FABLE_RETAIL_STLP_TREE_ERASE                           // erase(iterator) 0x004C4C70, declared only
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"                // std::vector<CThing*> (STLport 4.6, 12 bytes)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;


class CTCCarrying { public:
    void GetAllCarriedThings(std::vector<CThing*>& things) const;   // 0x006A2220
};

namespace NGraphicAppearance {

class CTCGraphicAppearance { public:
    struct CMeshEffectPriorityEntry {
        void*         PEffect;                              // +0x0 CIVCountedPointer<CEngineMeshEffect>
        long          Priority;                             // +0x4 EAppearanceMeshEffectPriority
        bool          EffectsCarriedItems;                  // +0x8
        bool          EffectsWeapons;                       // +0x9
        bool          InheritedFromCarrier;                 // +0xa
    };
    typedef std::map<void*, CMeshEffectPriorityEntry> CMeshEffectMap;   // Ego_r.pdb MeshEffects (12 bytes in retail)

    void*          __vftable;                               // +0x00 (CTCBase)
    CThing*        ParentThing;                             // +0x04
    unsigned char  _pad08[0x0c - 0x08];
    CMeshEffectMap MeshEffects;                             // +0x0c
    unsigned char  _pad18[0x58 - 0x18];
    unsigned char  UpdatePrimitiveReasons;                  // +0x58
    void ClearMeshEffect(void* owner);
};

void CTCGraphicAppearance::ClearMeshEffect(void* owner)
{
    CMeshEffectMap::iterator it = MeshEffects.find(owner);
    if (it != MeshEffects.end()) {
        CTCCarrying* carrying;
        if (it->second.EffectsCarriedItems && ParentThing->GetTC(TCI_CARRYING, &carrying)) {
            std::vector<CThing*> carried;
            carrying->GetAllCarriedThings(carried);
            for (unsigned int i = 0; i < carried.size(); ++i) {
                CThing* thing = carried[i];
                CTCGraphicAppearance* appearance;
                if ((it->second.EffectsWeapons || !thing->HasTC(TCI_WEAPON)) && thing->GetTC(TCI_GRAPHIC_APPEARANCE_NEW, &appearance))
                    appearance->ClearMeshEffect(owner);
            }
        }
        MeshEffects.erase(it);
    }
    ParentThing->AddToRenderList();
    UpdatePrimitiveReasons |= 4;
}

}
