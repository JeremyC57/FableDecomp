// Leaf: ?GetEngineStatus@CSoundPlayer@@UAE?AW4EStatus@CMusicSystem@LHA@@AAM@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C15D50. one-source:LHA::CMusicSystem::GetEngineStatus, FableWin TPI 70ade and Ego_r 62bb2, slot 6. Slot 6 at 012b2a74 matches the LHA::CMusicSystem declaration. Query at 00c2d420 leads to stopped, priming and playing values 0, 1 and 2, matching the PDB enum. Playing reports the position fraction. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive.
namespace LHA {
class CMusicSystem {
public:
    enum EStatus { E_STATUS_STOPPED, E_STATUS_PRIMING, E_STATUS_PLAYING };
};
}
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;  // 0x0143BB14: the module's critical section


struct CStats_00c15d50 { bool Query(long* hits, long* extra, long* total); };   // 0x00C2D420

class CSoundPlayer {
public:
    unsigned char _pad[4];
    CStats_00c15d50* m_pStats;             // +8
    virtual LHA::CMusicSystem::EStatus GetEngineStatus(float& ratio);
};

LHA::CMusicSystem::EStatus CSoundPlayer::GetEngineStatus(float& ratio)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    long hits;
    long extra;
    long total;
    if (!m_pStats->Query(&hits, &extra, &total))
        return LHA::CMusicSystem::E_STATUS_STOPPED;
    if (hits < 0 || total < 0)
        return LHA::CMusicSystem::E_STATUS_PRIMING;
    ratio = (float)hits / total;
    return LHA::CMusicSystem::E_STATUS_PLAYING;
}
