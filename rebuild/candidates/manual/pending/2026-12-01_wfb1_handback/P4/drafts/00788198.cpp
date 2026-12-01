#include "rebuild_abi.h"
// CTCMeleeTrap::InitialiseContinuousPlay @ 0x00788198
// Leaf: ?InitialiseContinuousPlay@CEngine3@@QAEXXZ
// wfb1 (2026-12-01): the pushed address 0x013BAE00 is the anonymous-namespace CCharString STrapCycle ("TRAP_CONTINUOUS"; Ego_r.pdb /
// FableWin.pdb `dynamic initializer for 'STrapCycle'`, landed 0x0121F074), declared as rows 0x00788406 / 0x007884F5 declare its siblings
// STrapTrigger / STrapReset. The stand-in class and callee are unchanged (T3 nf302: the CTCMeleeTrap port).
class CCharString;
namespace {
extern CCharString STrapCycle;                                 // 0x013BAE00 ("TRAP_CONTINUOUS")
}
struct CEngine3 { char pad[0x60]; char m_flag; void InitialiseContinuousPlay(); };
extern "C" void FABLE_STDCALL FableCam_788198(void *p, int one);
void CEngine3::InitialiseContinuousPlay(){
    FableCam_788198(&STrapCycle, 1);
    m_flag = 1;
}
