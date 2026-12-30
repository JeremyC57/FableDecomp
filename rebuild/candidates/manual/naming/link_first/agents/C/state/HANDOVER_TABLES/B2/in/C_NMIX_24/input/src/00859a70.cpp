// CCombatActionBase::SetupCombatStrikeEvents() -- builds one CStrikeEvent for each strike-start event of the action's animation (the weapon that does the damage, its weapon-trail index, the first helper point name, the start frame),
//   gives each the nearest matching end event and drops those that have none
// Leaf: ?SetupCombatStrikeEvents@CCombatActionBase@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00859A70, 775 bytes, 8-byte aligned ebp frame, plain `ret`.
// Callees: NAnimationEvents::GetGameEventManager 0x006F90B0 and CManager::GetEvents (virtual slot 0), IsValidStrikeEventName 0x00856780, GetThingDoingDamageFromCreatureAndEventName 0x00859040, GetHelperPointNamesFromStrikeEventName
//   0x00858E00, CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap::LowerBound 0x0040F020 (GetTC expanded, 0x4C), CTCWeaponTrail::GetStrikeEventIndexFromEventName 0x0076DF90, operator new 0x00BFEA1A, the constructor of
//   CStrikeEvent 0x0085ADB0, CCountedPointer<CStrikeEvent>(T*) 0x0085B250 and its destructor 0x0062D9A0, list::push_back 0x0085AE20, ~vector<CCharString> 0x00414EA0, CGetMatchingStrikeEndEventName::operator() 0x0085B720, the virtual
//   GetAnimDelayTime (slot 6), _ftol 0x00BFEA70, ~CCharString 0x0099EAE0, operator delete 0x00BFE9BC, free 0x00BFEA14.
// Shape: a time scale of 1.0f leaves the frames' way through a float. The parser stands in this unit and only writes through its references, so two of the four flags stay in registers across the later calls. The search for the end event
//   starts at 10000000000 (0x540BE400 as a long).
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CTCWEAPONTRAIL_STRIKEEVENTINDEX
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_COMBAT_STRIKE_EVENT_MEMBERS
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCombatActionBase.h"
#include "stlport/fable_algorithm.h"
#include "engine/CMainGameComponent.h"
#include "engine/NAnimationEvents_CManager.h"
#include "engine/CTCWeaponTrail.h"

class CThingGameObject;
extern const CCharString STRIKE_EVENT_WEAPON_START_IDENTIFIER,STRIKE_EVENT_WEAPON_END_IDENTIFIER,STRIKE_EVENT_START_IDENTIFIER,STRIKE_EVENT_END_IDENTIFIER;   // 0x013BAC64 / 68 / 6C / 70
extern const CCharString STRIKE_EVENT_BEGIN_LEGACY,STRIKE_EVENT_END_LEGACY,SECONDARY_STRIKE_EVENT_BEGIN_LEGACY,SECONDARY_STRIKE_EVENT_END_LEGACY;   // 0x013BAC78 / 7C / 80 / 84
// The parser 0x00856780, Ego_r.pdb / FableWin.pdb ?IsValidStrikeEventName@?A0x...@@YI_NABVCCharString@@AA_N111@Z (the strike-events TU's anonymous
// namespace, hash per TU): the landed body of that row, as in 0x0085B720. The retail body sits in this TU and only writes through its reference
// arguments, so VC7.1 knows they do not escape.
namespace {
bool __fastcall IsValidStrikeEventName(const CCharString&name,bool&first,bool&prefix,bool&named,bool&second){
 prefix=false;bool primary=name.StartsWith(STRIKE_EVENT_WEAPON_START_IDENTIFIER);bool secondary=name.StartsWith(STRIKE_EVENT_WEAPON_END_IDENTIFIER);
 if(!primary&&!secondary){primary=name.StartsWith(STRIKE_EVENT_START_IDENTIFIER);secondary=name.StartsWith(STRIKE_EVENT_END_IDENTIFIER);}else prefix=true;
 if(primary||secondary){named=false;first=primary;return true;}
 named=true;
 if(name==STRIKE_EVENT_BEGIN_LEGACY){first=true;second=true;return true;}
 if(name==SECONDARY_STRIKE_EVENT_BEGIN_LEGACY){first=true;second=false;return true;}
 if(name==STRIKE_EVENT_END_LEGACY){first=false;second=true;return true;}
 if(name==SECONDARY_STRIKE_EVENT_END_LEGACY){first=false;second=false;return true;}
 return false;
}
}
namespace {
CThing* __fastcall GetThingDoingDamageFromCreatureAndEventName(CThing& creature, const CCharString& eventName,
                                                               bool isWeapon, bool legacy, bool primaryLegacy);   // 0x00859040 (file-static)
}
namespace {
void __fastcall GetHelperPointNamesFromStrikeEventName(const CCharString& eventName, std::vector<CCharString>& names,
                                                       bool isWeapon, bool legacy, bool primaryLegacy);   // 0x00858E00
}

