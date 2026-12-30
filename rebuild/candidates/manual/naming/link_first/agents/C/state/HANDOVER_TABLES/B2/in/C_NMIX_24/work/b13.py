from pre2 import CB
from b3 import *
t=ro('00859a70'); parser=t[t.index('extern const CCharString STRIKE_EVENT_WEAPON'):t.index('// Ruling R4b')]
wr('00859a70','''// CCombatActionBase::SetupCombatStrikeEvents() -- builds one CStrikeEvent for each strike-start event of the action's animation (the weapon that does the damage, its weapon-trail index, the first helper point name, the start frame),
//   gives each the nearest matching end event and drops those that have none
// Leaf: ?SetupCombatStrikeEvents@CCombatActionBase@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00859A70, 775 bytes, 8-byte aligned ebp frame, plain `ret`.
// Callees: NAnimationEvents::GetGameEventManager 0x006F90B0 and CManager::GetEvents (virtual slot 0), IsValidStrikeEventName 0x00856780, GetThingDoingDamageFromCreatureAndEventName 0x00859040, GetHelperPointNamesFromStrikeEventName
//   0x00858E00, CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap::LowerBound 0x0040F020 (GetTC expanded, 0x4C), CTCWeaponTrail::GetStrikeEventIndexFromEventName 0x0076DF90, operator new 0x00BFEA1A, the constructor of
//   CStrikeEvent 0x0085ADB0, CCountedPointer<CStrikeEvent>(T*) 0x0085B250 and its destructor 0x0062D9A0, list::push_back 0x0085AE20, ~vector<CCharString> 0x00414EA0, CGetMatchingStrikeEndEventName::operator() 0x0085B720, the virtual
//   GetAnimDelayTime (slot 6), _ftol 0x00BFEA70, ~CCharString 0x0099EAE0, operator delete 0x00BFE9BC, free 0x00BFEA14.
// Shape: a time scale of 1.0f leaves the frames' way through a float. The parser stands in this unit and only writes through its references, so two of the four flags stay in registers across the later calls. The search for the end event
//   starts at 10000000000 (0x540BE400 as a long).
// Classes: the shared headers; engine/CCombatActionBase.h only names CStrikeEvent, whose constructor is called here.
'''+(CB%('','#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29\n#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33\n#define FABLE_RETAIL_CCHARSTRING_STARTSWITH\n#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ\n#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY\n#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR\n#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY\n#define FABLE_RETAIL_STLP_FOR_EACH_BODY\n')).replace('#include "engine/CMainGame','#include "stlport/fable_algorithm.h"\n#include "engine/CMainGame')+'''
class CThingGameObject;
class CTCWeaponTrail { public:                                              // component 0x4C
    long GetStrikeEventIndexFromEventName(const CCharString& event_name);   // 0x0076DF90
};
class CCombatActionBase::CStrikeEvent { public:                             // Ego_r.pdb; 0x28 bytes
    bool Legacy, PrimaryLegacy, Weapon;                                     // +0x00
    CCharString HelperPointName;                                            // +0x04
    long StrikeEventIndex, StartFrame, EndFrame;                            // +0x08
    CIntelligentPointer<const CThing> PWeapon;                              // +0x14
    std::vector<CThingGameObject*> StruckThingList;                         // +0x1c
    CStrikeEvent(CThing* weapon, long strike_event_index, const CCharString& helper_point_name, long start_frame, bool is_weapon, bool legacy, bool primary_legacy);   // 0x0085ADB0
};

'''+parser+'''namespace {
// A class of this unit's unnamed namespace (FableWin.pdb): finds the nearest end event of one strike event.
class CGetMatchingStrikeEndEventName { public:
    CCombatActionBase::CStrikeEvent* StrikeEvent;
    long                             BestEventEndFrame;
    bool                             FoundEvent;
    CGetMatchingStrikeEndEventName(CCombatActionBase::CStrikeEvent& strike_event) : StrikeEvent(&strike_event), BestEventEndFrame((long)10000000000), FoundEvent(false) { }
    void operator()(std::pair<CCharString, float>& event);   // 0x0085B720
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
        if (finder.FoundEvent) {
            strike_event->EndFrame = finder.BestEventEndFrame;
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
}''')
