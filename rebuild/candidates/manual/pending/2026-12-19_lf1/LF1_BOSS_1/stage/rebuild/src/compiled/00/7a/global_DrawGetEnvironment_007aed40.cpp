// CTCBoss::GetStrikesSinceHitHero -- LF1 link-first respell (group 1)
// Leaf: ?GetStrikesSinceHitHero@CTCBoss@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007AED40
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb 0x007B0690 + FableWin.pdb 0x026D1390 ?GetStrikesSinceHitHero@CTCBoss@@QAEJXZ (`mov eax,[ecx+14h] ; ret`: StrikesSinceHit), between the landed IncrementStrikesSinceHitHero 0x007AED30 and ResetStrikesSinceHitHero 0x007AED50 in both PDBs and retail.
//   Was the stand-in `DrawGetEnvironment`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CTCBOSS_STRIKES
#define FABLE_RETAIL_CTCBOSS_GETSTRIKESSINCEHITHERO
#include "engine/CTCBoss.h"

long CTCBoss::GetStrikesSinceHitHero()
{
    return StrikesSinceHit;
}
