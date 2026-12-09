// CWorldMap::GetLoadedRegion() const -- the index of the loaded region
// Leaf: ?GetLoadedRegion@CWorldMap@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FB150, 7 bytes: `mov eax,[ecx+9Ch] ; ret`.
// Respell + header port (agent DEF70, 2026-12-09, run glr; queue lines 561 / c648 / cg10 / land1011di): was the free stand-in
//   ?DrawGetEnvironment@@YIHPBE@Z (a propagated manifest label over a byte-pointer parameter). Ego_r.pdb 0x004CE7C0 and FableWin.pdb
//   0x01C82DE0 spell it ?GetLoadedRegion@CWorldMap@@QBEJXZ, the only spelling the binding table has for this address; LoadedRegion is
//   engine/CWorldMap.h's member at +0x9C (Ego_r layout). Bytes unchanged.
#define FABLE_RETAIL_CWORLDMAP
#include "engine/CWorldMap.h"

long CWorldMap::GetLoadedRegion() const
{
    return LoadedRegion;
}
