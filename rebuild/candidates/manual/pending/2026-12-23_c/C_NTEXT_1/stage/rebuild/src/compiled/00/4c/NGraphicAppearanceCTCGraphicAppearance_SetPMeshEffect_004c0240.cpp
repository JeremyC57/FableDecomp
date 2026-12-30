// NGraphicAppearance::CTCGraphicAppearance::SetPMeshEffect(..) -- gives the mesh an effect on behalf of an owner, or takes it away when there is none; the things carried get it too when asked
// Leaf: ?SetPMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXV?$CIVCountedPointer@VCEngineMeshEffect@@@@_N11W4EAppearanceMeshEffectPriority@2@PAX@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004C0240, 485 bytes.
// Callees: ClearMeshEffect 0x004BFE20, the operator[] of the map 0x004C5B90, the LowerBound of the component map 0x0040F020,
// CTCCarrying::GetAllCarriedThings 0x006A2220, CThing::AddToRenderList 0x004C7AC0, itself for each thing carried.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCCARRYING_ALLCARRIED
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MESHEFFECT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HIGHLIGHT
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCCarrying.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

namespace NGraphicAppearance {

// FableWin.pdb 0x01D07550: the constructor makes only the counted pointer; retail expands it here.
inline CTCGraphicAppearance::CMeshEffectPriorityEntry::CMeshEffectPriorityEntry()
{
}

void CTCGraphicAppearance::SetPMeshEffect(CIVCountedPointer<CEngineMeshEffect> effect, bool effects_carried_items, bool effects_weapons,
                                          bool inherited_from_carrier, EAppearanceMeshEffectPriority priority, void* owner)
{
    if (effects_weapons || !ParentThing->HasTC(TCI_WEAPON)) {
        if (effect.IsNull())
            ClearMeshEffect(owner);
        CMeshEffectPriorityEntry entry;
        entry.PEffect = effect;
        entry.Priority = priority;
        entry.EffectsCarriedItems = effects_carried_items;
        entry.EffectsWeapons = effects_weapons;
        entry.InheritedFromCarrier = inherited_from_carrier;
        MeshEffects[owner] = entry;
    }
    CTCCarrying* carrying;
    if (effects_carried_items && ParentThing->GetTC(TCI_CARRYING, &carrying)) {
        std::vector<CThing*> carried;
        carrying->GetAllCarriedThings(carried);
        for (unsigned long i = 0; i < carried.size(); ++i) {
            CThing* thing = carried[i];
            CTCGraphicAppearance* appearance;
            if ((effects_weapons || !thing->HasTC(TCI_WEAPON)) && thing->GetTC(TCI_GRAPHIC_APPEARANCE_NEW, &appearance))
                appearance->SetPMeshEffect(effect, effects_carried_items, effects_weapons, true, priority, owner);
        }
    }
    ParentThing->AddToRenderList();
    UpdatePrimitiveReasons |= 4;
}

}
