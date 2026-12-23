// engine/NAnimationEvents_CManager.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class NAnimationEvents::CManager
#ifdef FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_DECL
public:
    bool AnimHasEvent(unsigned long, CCharString const&) const;
#endif
// class NAnimationEvents::CManager
#ifdef FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_GETEVENTTIMEINSECONDS_DECL
public:
    float GetEventTimeInSeconds(unsigned long, CCharString const&) const;
#endif
