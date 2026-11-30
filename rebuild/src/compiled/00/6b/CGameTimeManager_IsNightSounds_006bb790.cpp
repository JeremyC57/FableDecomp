// CGameTimeManager::IsNightSounds() const -- FALSE while the time of day (+8) lies in (0.1667, 0.875]
// Leaf: ?IsNightSounds@CGameTimeManager@@QBE_NXZ
// NF537 (2026-11-30; F535 P6 candidate): the made-up self ?IsNotDay_006bb790@CGameTimeManager@@QAE_NXZ respelled to Ego_r.pdb / FableWin.pdb
//   ?IsNightSounds@CGameTimeManager@@QBE_NXZ, the spelling the table binds here (witness 0x006B1A20); engine/CGameTimeManager.h declares it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BB790, length 56 bytes.
// Callees: none. Constants 0.1667 @ 0x0125D640, 0.875 @ 0x0124F6F4. Shape: `fcomp ; fnstsw ; test ah,41h ; jne` (not above the low bound) then `... jp` (above the high bound),
// `mov al,1` / `xor al,al`. This twin returns the NEGATION: the bool is materialised then inverted (`sete`) on both tails.
extern const float g_dayStart_0125d640;   // 0x0125D640 (0.1667)
extern const float g_dayEnd_0124f6f4;   // 0x0124F6F4 (0.875)
class CGameTimeManager { public:
    unsigned char _pad[8];
    float         m_timeOfDay;                     // +0x08 (a fraction of the day)
    bool IsNightSounds() const;
};

bool CGameTimeManager::IsNightSounds() const

{
    bool day;
    if (m_timeOfDay > g_dayStart_0125d640 && m_timeOfDay <= g_dayEnd_0124f6f4)
        day = true;
    else
        day = false;
    return !day;
}