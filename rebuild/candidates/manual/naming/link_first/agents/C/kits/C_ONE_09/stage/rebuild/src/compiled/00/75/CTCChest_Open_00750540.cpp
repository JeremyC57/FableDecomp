// CTCChest::Open() -- open a shut chest: mark it open, force frame updates, persist it when the def asks, spawn and attach the def's open particle effect, then stop the hero pushing it
// Leaf: ?Open@CTCChest@@QAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail 0x00750540, 384 bytes, `ret`.
// Callees: CWideString() 0x0099AED0 / ~CWideString 0x0099B510 (an unused local), CDefClassBase::GetSubDef<CChestDef>
// 0x0074F7D0 (same TU: a stand-in body is given), CThing::SetForceFrameUpdate(bool) 0x004C7C60,
// CThing::SetAsGameStatePersisted(bool) 0x004C7880, CThing::GetPos 0x004C73D0, CreateEffectThing(long, const C3DVector*,
// bool) 0x006E0880 (`__fastcall`), CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor 0x00A01B10/0x00A01B50/0x00A01B90/
// 0x00A01C10 (vtable 0x01238C6C), CCharString(const char*, long) 0x0099EBF0 ("" 0x0122D70E) / ~ 0x0099EAE0,
// CTCDParticleEmitter::AttachToThing 0x006E0BE0 / SetAlwaysUpdate(bool) 0x006E0590 / SetEmitterOrientation 0x006E0480,
// the thing physics' slot 72 (+0x120, the orientation), CTCChest::SetPushableByHero(bool) 0x007504E0; the def's slot 1.
// Layout: Ego_r.pdb CTCChest - 4 (ChestOpener COpenCloseHelper flags +0x1C..+0x1F, ChestOpen +0x30, POpenParticle +0x31,
// packed); CChestDef PersistOnOpening +0x25, OpenParticleEffect +0x28; CThing physics +0x60, def +0x70, PTCDriver +0x5C
// (interface 0x4B), flag byte +0x92, dead flag +0x91.
// Shape: the chest def's out CDefPointer (zeroed after the thing def is read) is released by its inline dtor, register-held
// thanks to the same-TU GetSubDef stand-in, which also frees its slot for the intelligent-pointer and "" temporaries; the
// emitter is `T* p = 0; if (HasTC) p = PTCDriver;` on one GetPItem result (landed CTCResurrectionItem::OnItemUsed 0x007F04C0
// model); the opener flags are set through an inline COpenCloseHelper member (written directly they sink below the
// SetForceFrameUpdate argument push); IS_THING_ALIVE is `__forceinline`.
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x0074F7D0 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHESTDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCHESTDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCCHEST_MEMBERS
#define FABLE_RETAIL_CTCCHEST_SETTARGETABLE_ONE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCDRIVERBASE
#define FABLE_RETAIL_CTHING_LEVELPERSISTENCE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CChestDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCChest.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/ThingAlive.h"

void CTCChest::Open()
{
    if (ChestOpen)
        return;
    CWideString unused;
    CDefPointer<const CChestDef> def;
    if (ParentThing->PeekBaseDef().GetSubDef(&def)) {
        ChestOpen = true;
        ChestOpener.Open();
        ParentThing->SetForceFrameUpdate(true);
        if (def->PersistOnOpening) {
            ParentThing->SetAsLevelPersistent(true);
            ParentThing->SetAsGameStatePersisted(true);
        }
        if (def->OpenParticleEffect > 0) {
            POpenParticle = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(def->OpenParticleEffect, ParentThing->GetPos(), false));
            if (IS_THING_ALIVE(POpenParticle)) {
                CTCDParticleEmitter* emitter = 0;
                POpenParticle->GetTCDriver(&emitter);
                emitter->AttachToThing(*ParentThing, 1, "", 0, 0.0f);
                emitter->SetAlwaysUpdate(true);
                emitter->SetEmitterOrientation(ParentThing->GetPhysicsTC()->GetRHSet());
            }
        }
        SetTargetable(false);
    }
}
