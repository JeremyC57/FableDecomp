// CSoundEvent::GetPosition(CSoundEventManager* manager, long* muted) -- read the event's current level record (GetPlaybackPosition) and return its gain, storing its muted word through muted
// Leaf: ?GetPosition@CSoundEvent@@UAEMPAUCSoundEventManager@@PAJ@Z
// Name (naming follow-on g02, 2026-12-14; was GetGain: LHA::CEngine::EventGetPosition (manager vftable 0x012B2748 +112, `float (unsigned, int&)` in Ego_r.pdb and
//   FableWin.pdb) calls this slot and returns its value. The float is the playback position fraction and the stored word the loops remaining
//   (SSamplePlaybackPosition), not a gain and a mute flag as the older notes below say.
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C21380, 36 bytes, thiscall, `ret 8`, float result in st0.
// Identity (descriptive): slot 9 of the CSoundEvent vtable 0x012B3674 (only reference 0x012B3698); the landed
//   GetPlaybackPosition 0x00C20BE0 lists 0x00C2138C as one of its callers. libpk has no PDB or RTTI, so the method is named by
//   what it does.
// Callees: CSoundEvent::GetPlaybackPosition(CSoundEventManager*, SSamplePlaybackPosition*) @ 0x00C20BE0 (landed binding).
// Shape: the 8-byte level record is a frame local (`sub esp,8 ; lea eax,[esp]`); the gain is loaded (`fld`) before the
//   muted word is stored.
struct CSoundEventManager;

struct SSamplePlaybackPosition {                            // the 8-byte level record at +4
    float m_gain;                               // +0
    long  m_muted;                              // +4
};

struct CSoundEvent {                            // 0xB4 bytes, vtable 0x012B3674 (no RTTI)
    SSamplePlaybackPosition   m_level;                      // +0x04
    unsigned char _pad0c[0x48 - 0x0c];
    long          m_mode;                       // +0x48 (the parameter block's mode word, block +0x38)
    unsigned char _pad4c[0xac - 0x4c];
    unsigned short m_state;                     // +0xAC
    unsigned char _padae[0xb4 - 0xae];
    void CheckState(long expected);             // 0x00C20720
    long GetMode();                             // 0x00C20EE0
    void Set2DPosition(float pan);              // 0x00C20EB0
    void GetPlaybackPosition(CSoundEventManager* manager, SSamplePlaybackPosition* level);   // 0x00C20BE0
    void ApplyPan(CSoundEventManager* manager, float pan);
    virtual float GetPosition(CSoundEventManager* manager, long* muted);   // vftable slot 9 (the vptr is +0x00)
};

float CSoundEvent::GetPosition(CSoundEventManager* manager, long* muted)
{
    SSamplePlaybackPosition level;
    GetPlaybackPosition(manager, &level);
    *muted = level.m_muted;
    return level.m_gain;
}