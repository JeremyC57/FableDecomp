#ifndef FABLE_LIBPK_CAMBIENTTRIGGER_H
#define FABLE_LIBPK_CAMBIENTTRIGGER_H
// The two items of an ambient source's lists (NE3, 2026-12-22, kit NE3_VIS_A). DESCRIPTIVE libpk models (no PDB, no RTTI), as in the landed rows
// CAmbientTrigger::UpdateVolume 0x00C624C0, CAmbientTrigger::Play 0x00C62530 and CAmbientChannel::Update 0x00C621B0.
class CAmbientSource;
class CHandleTable;                                         // the sound system's event table; virtual slots are declared where they are called
class CAmbientTrigger {                                     // 0x18 bytes
public:
    unsigned long m_soundId;                                // +0x00
    unsigned long m_time;                                   // +0x04 due time
    long          m_handle;                                 // +0x08 (-1: not playing)
    float         m_offset[3];                              // +0x0C
#ifdef FABLE_RETAIL_CAMBIENTTRIGGER_CTOR_ONE
    CAmbientTrigger(unsigned long soundId);                 // opt-in (row 0x00C62320): 0x00C62320. Declaration only.
#endif
    CHandleTable* GetHandleTable(CAmbientSource* source);   // 0x00C62440
    void PlaceAt(CAmbientSource* source);                   // 0x00C62460
#ifdef FABLE_RETAIL_CAMBIENTTRIGGER_PLAY_ONE
    void Play(CAmbientSource* source);                      // opt-in (row 0x00C62530): 0x00C62530. Declaration only.
#endif
    void UpdateVolume(CAmbientSource* source);              // 0x00C624C0
#ifdef FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME                // opt-in (kit C_PKLISTS_3): what the owner of the lists calls on an item
    ~CAmbientTrigger();                                     // 0x00C62340: empty, but called in Fable.exe
    void RemoveHandle(CAmbientSource* source);              // 0x00C62500
#endif
#ifdef FABLE_RETAIL_CAMBIENTTRIGGER_LIST_KEY
    const unsigned long& GetTime() const { return m_time; }     // opt-in: the key of CAmbientTriggerList (libpk/CAmbientTriggerLists.h)
#endif
#ifdef FABLE_RETAIL_AMBIENT_TRIGGER_SCHEDULE
    // NE3 opt-in (kit NE3_SOUND_PARAMS_1). `this` is not used by GetContext, the twin of CPKVoiceHandle::GetContext 0x00C61CE0.
    struct CGridListenerLink* GetContext(CAmbientSource* source);   // 0x00C623F0
    void Schedule(CAmbientSource* source);                  // 0x00C62400
#endif
};
class CAmbientChannel {                                     // 8 bytes
public:
    unsigned long m_soundId;                                // +0x00
    long          m_handle;                                 // +0x04 (-1: not playing)
    CHandleTable* GetHandleTable(CAmbientSource* source);   // 0x00C62150
    void Update(CAmbientSource* source);                    // 0x00C621B0
#ifdef FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME
    ~CAmbientChannel();                                     // 0x00C62140: empty, but called in Fable.exe
    void ReleaseHandle(CAmbientSource* source);             // 0x00C62180
#endif
};
#endif // FABLE_LIBPK_CAMBIENTTRIGGER_H
