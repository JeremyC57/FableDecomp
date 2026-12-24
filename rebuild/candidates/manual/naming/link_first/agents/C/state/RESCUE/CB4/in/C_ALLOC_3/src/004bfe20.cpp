// NGraphicAppearance::CTCGraphicAppearance::ClearMeshEffect(void* owner) -- remove the mesh effect registered by the owner, first clearing it from the
//   appearance of every carried thing it spread to (weapons only when it affects weapons), then re-render
// Leaf: ?ClearMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BFE20, 320 bytes incl. padding, `ret 4`. Ego_r.pdb and FableWin.pdb have the name.
// Callees: the MeshEffects map's find 0x004C3760 and erase(iterator) 0x004C4C70, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (GetTC),
//   CTCCarrying::GetAllCarriedThings 0x006A2220, itself, free 0x00BFEA14, CThing::AddToRenderList 0x004C7AC0.
// Shape: retail's compiler saw the body of the map's find (the owner stays in a register across the loop), so find is visible and kept out of line
//   (FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE). The weapons flag is read again through the iterator in each pass.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HIGHLIGHT
#include "engine/ETCInterfaceType.h"
#include "engine/CRGBColour.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

class CTCCarrying { public:
    void GetAllCarriedThings(std::vector<CThing*>& things) const;   // 0x006A2220
};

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
