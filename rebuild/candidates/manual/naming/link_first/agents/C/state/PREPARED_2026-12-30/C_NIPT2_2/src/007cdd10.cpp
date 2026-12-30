// Leaf: ?Reset@CTCBurntEffect@@QAEXXZ
// Global: 0x01375550 is the protected static long CMainGameComponent::ConstantFPS, read through the inline static accessor GetConstantFPS().
// CTCBurntEffect::Reset() -- restart the burn: zero CurTime, scale the def's fade times by the frame rate, and if the
// def's "SINGE_EFFECT" sub-def names an effect type, create three effect things at the owner, attach their particle emitters
// (two global helper names on attach type 10, "" on type 8) and keep all three in Effects
// Retail 0x007CDD10, 0x2CF bytes. Callees: __ftol2 0x00BFEA70; CThing::GetPos 0x004C73D0;
// CDefClassBase::GetSubDef 0x00669580; CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0;
// GetEffectFromString 0x00669D30; CTCDParticleEmitter::Create 0x006E0880 (static, __fastcall); CVectorMap::LowerBound 0x0040F020
// (inlined GetTC 0x4b); CTCDParticleEmitter::AttachToThing 0x006E0BE0; CBaseIntelligentPointer() 0x00A01B10 /
// SetPItem 0x00A01B90 / ~CBaseIntelligentPointer 0x00A01C10; vector<CIntelligentPointer<CThing>>::push_back 0x004AD520.
// Layout: the landed CTCBurntEffect ctor 0x007CDFE0 (PDef +0x0c, CurTime +0x10, fade times +0x14..+0x1c, Effects +0x20).
// Globals: 0x013BAC30 PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME and 0x013BAC34 SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME, both
//   const CCharString (Ego_r.pdb and FableWin.pdb, public records and the names of their initializers).
// Out-of-line callees: CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580 keeps its shared body visible (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE),
//   and so does CSpecialEffectsDef::GetEffectFromString 0x00669D30 (FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CSPECIALABILITIESBURNTEFFECTDEF_CLASS
#define FABLE_RETAIL_CTC_BURNT_EFFECT_FLASH_PASS30
#define FABLE_RETAIL_CTCBURNTEFFECT_RESET
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CMainGameComponent.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCBurntEffect.h"

extern const CCharString PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;     // 0x013BAC30
extern const CCharString SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;   // 0x013BAC34

void CTCBurntEffect::Reset()
{
    CurTime = 0;
    FadeInTime = (long)(PDef->FadeInTimeSecs * CMainGameComponent::GetConstantFPS());
    FadeOutTimeStart = (long)(PDef->FadeOutTimeStartSecs * CMainGameComponent::GetConstantFPS());
    FadeOutTime = (long)(PDef->FadeOutTimeSecs * CMainGameComponent::GetConstantFPS());
    CDefPointer<const CSpecialEffectsDef> effects;
    long effect = 0;
    C3DVector position = ParentThing->GetPos();
    if (PDef->GetSubDef(&effects) && effects->GetEffectFromString("SINGE_EFFECT", effect)) {
        CThing* primary = CTCDParticleEmitter::Create(effect, position, false);
        if (IS_THING_ALIVE(primary)) {
            CTCDParticleEmitter* emitter = 0;
            primary->GetTC(&emitter);
            if (emitter)
                emitter->AttachToThing(*ParentThing, 10, PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME, 0, 0.0f);
        }
        CThing* secondary = CTCDParticleEmitter::Create(effect, position, false);
        if (IS_THING_ALIVE(secondary)) {
            CTCDParticleEmitter* emitter = 0;
            secondary->GetTC(&emitter);
            if (emitter)
                emitter->AttachToThing(*ParentThing, 10, SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME, 0, 0.0f);
        }
        CThing* body = CTCDParticleEmitter::Create(effect, position, false);
        if (IS_THING_ALIVE(body)) {
            CTCDParticleEmitter* emitter = 0;
            body->GetTC(&emitter);
            if (emitter)
                emitter->AttachToThing(*ParentThing, 8, "", 0, 0.0f);
        }
        Effects.push_back(primary);
        Effects.push_back(secondary);
        Effects.push_back(body);
    }
}
