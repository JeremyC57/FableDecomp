from newtext import R
R('00664c60','''CThingCreatureBase::IsAbleToRecoverFromStunned() const -- false while the creature has a KILL_LOCKED event; true otherwise
Retail: Fable.exe (TLC, VC7.1) function @ 0x00664C60, length 70 bytes (+ int3 padding).
Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0 (const, inside the expanded PeekTC),
CTCEntityEvents::HasEventOfType @ 0x00811340 with 13 = EVENT_KILL_LOCKED.
Shape: TCI_ENTITY_EVENTS (0x42) is tested as `test byte ptr [ecx+28h],4`; the true exit is the shared tail.''','''
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCEntityEvents.h"

class CThingCreatureBase : public CThing { public:
    bool IsAbleToRecoverFromStunned() const;
};

bool CThingCreatureBase::IsAbleToRecoverFromStunned() const
{
    const CTCEntityEvents* events;
    if (PeekTC(TCI_ENTITY_EVENTS, &events) && events->HasEventOfType(NEntityEvents::EVENT_KILL_LOCKED))
        return false;
    return true;
}
''')
R('00675be0','''CStringOwner_00675be0::CStringOwner_00675be0() -- constructs one CRandomAppearanceMorph member at +0x0; the owning class is not identified
Retail: Fable.exe (TLC, VC7.1) function @ 0x00675BE0, length 12 bytes.
Callees: CRandomAppearanceMorph::CRandomAppearanceMorph @ 0x0086C4D0.
No class table is stored and nothing else is initialised, so the bytes do not name the owner.''','''
#define FABLE_RETAIL_CPERSISTTRAITS_CREATURE_FULL_TYPES_PASS22
#include "engine/CRandomAppearanceMorph.h"

struct CStringOwner_00675be0 {
    CRandomAppearanceMorph m_morph;                  // +0x0

    CStringOwner_00675be0();
};

CStringOwner_00675be0::CStringOwner_00675be0()
    : m_morph()
{
}
''')
R('006b3950','''CEnvironment::TransitionToDefaultThemeAllChannels(long priority, float duration) -- unless the environment theme is forced, and for a priority level in 1..4, start the default-theme transition on entry `priority` of all six priority-stack channels
Retail: Fable.exe (TLC, VC7.1) function @ 0x006B3950, length 68 bytes.
Callees: NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::TransitionToDefaultTheme(float) @ 0x00886400. Shape: the range test is `jl 1` / `jge 5`; the entry
offset `priority * 48` is formed once (`lea edi,[eax+eax*2] ; shl edi,4`), the channel loop is strength-reduced to a byte offset stepping 12 through the six
12-byte channels (`cmp esi,48h`), the channel array base is re-read each iteration and the duration is pushed as a dword. Offsets: ForcedEnvironmentTheme +0x3e,
PriorityStackChannels +0x48 as in engine/CEnvironment.h.''','''
#include "engine/CEnvironmentThemePriorityStackEntry.h"

struct CEnvironmentThemePriorityStack_006b3950 {  // CArray<CEnvironmentThemePriorityStackEntry> Ents: begin, end, capacity
    NEnvironmentInternal::CEnvironmentThemePriorityStackEntry* m_pBegin;
    NEnvironmentInternal::CEnvironmentThemePriorityStackEntry* m_pEnd;
    NEnvironmentInternal::CEnvironmentThemePriorityStackEntry* m_pCapacity;
};

class CEnvironment { public:
    unsigned char                 _pad0[0x3e];
    bool                          ForcedEnvironmentTheme;  // +0x3e
    unsigned char                 _pad1[0x48 - 0x3f];
    CEnvironmentThemePriorityStack_006b3950* PriorityStackChannels;   // +0x48 CArray begin

    void TransitionToDefaultThemeAllChannels(long priority, float duration);
};

void CEnvironment::TransitionToDefaultThemeAllChannels(long priority, float duration)
{
    if (ForcedEnvironmentTheme)
        return;
    if (priority < 1 || priority >= 5)
        return;
    for (long channel = 0; channel < 6; ++channel)
        PriorityStackChannels[channel].m_pBegin[priority].TransitionToDefaultTheme(duration);
}
''')
SP='''#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
'''
R('006b8390','''CEnvironmentSpellEffectInterpolator::DisplacementMonochromeEffectColourFadeOut(float time, void* handle) -- let the displacement entry of the screen-effect stack fade out
Retail: Fable.exe (TLC, VC7.1) function @ 0x006B8390.
Callees: NScreenEffect::CScreenEffectPriorityStack::DeleteDisplacementEntry(void*, float) @ 0x00881860 on the stack at +0x90.''',SP+'''#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DELETE_ENTRIES
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_SCRIPTFORWARDS
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void CEnvironmentSpellEffectInterpolator::DisplacementMonochromeEffectColourFadeOut(float time, void* handle)
{
    ScreenEffectPriorityStack.DeleteDisplacementEntry(handle, time);
}
''')
R('006b84e0','''CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float duration, ScreenEffectPriority priority, const CRadialBlurParams& params) -- insert a radial-blur entry whose two centres are the world origin
Retail: Fable.exe (TLC, VC7.1) function @ 0x006B84E0, 101 bytes (+ int3 padding).
Callees: NScreenEffect::CScreenEffectPriorityStack::InsertRadialBlurEntry @ 0x00881690 on the stack at +0x90 (`add ecx,90h`).
Shape: the position block is a 0x20-byte frame local; its two track words (1 = world space) are stored before the argument pushes and the six zero coordinates after them.''',SP+'''#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADETO_ONE
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void* CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float duration, NScreenEffect::ScreenEffectPriority priority, const CEnvironmentSpellEffectInterface::CRadialBlurParams& params)
{
    CEnvironmentSpellEffectInterface::CRadialBlurPositionParams position;
    position.AreaTrackPos = ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION_WORLD_SPACE;
    position.BlurTrackPos = ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION_WORLD_SPACE;
    position.AreaCenter = C3DVector(0.0f, 0.0f, 0.0f);
    position.BlurCenter = C3DVector(0.0f, 0.0f, 0.0f);
    return ScreenEffectPriorityStack.InsertRadialBlurEntry(duration, params, position, priority);
}
''')
R('006b8550','''CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float duration, ScreenEffectPriority priority, const C3DVector& threshold_colour, float length, const C3DVector& intensity_colour, float fade, float range, float twist) -- build a radial-blur parameter block (opaque colours from the two vectors) and forward to the block overload
Retail: Fable.exe (TLC, VC7.1) function @ 0x006B8550, length 123 bytes (+ int3 padding), `ret 20h`.
Callees: the block overload @ 0x006B84E0 (`this` in ecx passed straight through). Callers: the six-float overload 0x006B8730,
CTCBulletTime::PlayCreatureOnHitEffect 0x0079C750 and CGameScriptInterface::RadialBlurFadeTo 0x008900D0.
Shape: the parameter block stores Fade before Length (statement order), so VC7.1 loads Fade into eax and Length into edx as retail; the four scalars are stored
first, then the two vectors copied dword by dword (intensity, then threshold), the three argument pushes, and only then the two 1.0f alpha immediates.''',SP+'''#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADETO_VECTOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADETO_ONE
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void* CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float duration, NScreenEffect::ScreenEffectPriority priority, const C3DVector& threshold_colour, float length,
                                                           const C3DVector& intensity_colour, float fade, float range, float twist)
{
    CEnvironmentSpellEffectInterface::CRadialBlurParams params;
    params.Fade = fade;
    params.Length = length;
    params.Range = range;
    params.Twist = twist;
    params.IntensityColour.R = intensity_colour.X;
    params.IntensityColour.G = intensity_colour.Y;
    params.IntensityColour.B = intensity_colour.Z;
    params.IntensityColour.A = 1.0f;
    params.ThresholdColour.R = threshold_colour.X;
    params.ThresholdColour.G = threshold_colour.Y;
    params.ThresholdColour.B = threshold_colour.Z;
    params.ThresholdColour.A = 1.0f;
    return RadialBlurFadeTo(duration, priority, params);
}
''')
R('006b8730','''CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float time, ScreenEffectPriority priority, float threshold, float length, float intensity, float fade, float range, float twist) -- grey threshold and intensity colours, then the vector overload
Retail: Fable.exe (TLC, VC7.1) function @ 0x006B8730, length 89 bytes.
Callees: the vector overload @ 0x006B8550 (on `this`, ecx passed straight through). Shape: a 0x18-byte frame holding the two temporaries built as dword
copies of the argument slots, eight pushes last-first; `add esp,18h ; ret 20h`.''',SP+'''#define FABLE_RETAIL_BATTLECHARGE_RADIAL_FLOAT_PASS27
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADETO_VECTOR
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void* CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float time, NScreenEffect::ScreenEffectPriority priority,
    float threshold, float length, float intensity, float fade, float range, float twist)
{
    return RadialBlurFadeTo(time, priority, C3DVector(threshold, threshold, threshold), length, C3DVector(intensity, intensity, intensity), fade, range, twist);
}
''')
R('006bd870','''CMusicManager::ResetMusicEntriesOffsets() -- clear the start offset of every registered music entry
Retail: Fable.exe (TLC, VC7.1) function @ 0x006BD870, length 32 bytes.
Shape: no frame, the last pointer re-read into esi each iteration, the loop head aligned, `ret`.''','''
#include "engine/CMusicManager.h"

void CMusicManager::ResetMusicEntriesOffsets()
{
    for (CVectorMap<long, CRegisteredMusicEntry>::iterator it = RegisteredMusic.begin(); it != RegisteredMusic.end(); ++it)
        it->second.Offset = 0.0f;
}
''')
R('006bd8a0','''CMusicManager::UpdateCurrentMusicOffset() -- while the sound system's music is up, store the current track's playback position into its registered-music entry
Retail: Fable.exe (TLC, VC7.1) function @ 0x006BD8A0, 91 bytes (+ int3 padding), plain `ret` (thiscall).
Sound manager: PSoundManager of engine/CASoundManager.h (0x013B8394) -- slot 49 GetMusicOffset(float&) and the +0x25 MusicEnabled flag
(FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS, descriptive).
Callees: CVectorMap<long, CRegisteredMusicEntry>::LowerBound(const long&) @ 0x006BE5E0, inside the expanded Find.
Shape: the global read once into a local (ebp, reused after the LowerBound call); the end is read again for the `!= end()` test
(`cmp esi,[ebx+20h]`); the position lands in a `push ecx` frame float.''','''
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#include "engine/CASoundManager.h"
#include "engine/CMusicManager.h"

void CMusicManager::UpdateCurrentMusicOffset()
{
    CASoundManager* sound = PSoundManager;
    if (sound && sound->MusicEnabled) {
        CVectorMap<long, CRegisteredMusicEntry>::iterator it = RegisteredMusic.Find(CurrentMusicID);
        if (it != RegisteredMusic.end()) {
            float offset;
            if (sound->GetMusicOffset(offset))
                it->second.Offset = offset;
        }
    }
}
''')
R('006e8790','''CDefendingCombatantInfo::CCombatRing::GetAttackerProng(const CThingCreatureBase& attacker) -- the prong whose occupier is this creature, else null
Retail: Fable.exe (TLC, VC7.1) function @ 0x006E8790, length 53 bytes (+ int3 padding).
Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 on each prong's occupier (+0x14 of the 0x1c-byte CProng; Prongs is the vector at +0x10).
Shape: a plain pointer loop over [begin, end) with the end re-read after each GetPItem call (`mov eax,[edi+14h]`), the attacker argument loaded once (ebx)
in the loop preheader, `xor eax,eax` for the not-found tail.''','''
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_CCOMBATRING_GETATTACKERPRONG_ONE
#include "engine/CDefendingCombatantInfo.h"

CDefendingCombatantInfo::CProng* CDefendingCombatantInfo::CCombatRing::GetAttackerProng(const CThingCreatureBase& attacker)
{
    for (CProng* prong = Prongs.begin(); prong != Prongs.end(); ++prong) {
        if (prong->POccupier.Get() == &attacker)
            return prong;
    }
    return 0;
}
''')
SV='''#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#include "engine/CSmallVector.h"
#include "engine/CVectorMap.h"
'''
R('006f9430','''NAnimationEvents::CManager::EventExists(long,const CEvent&) const -- find same index, stop flag and nearby time.
Retail: Fable.exe (TLC, VC7.1) function @ 0x006F9430, length 146. Names: FableWin.pdb; engine/CManager.h is the unrelated GUI manager.
Callees: CVectorMap<unsigned long, CSmallVector<CEvent, 32> >::LowerBound @ 0x006FAF80, const (unsigned key compare), inside the expanded Find.
Layout: the map at +0x2c, the two flags at +0x3c. Float pool 0x0129ba3c=17b7d138=0.0001f.''','''
#include <math.h>
#include "engine/CMeshDataBank.h"
#include "fable_string.h"
'''+SV+'''namespace NAnimationEvents {
class CEvent { public: CEvent(); // FableWin PDB023f9630, fixture stub uses same signature
 unsigned int Index:30; unsigned int ExternallyImported:1; unsigned int StopEvent:1; float Time;
 bool operator==(const CEvent& b) const { return Index==b.Index && StopEvent==b.StopEvent && fabs(Time-b.Time)<0.0001f; }
};
typedef CSmallVector<CEvent, 32> CEventList;
typedef CVectorMap<unsigned long, CEventList> EventMap;
class CManager { public:
 CManager(const CMeshDataBank&,const CWideString&,bool); // FableWin023fa5c0
 unsigned char EventSymbolMapAndBank[0x2c]; EventMap AnimToExtraEventsMap; bool DifferentToSavedCopy,UseEmbeddedEvents;
 bool EventExists(long,const CEvent&) const;
};
bool CManager::EventExists(long key,const CEvent& event) const {
 EventMap::const_iterator i=AnimToExtraEventsMap.Find((unsigned long)key);
 if(i!=AnimToExtraEventsMap.end()) {
  const CEvent* end=i->second.end();
  for(const CEvent* e=i->second.begin();e!=end;++e) if(*e==event) return true;
 }
 return false;
}
}
''')
R('006f9560','''CUnattributed_006f9560::FindMapValueAt2C(unsigned long key) -- pointer to the event list of the entry keyed `key` in the sorted map at +0x2C, or null
Retail: Fable.exe (TLC, VC7.1) function @ 0x006F9560, length 61 bytes.
Callees: CVectorMap<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >::LowerBound @ 0x006FAF80, const.
Identity: the neighbours (0x006F9430 NAnimationEvents::CManager::EventExists, 0x006F95A0 CManager::GetExtraEventsBetweenTimes) read the same map
at the same place, but no PDB names this function, so the class and the leaf are descriptive.
Shape: the map's Find() is expanded (lower bound, then end() when the key sorts before the element, unsigned `jae`), the null result is kept in a
register cleared before the call (`xor ebx,ebx`), and a hit returns the address of the entry's value (+4).''','''
'''+SV+'''namespace NAnimationEvents { class CEvent { public: long m_a, m_b; }; }

typedef CSmallVector<NAnimationEvents::CEvent, 32> CEventList;
typedef CVectorMap<unsigned long, CEventList> CEntryMap;

struct CUnattributed_006f9560 {
    unsigned char _pad_0x00[0x2c];         // +0x00
    CEntryMap     m_entries;               // +0x2C

    void* FindMapValueAt2C(unsigned long key);
};

void* CUnattributed_006f9560::FindMapValueAt2C(unsigned long key)
{
    void* result = 0;
    CEntryMap::const_iterator it = const_cast<const CEntryMap&>(m_entries).Find(key);
    if (it != m_entries.end())
        result = (void*)&it->second;
    return result;
}
''')
