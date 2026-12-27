// CCreatureAction_ShowTrophy::PerformAction() -- while the trophy is alive: kills a living emitter, starts the effect SHOW_TROPHY_HELD_ALOFT at the weapon dummy of
//   the creature and tells the component of the trophy
// Leaf: ?PerformAction@CCreatureAction_ShowTrophy@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008455C0, 641 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Slot 3 of the class tables 0x0125F7B4 (CCreatureAction_ShowTrophy) and 0x0125F9F4 (CCreatureAction_ShowToSheatheTrophy).
// Callees: CTCTrophy::OnShowTrophyPerformAction 0x006DE8C0, CThing::Kill 0x004C9B80, CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580,
//   CSpecialEffectsDef::GetEffectFromString 0x00669D30, CTCDParticleEmitter::Create 0x006E0880 and AttachToThing 0x006E0BE0, CTCGraphicAppearance::GetDummyObject
//   0x004C08C0.
// Class table in the object: CIntelligentPointer<CThing> 0x01238C6C, of the pointer value that an assignment makes.
#define FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCTrophy.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CCreatureAction_ShowTrophy.h"

extern const CCharString PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;          // 0x013BAC30

void CCreatureAction_ShowTrophy::PerformAction()
{
    if (IS_THING_ALIVE(PTrophyBeingShown)) {
        if (IS_THING_ALIVE(PEmitter))
            PEmitter->Kill(true);
        CDefPointer<const CSpecialEffectsDef> effects;
        long effect_id = 0;
        if (PCreature.Get() && PCreature->GetPBaseDef()->GetSubDef(&effects) && effects->GetEffectFromString("SHOW_TROPHY_HELD_ALOFT", effect_id)) {
            C3DVector position = PCreature->GetPos();
            CRightHandedSet orientation;
            PCreature->GetTCGraphicAppearance()->GetDummyObject("WEAPON_FOCUS_01", 0, 0, position, orientation, 1.0f);
            CThing* effect = CTCDParticleEmitter::Create(effect_id, position, false);
            if (effect) {
                PEmitter = effect;
                CTCDParticleEmitter* emitter;
                if (PEmitter->GetTC(TCI_PARTICLE_EMITTER, &emitter))
                    emitter->AttachToThing(*PCreature, 10, PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME, 0, 0.0f);
            }
        }
        CTCTrophy* trophy;
        PTrophyBeingShown->GetTC(TCI_TROPHY, &trophy);
        trophy->OnShowTrophyPerformAction(*PCreature);
    }
}
