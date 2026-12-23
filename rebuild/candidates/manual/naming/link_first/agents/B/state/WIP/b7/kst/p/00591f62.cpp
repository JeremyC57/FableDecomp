// std::pair<CCharString, CCharString>::~pair() -- destroy second, then first (tail jump)
// Leaf: ??1?$pair@VCCharString@@V1@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00591F62, 19 bytes, thiscall; size-optimised TU.
// Name: Ego_r.pdb and FableWin.pdb. Callers: _List_base<pair<CCharString, CCharString> >::clear 0x00593764 (its list is the one 0x00593B03 destroys) and the
//   deleting destructor 0x00592701. Callee: CCharString::~CCharString 0x0099EAE0, twice. Was the stand-in Pair::Destroy.
// Body: the implicit destructor of the shared std::pair. The helper below only makes VC7.1 emit it; it is not a retail function.
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#pragma optimize("s", on)

typedef std::pair<CCharString, CCharString> TStringPair;

void EmitStringPairDestructor(TStringPair* p)
{
    p->TStringPair::~TStringPair();
}
