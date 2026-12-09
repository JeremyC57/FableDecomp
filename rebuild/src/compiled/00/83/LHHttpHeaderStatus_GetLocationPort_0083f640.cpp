// LHNetworkLib::LHHttpHeaderStatus::GetLocationPort() -- parse the Location header (ParseLocationData 0x0083F420), then return the parsed port hsPort (+0x44)
// Leaf: ?GetLocationPort@LHHttpHeaderStatus@LHNetworkLib@@QAEGXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083F640, thiscall, plain `ret`. Callee: 0x0083F420.
// Names (agent DEF71, 2026-12-09, run lhhttp; queue line acctB_b13a1 0x0083F640): Ego_r.pdb 0x0084E800 + FableWin.pdb 0x029E6310
//   ?GetLocationPort@LHHttpHeaderStatus@LHNetworkLib@@QAEGXZ; the self was the free __fastcall stand-in ?GetLocationPort@@YIGPAUS@@@Z over a
//   row-local padded struct. Ported onto engine/LHHttpHeaderStatus.h (FABLE_RETAIL_LHHTTPHEADERSTATUS_LOCATION, the retail struct; the new
//   FABLE_RETAIL_LHHTTPHEADERSTATUS_GETLOCATIONPORT_DECL_ONLY declares the member without the inline body row 0x008411D0 expands). Bytes unchanged.
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTPHEADERSTATUS_LOCATION
#define FABLE_RETAIL_LHHTTPHEADERSTATUS_GETLOCATIONPORT_DECL_ONLY
#include "engine/LHHttpHeaderStatus.h"

namespace LHNetworkLib {

unsigned short LHHttpHeaderStatus::GetLocationPort()
{
    ParseLocationData();
    return hsPort;
}

}