namespace {
// A class of this unit's unnamed namespace (FableWin.pdb): finds the nearest end event of one strike event.
class CGetMatchingStrikeEndEventName {
public:
    CGetMatchingStrikeEndEventName(const CCombatActionBase::CStrikeEvent& strike_event) : StrikeEvent(&strike_event), BestEventEndFrame((long)10000000000), FoundEvent(false) { }
    void operator()(std::pair<CCharString, float>& event);   // 0x0085B720
    bool IsValidEventTimeFound(long& end_frame) const { if (FoundEvent) { end_frame = BestEventEndFrame; return true; } return false; }
private:
    const CCombatActionBase::CStrikeEvent* StrikeEvent;      // +0x00
    long                                   BestEventEndFrame;   // +0x04
    bool                                   FoundEvent;       // +0x08
};
}

void CCombatActionBase::SetupCombatStrikeEvents()
{
    if (!Initialised)
        return;
    float frames_per_second = (float)CMainGameComponent::GetConstantFPS();
    float time_scale = 1.0f;
    unsigned long anim_index = PAnimEntry->BankIndex;
    const NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
    typedef std::vector<std::pair<CCharString, float> > CEvents;
    CEvents events;
    manager.GetEvents(anim_index, events);
    for (CEvents::iterator it = events.begin(); it != events.end(); ++it) {
        long start_frame = (long)(it->second * frames_per_second);
        bool is_start, is_weapon, legacy, primary_legacy;
        if (IsValidStrikeEventName(it->first, is_start, is_weapon, legacy, primary_legacy) && is_start) {
            if (start_frame == 0)
                start_frame = 1;
            CThing* creature = PCreature.Get();
            CThing* weapon = GetThingDoingDamageFromCreatureAndEventName(*creature, it->first, is_weapon, legacy, primary_legacy);
            if (weapon && !weapon->IsDead()) {
                CTCWeaponTrail* trail;
                if (weapon->GetTC(TCI_WEAPON_TRAIL, &trail)) {
                    long index = trail->GetStrikeEventIndexFromEventName(it->first);
                    std::vector<CCharString> helper_names;
                    GetHelperPointNamesFromStrikeEventName(it->first, helper_names, is_weapon, legacy, primary_legacy);
                    StrikeEvents.push_back(CCountedPointer<CStrikeEvent>(new CStrikeEvent(weapon, index, helper_names.front(), start_frame, is_weapon, legacy, primary_legacy)));
                }
            }
        }
    }
    long last_end_frame = 0;
    for (std::list<CCountedPointer<CStrikeEvent> >::iterator it = StrikeEvents.begin(); it != StrikeEvents.end(); ) {
        CStrikeEvent* strike_event = it->Get();
        CGetMatchingStrikeEndEventName finder = std::for_each(events.begin(), events.end(), CGetMatchingStrikeEndEventName(*strike_event));
        if (finder.IsValidEventTimeFound(strike_event->EndFrame)) {
            if (strike_event->EndFrame <= strike_event->StartFrame)
                strike_event->EndFrame = strike_event->StartFrame + 1;
            strike_event->StartFrame = (long)(strike_event->StartFrame * time_scale);
            strike_event->EndFrame = (long)(strike_event->EndFrame * time_scale);
            long delay = GetAnimDelayTime();
            strike_event->StartFrame += delay;
            strike_event->EndFrame += delay + 1;
            if (strike_event->EndFrame > last_end_frame)
                last_end_frame = strike_event->EndFrame;
            ++it;
        } else {
            it = StrikeEvents.erase(it);
        }
    }
    LastStrikeEventEndTime = last_end_frame;
}
