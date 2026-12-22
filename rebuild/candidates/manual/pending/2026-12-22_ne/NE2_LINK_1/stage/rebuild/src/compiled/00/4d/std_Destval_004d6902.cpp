// std::pair<CCharString, CTCBase::CRegisteredTCInfo>::~pair() -- destroy one entry of the thing-component registry: the info's Name +0x0C, then the key string +0x00
// Leaf: ??1?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D6902, 19 bytes, thiscall, the key string's destructor as the tail `jmp`; size-optimised TU.
// Name: Ego_r.pdb 0x004F45B8 (release\tc_register.obj) / FableWin.pdb 0x01BC6F78 have this spelling. Callers: CTCBase::RegisterTCs 0x004EE23F (the temporary pair of every
//   registration) and the scalar deleting destructor 0x004D796E. Was the stand-in @FableDestVal_004d6902@4 (catalogued std::_Dest_val of a CMusicManager pair).
// Callees: CCharString::~CCharString 0x0099EAE0 (twice).
// Body: the implicit destructor of the shared std::pair over engine/CTCBase.h's CRegisteredTCInfo (AllocFunc +0, DriverType +4, Name +8). The helper below only makes
//   VC7.1 emit the implicit ??1 COMDAT; it is not a retail function.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCBase.h"

typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> TRegisteredTCPair;

namespace {
void EmitRegisteredTCPairDestructor(TRegisteredTCPair* p)   // emits the implicit ??1; not a retail function
{
    p->TRegisteredTCPair::~TRegisteredTCPair();
}
}
