// CTCHeroAttachableAppearanceModifiers::AddAppearanceModifierWithReplace(long defIndex) -- wear a modifier def, first removing what
// already covers its body areas; a type-0 modifier posts the cover-change messages (0x39/0x3A/0x3B) for its head, torso and
// leg areas; stamps the frame
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00706950, 444 bytes (+ int3 padding), `ret 4`.
// Leaf: ?AddAppearanceModifierWithReplace@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Callees: as the landed twin AddAppearanceModifier (0x00706880) -- CTCBase::GetDefinitionManager 0x006869D0, GetDef<CThingObjectDef> 0x0042B040,
// GetSubDef<CAppearanceModifierDef> 0x0057FF92, _M_insert_overflow 0x00708E40, PeekWorld() 0x00686A80, CWorld::GetFrame
// 0x0049D870 -- plus RemoveAppearanceModifiersCoveringBodyArea 0x007066A0, GetWorld() 0x00686A70 and
// CMessageEventManager::AddMessage 0x00687540; CMainGameComponent::GetConstantFPS() 0x01375550.
// Shape: both definitions are CDefPointer locals, released by their destructors; each message is its own block with a named zero position and a
// named world, so the zero stores and the GetWorld call precede the argument pushes.
// Layout: engine/CTCHeroAttachableAppearanceModifiers.h (retail FrameLastChanged +0x10, Changed +0x14 bit 0, AppearanceModifiers +0x30);
// CAppearanceModifierDef CoversBodyAreaFlags +0x40, AppearanceType +0x50.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY   // the copy of GetDef<CThingObjectDef> is its home 0x0042B040
#define FABLE_RETAIL_CDEFPOINTER_CAPPEARANCEMODIFIERDEF_SETDYNAMICCAST_SIZE_BODY   // 0x00592E9E
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY   // the copy of GetSubDef<CAppearanceModifierDef> is its home 0x0057FF92
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_EDIT
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ENTRY_CTOR
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ADDWITHREPLACE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CTextureReplacementDef.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/C3DVector.h"
#include "engine/CMainGameComponent.h"
#include "engine/CMessageEventManager.h"

void CTCHeroAttachableAppearanceModifiers::AddAppearanceModifierWithReplace(long defIndex)
{
    CDefPointer<const CThingObjectDef> thing_def;
    CDefPointer<const CAppearanceModifierDef> appearance_def;
    if (GetDefinitionManager().GetDef(defIndex, &thing_def) && thing_def->GetSubDef(&appearance_def)) {
        const CAppearanceModifierDef* appearance = appearance_def.Get();
        RemoveAppearanceModifiersCoveringBodyArea(appearance->CoversBodyAreaFlags, (EHeroAttachableAppearanceModifierType)appearance->AppearanceType);
        AppearanceModifiers[appearance->AppearanceType].push_back(CModifierEntry(defIndex, true));
        Changed = true;
        if (appearance->AppearanceType == 0) {
            if (appearance->CoversBodyAreaFlags & 0x10) {
                C3DVector position(0.0f, 0.0f, 0.0f);
                CWorld* world = &GetWorld();
                world->GetMessageEventManager().AddMessage(MESSAGE_EVENT_HAIR_TYPE_CHANGED, CMainGameComponent::GetConstantFPS(), position, 0, 0, 0, 0, defIndex);
            }
            if (appearance->CoversBodyAreaFlags & 0x80) {
                C3DVector position(0.0f, 0.0f, 0.0f);
                CWorld* world = &GetWorld();
                world->GetMessageEventManager().AddMessage(MESSAGE_EVENT_BEARD_TYPE_CHANGED, CMainGameComponent::GetConstantFPS(), position, 0, 0, 0, 0, defIndex);
            }
            if (appearance->CoversBodyAreaFlags & 0x100) {
                C3DVector position(0.0f, 0.0f, 0.0f);
                CWorld* world = &GetWorld();
                world->GetMessageEventManager().AddMessage(MESSAGE_EVENT_MOUSTACHE_TYPE_CHANGED, CMainGameComponent::GetConstantFPS(), position, 0, 0, 0, 0, defIndex);
            }
        }
    }
    FrameLastChanged = PeekWorld().GetFrame();
}
