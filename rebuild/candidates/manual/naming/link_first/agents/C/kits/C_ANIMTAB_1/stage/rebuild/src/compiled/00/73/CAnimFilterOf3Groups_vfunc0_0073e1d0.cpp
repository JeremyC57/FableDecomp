// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073E1D0.
// CAnimFilterOf3Groups::operator()(const CAnimationEntry& entry) const -- accept an animation in any of three named groups.
// Retail: 0x0073E1D0, 278 bytes; vtable 0x01267480 slot 0.
// Leaf: ??RCAnimFilterOf3Groups@@UBE_NABVCAnimationEntry@@@Z
// Filter layout agrees with landed Clone 0x0073E2F0: strings +4/+8/+c, CRCs +10/+14/+18.
// Entry group ID +8 agrees with sibling filter 0x0073E940; string data text pointer +0.
// Callee: CDefStringTable::GetStringAsCharArray 0x009D49F0; table 0x013CA828.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_GETASCHARARRAY
#define FABLE_RETAIL_CDEFSTRINGTABLE_ASCHARARRAY
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include <string.h>
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimFilterOf3Groups.h"

bool CAnimFilterOf3Groups::operator()(const CAnimationEntry& entry) const
{
    return !strcmp(entry.GroupName.GetAsCharArray(), Group1.GetAsCharArray()) ||
           !strcmp(entry.GroupName.GetAsCharArray(), Group2.GetAsCharArray()) ||
           !strcmp(entry.GroupName.GetAsCharArray(), Group3.GetAsCharArray());
}
