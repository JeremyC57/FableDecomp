// CSoundEvent::WaitForPhysicalPlayer(CSoundEventManager* manager, CStreamBuffer* channel) -- state 1 -> 3: takes the channel, starts the virtual player (sample, level record, pitch), joins the manager's waiting-for-player list (+0x164) and starts the channel at the event's priority
// Leaf: ?WaitForPhysicalPlayer@CSoundEvent@@QAEXPAUCSoundEventManager@@PAUCStreamBuffer@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C20950, 109 bytes (`ret 8`). Descriptive names (no PDB or RTTI covers libpk): the
//   manifest's "Thiscall_WeaponSetupInitialize" is propagated. Class: the 0xB4-byte sound event of the libpk audio library (vtable 0x012B3674,
//   state word +0xAC; chunk 433 names it CSoundEvent and its owner, passed to every method, CSoundEventManager).
//   States, from the describer 0x00C21040's strings: 2 "Waiting for data", 3 "Waiting for physical player",
//   4 "Waiting for memory", 5 "Playing using virtual player", 6 "Playing using physical player". Every method first
//   calls CheckState 0x00C20720 with the state it expects (-1 = any). +0x38 is the sound-parameter block, +0x78 the
//   embedded virtual player, +0xA0 the physical player, +0xA4 a channel. Chunk 431 and the landed 0x00C208E0 /
//   0x00C21620 / 0x00C21330 use placeholder names for the same class (CPanelItem, CStateMachineObject, ...).
// Callers: 0x00C216E9, 0x00C219D4. Counterpart: StopWaitingForPhysicalPlayer 0x00C209C0 (3 -> 1).
// Callees: CheckState @ 0x00C20720 (1), CSampleRef::GetSample @ 0x00C25C60, CQuadHolder::GetPitch @ 0x00C34410,
//   CVirtualPlayer::Start @ 0x00C351B0, the list's Add slot 9 (+0x24), CStreamBuffer::Start @ 0x00C26410.
// Shape: the channel store precedes the sample fetch; the sample is a named local fetched before the pitch.
struct CSoundEventManager;
struct CSoundEvent;

struct SEventLevel {                        // the 8-byte level record at +4
    float m_gain;                           // +0
    long m_muted;                           // +4
};

struct SEventRecord {                       // 16 bytes: three words and a flag byte
    void* m_a;
    void* m_b;
    void* m_c;
    unsigned char m_flag;
    SEventRecord();                         // 0x00C20390 (zeroes all four)
};

struct SPlayDesc {                          // 0x28-byte physical play request built on the frame
    long m_mode;                            // +0x00
    SEventRecord m_record;                  // +0x04
    float m_unused14[2];                    // +0x14
    float m_distance;                       // +0x1C
    float m_minDistance;                    // +0x20
    float m_maxDistance;                    // +0x24
    SPlayDesc() : m_mode(0), m_record(), m_minDistance(0.0f), m_maxDistance(0.0f) { }
};

struct CEventList {                         // embedded polymorphic event registry of the manager
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void Remove(CSoundEvent* event);    // slot 8 (+0x20)
    virtual void Add(CSoundEvent* event);       // slot 9 (+0x24)
};

struct CSoundEventManager {
    unsigned char _pad000[0x134];
    CEventList m_waitingForData;            // +0x134 (state 2)
    unsigned char _pad138[0x164 - 0x138];
    CEventList m_waitingForPlayer;          // +0x164 (state 3)
    unsigned char _pad168[0x194 - 0x168];
    CEventList m_waitingForMemory;          // +0x194 (state 4)
};

struct CSoundPlayer {                       // polymorphic player: the embedded virtual one (+0x78) or the physical one (+0xA0)
    virtual void v00(); virtual void v01();
    virtual void ReadLevel(CSoundEventManager* manager, SEventLevel* level);   // slot 2 (+8)
    virtual void v03();
    virtual void Update();                  // slot 4 (+0x10)
};

struct CVirtualPlayer : CSoundPlayer {      // embedded at +0x78
    unsigned char _body[0x28 - 4];
    void Start(long sample, SEventLevel* level, float pitch);   // 0x00C351B0
};

struct CPhysicalPlayer : CSoundPlayer {
    void Detach(CSoundEventManager* manager);   // 0x00C27A60
    void Play(CSoundEventManager* manager, SPlayDesc* desc, CSoundEvent* event, SEventLevel* level, float pitch, float gain);   // 0x00C271F0
};

struct CStreamBuffer {
    void AddUsers(struct CPanel* panel, long priority);  // 0x00C26410
    void RemoveUsers(struct CPanel* panel, long priority);   // 0x00C26480
};

struct CSampleRef {                         // +0x18
    unsigned char _body[0x20];
    long GetSample();                       // 0x00C25C60 (first word)
};

struct CQuadHolder {                       // +0x38
    unsigned char _pad00[0x10];
    long m_mode;                            // +0x10 (event +0x48)
    unsigned char _pad14[0x40 - 0x14];
    float GetPitch(const CSoundEventManager* manager) const;   // 0x00C34410
    float GetGain(const CSoundEventManager* manager) const;    // 0x00C34440
    bool Matches(long a, long b);           // 0x00C34530
    float GetDistance();                    // 0x00C345F0
    SEventRecord GetRecord() const;         // 0x00C34600 (hidden result)
};

struct CSoundEvent {                        // 0xB4 bytes, vtable 0x012B3674 (no RTTI)
    void* __vftable;                        // +0x00
    SEventLevel m_level;                    // +0x04
    unsigned char _pad0c[0x14 - 0x0c];
    long m_priority;                        // +0x14
    CSampleRef m_sample;                    // +0x18
    CQuadHolder m_params;                  // +0x38
    CVirtualPlayer m_virtualPlayer;          // +0x78
    CPhysicalPlayer* m_pPhysicalPlayer;      // +0xA0
    CStreamBuffer* m_pChannel;              // +0xA4
    unsigned long m_dirty;                  // +0xA8
    unsigned short m_state;                 // +0xAC
    unsigned char _padae[2];
    bool m_listening;                       // +0xB0
    unsigned char _padb1[3];
    void CheckState(long expected);         // 0x00C20720
    void WaitForPhysicalPlayer(CSoundEventManager* manager, CStreamBuffer* channel);
};

// CheckState 0x00C20720 is a row of its own (Option S unit 0x00C213C0); this row only declares it.

void CSoundEvent::WaitForPhysicalPlayer(CSoundEventManager* manager, CStreamBuffer* channel)
{
    CheckState(1);
    m_pChannel = channel;
    long sample = m_sample.GetSample();
    m_virtualPlayer.Start(sample, &m_level, m_params.GetPitch(manager));
    manager->m_waitingForPlayer.Add(this);
    m_pChannel->AddUsers((CPanel*)manager, m_priority);
    m_state = 3;
}