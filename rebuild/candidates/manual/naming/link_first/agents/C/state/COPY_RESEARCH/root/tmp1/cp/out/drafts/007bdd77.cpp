// NThingShot::CTCShotDefinitionMultiArrow::InitAttachedEffects() -- spawn the multi-arrow trail effect at the shot and, when it lives, keep it as PEffect and attach its particle emitter to the shot's "weapon_pos_a" helper
// Leaf: ?InitAttachedEffects@CTCShotDefinitionMultiArrow@NThingShot@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BDD77, 186 bytes (plain `ret`; frame-pointer size TU: optimize("y", off) + ("s", on), as the
//   landed shot rows). Ego_r.pdb ?InitAttachedEffects@CTCShotDefinitionMultiArrow@NThingShot@@MAEXXZ (protected virtual).
// Callees: CDefClassBase::GetSubDef<CThingMultiArrowShotDef> 0x007BE7EA (this TU; its landed body is repeated here under auto_inline(off),
//   which lets VC7.1 see that `arrowDef` does not escape: retail's `and [ebp-4],0` / `push 0` immediates and the null-test-free
//   release instead of an ebx zero register), CThing::GetPos 0x004C73D0, CTCDParticleEmitter::Create 0x006E0880 (__fastcall),
//   IS_THING_ALIVE<CThing*> 0x0040DCE0, CIntelligentPointer<CThing>(CThing*) 0x004A96F0 / operator= 0x004A9760 / ~ 0x00A01C10,
//   CThing::GetTCDriver<CTCDParticleEmitter> 0x004ACB50, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CTCDParticleEmitter::AttachToThing
//   0x006E0BE0, the def's release through vtable slot 1.
// Model: the landed sibling SetSoulEffect 0x007BE05C (retail CThing / CTCBase / CIntelligentPointer headers, scoped pointer temporary);
//   CThingMultiArrowShotDef::MultiArrowTrailEffect +0x44 (Ego_r.pdb).
// B_STRONG_21 (2026-12-22): the row's own copy of 0x007BE7EA is replaced by the shared header's body, so the object emits the pick-any copy its home row emits.
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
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
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_MULTIARROW_GRAPHICS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY           // 0x00410DE0
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SHOTACCESSORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE   // 0x004A96F0 as in Fable.exe
// Inline-budget: FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE (shared header) -- the copy of 0x004A96F0 has the bytes of its home with it
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingMultiArrowShotDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/ThingAlive.h"
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"
// The member template's text (engine/CThing.h) as an inline specialisation: 0x004ACB50 is SPEED code in Fable.exe, a specialisation takes
// the mode at its definition, the template the mode at the end of the file.
template<> inline bool CThing::GetTCDriver<CTCDParticleEmitter>(CTCDParticleEmitter** result)
{
    if (HasTC(CTCDParticleEmitter::StatGetInterfaceType())) {
        *result = static_cast<CTCDParticleEmitter*>(PTCDriver);
        return true;
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif

void NThingShot::CTCShotDefinitionMultiArrow::InitAttachedEffects()
{
    CDefPointer<const CThingMultiArrowShotDef> def;
    GetShotDef().GetSubDef(&def);
    long effect_type = def->MultiArrowTrailEffect;
    if (effect_type) {
        CThing* effect = CTCDParticleEmitter::Create(effect_type, GetParentThing().GetPos(), false);
        if (IS_THING_ALIVE(effect)) {
            {
                CIntelligentPointer<CThing> effect_pointer(effect);
                PEffect = effect_pointer;
            }
            CTCDParticleEmitter* emitter = 0;
            effect->GetTCDriver(&emitter);
            CCharString helper_name("weapon_pos_a");
            emitter->AttachToThing(GetParentThing(), 0x3c, helper_name, 0, 0.0f);
        }
    }
}
