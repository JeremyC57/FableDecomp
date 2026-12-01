// CTCOpinionSource::PostVirtualDeed(EOpinionDeedType deed, float duration) -- count a virtual deed, remember it and set the frame at
// which it clears to now + duration * the constant frame rate.
// Leaf: ?PostVirtualDeed@CTCOpinionSource@@QAEXW4EOpinionDeedType@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007712F0, length 69 bytes, `ret 8` (the deed and a float).
// Callees: CWorld::GetFrame @ 0x0049D870 (__fastcall, no arguments), __ftol2 @ 0x00BFEA70 for the float->long conversion. Global:
//   ?ConstantFPS@CMainGameComponent@@1JA @ 0x01375550, read through the inline static GetConstantFPS() into a local BEFORE the frame
//   call (a bare read is sunk below the call; the named local parks it in the `push ecx` frame slot) and loaded with `fild`; the x87
//   order `fild frame ; fild fps ; fmul duration ; faddp` is the left-to-right sum.
// HP34 (2026-12-01, F562-1 / F560-11): onto engine/CTCOpinionSource.h (FABLE_RETAIL_CTCOPINIONSOURCE) with the header-lane opt-in
//   FABLE_RETAIL_CTCOPINIONSOURCE_POSTVIRTUALDEED; members VirtualDeed +0x80, VirtualDeedID +0x84, FrameToClearVirtualDeed +0x88 (Ego_r TPI
//   at retail offsets, 4 lower than the PDB: STLport vector). Ego_r.pdb + FableWin.pdb ?PostVirtualDeed@CTCOpinionSource@@QAEXW4EOpinionDeedType@@M@Z;
//   identity (NF542-2): retail 0x0089C560 calls 0x007712F0 last where Ego_r 0x008DAC50 (EntityPostOpinionDeedToAll) calls PostVirtualDeed,
//   and the bodies match field for field. CWorld::GetFrame and CMainGameComponent::GetConstantFPS come from their engine headers.
//   Was the placeholder self ?OnActivate@CTCOpinionSource_007712f0@@QAEXJM@Z on a row-local model, with row-local CWorld / CMainGameComponent.
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CTCOPINIONSOURCE_POSTVIRTUALDEED
#include "engine/CTCOpinionSource.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"

void CTCOpinionSource::PostVirtualDeed(EOpinionDeedType deed, float duration)
{
    ++VirtualDeedID;
    VirtualDeed = deed;
    long framesPerSecond = CMainGameComponent::GetConstantFPS();
    FrameToClearVirtualDeed = (long)((float)CWorld::GetFrame() + (float)framesPerSecond * duration);
}
