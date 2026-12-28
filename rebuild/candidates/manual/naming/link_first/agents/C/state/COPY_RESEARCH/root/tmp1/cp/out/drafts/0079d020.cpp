// CTCBulletTime::ImmediateCancel() -- end bullet time at once: drop the slowdown, stop the looping sound, remove the screen filter, kill the looping particle effect, mark the cutscene cancel and remove the component from the thing
// Leaf: ?ImmediateCancel@CTCBulletTime@@QAEXXZ
// Model: the shared engine headers of the sibling row 0x0079CF30 (CTCBulletTime::Pause); no local classes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079D020, length 239 bytes (+ int3 padding).
// Callees: CTCBase::GetWorld @ 0x00686A70, CBulletTimeManager::RemoveBulletTimeSlowdownMultiplier(void*) @ 0x004C6140
// (world +0x68, keyed by this component; name: NF108, Ego_r.pdb 0x004C8B80 + FableWin.pdb 0x01D28090), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inlined GetInterface for
// the sound player, type 0x10 = bit 16 of CThing+0x20), CTCSoundPlayer::StopAttachedSound(unsigned long) @ 0x0066ADD0,
// CEnvironmentSpellEffectInterpolator::ScreenFilterFadeOut(float time, void* handle) @ 0x006B83F0 (world +0x18 -> +0x1964; name: NF122, Ego_r.pdb 0x006F4390 +
// FableWin.pdb 0x0246D190), CBaseIntelligentPointer::GetPItem 0x00A01B50 / ctor 0x00A01B10 /
// SetPItem 0x00A01B90 / dtor 0x00A01C10 (temporary vtable 0x0125A26C = CIntelligentPointer<NParticleEngine::CParticleEmitter>),
// NParticleEngine::CParticleEmitter::Kill @ 0x00AEE8C0, CThing::RemoveTC(long) @ 0x004C9840 (0x92 = CTCBulletTime).
// Layout: engine/CTCBulletTime.h (retail offsets: m_tpLoopingEffect +0x30, LoopSound +0x38, ScreenFilterKey +0x50,
// Pausable +0x54, CutSceneCancel +0x56).
// Shape: StopSound is an ordinary member whose other call (in Pause, 0x0079CF30) stays out of line at 0x0079CEE0; it is expanded here
// (its by-value handle is loaded before the presence test). The manager and the screen filter are reached through the FableWin inline
// accessors GetWorld().GetBulletTimeManager() and GetWorld().GetEnvironment().GetSpellEffectInterpolator(); the effect kill is the Pause shape.
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CTCBULLETTIME
#define FABLE_RETAIL_CTCBULLETTIME_MEMBERS
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE       // CTCSoundPlayer::StopAttachedSound 0x0066ADD0
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS                     // CThing::RemoveTC 0x004C9840
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_REMOVESLOWDOWN
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERPOLATOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_FADEOUT
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
namespace NParticleEngine { class CParticleEmitter; }
#define FABLE_SIZE_OWNER_POINTEE NParticleEngine::CParticleEmitter      // ??_G 0x006548A5 is size code (30 bytes, `pop ecx`)
#define FABLE_SIZE_OWNER_POINTEE_DECLARED
#include "engine/CIntelligentPointer_SizeOwner.inl"
#include "engine/CParticleEmitter.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBulletTime.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CBulletTimeManager.h"
#include "engine/CEnvironment.h"
#include "engine/CEnvironmentSpellEffectInterpolator.h"

inline void CTCBulletTime::StopSound(unsigned long sound)   // expanded here; out of line at 0x0079CEE0 (called by Pause)
{
    CTCSoundPlayer* player;
    if (GetParentThing().GetTC(TCI_SOUND_PLAYER, &player))
        player->StopAttachedSound(sound);
}

void CTCBulletTime::ImmediateCancel()
{
    GetWorld().GetBulletTimeManager().RemoveBulletTimeSlowdownMultiplier(this);
    StopSound(LoopSound);
    GetWorld().GetEnvironment().GetSpellEffectInterpolator().ScreenFilterFadeOut(0.0f, ScreenFilterKey);
    if (m_tpLoopingEffect.Get() && !m_tpLoopingEffect.Get()->IsDead()) {
        m_tpLoopingEffect.Get()->Kill();
        m_tpLoopingEffect = CIntelligentPointer<NParticleEngine::CParticleEmitter>(0);
    }
    CutSceneCancel = true;
    Pausable = false;
    GetParentThing().RemoveTC(TCI_BULLET_TIME);
}
