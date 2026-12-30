// NGraphicAppearance::CTCGraphicAppearance::ClearMeshEffect(void* owner) -- remove the mesh effect registered by the owner, first clearing it from the appearance of every carried thing it spread to (weapons only when it affects weapons), then re-render
// Leaf: ?ClearMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
//
// Retail 0x004BFE20, 320 bytes incl. padding (`ret 4`). Ego_r.pdb `?ClearMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@
// QAEXPAX@Z`.
// Callees: the MeshEffects tree's member template find<void*>(void* const&) @ 0x004C3760 (iterator by hidden pointer), CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (inlined out-parameter
// GetInterface with the end/hit ternary in the store: CTCCarrying type 0x46, the carried thing's CTCGraphicAppearance type
// 0x5B; the weapon test is type 0x48, `test dh,1`), CTCCarrying::GetAllCarriedThings @ 0x006A2220, itself recursively, free
// @ 0x00BFEA14, the map's erase(iterator) @ 0x004C4C70 (iterator by value, built in its argument slot),
// CThing::AddToRenderList @ 0x004C7AC0.
// Layout: retail CTCGraphicAppearance MeshEffects +0x0c (STLport map: header-node pointer first), ParentThing +0x04,
// UpdatePrimitiveReasons +0x58; the map node holds the key at +0x10 and CMeshEffectPriorityEntry at +0x14
// (EffectsCarriedItems +0x1c, EffectsWeapons +0x1d), as the landed InheritMeshEffectsFromCarrier 0x004C0430.
// Model: shared engine/NGraphicAppearance_CTCGraphicAppearance.h, engine/CTCCarrying.h and stlport/fable_map.h.
//   FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE keeps find a call while its body stays visible: the compiler then knows that
//   the key's address does not escape and keeps the owner argument in a register across the loop, as Fable.exe does.
// Shape: the SetLightingChannel (0x004BFB40) carried-thing walk, guarded by the found entry's EffectsCarriedItems and
// re-reading the iterator (a frame local) for the weapons flag each pass; the iterator has a declared copy constructor, so the
// erase argument is built in its stack slot (`push ecx ; mov eax,esp ; mov [eax],ebp`).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HIGHLIGHT
#define FABLE_RETAIL_CTCCARRYING_ALLCARRIED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCCarrying.h"

namespace NGraphicAppearance {

void CTCGraphicAppearance::ClearMeshEffect(void* owner)
{
    std::map<void*, CMeshEffectPriorityEntry>::iterator it = MeshEffects.find(owner);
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
