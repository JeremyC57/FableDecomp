// LHNetworkLib::LHHttpHeaderStatus::LHHttpHeaderStatus() -- HTTP response status record: build the header block and the three strings, then reset code, location, host, URI and port
// Leaf: ??0LHHttpHeaderStatus@LHNetworkLib@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00569C50, 218 bytes, thiscall, plain `ret` (returns this). Callers:
//   CTCHeroOnlineScoreboard::UpdateTransaction 0x0055FB80 (landed; it names this the 0x48-byte "CHttpResponse"
//   record passed to LHHttp2::ParseResponseLine) at 0x0055FBA0 / 0x0055FBC6, and 0x008411E3 in the LHHttp2 code.
//   Ego_r.pdb names the type: `??0LHHttpHeaderStatus@LHNetworkLib@@QAE@XZ`. The catalog label
//   "Transaction_InitializeVectors" is descriptive.
// Callees: malloc @ 0x00BFEA0E (each STLport string's 8-byte initial block), basic_string::assign(const char*,
//   const char*) @ 0x005693B0 (x3, `= ""`).
// Layout: Ego_r.pdb LHHttpHeaderStatus with retail STLport 12-byte strings/vectors (0x48 bytes): hsServerCode +0,
//   hsDocumentHeader +4 (LHHttpHeaders: vector<string> HdrDocumentHeader +4, string HeaderString +0x10),
//   hsLocation +0x1C, hsDocumentSize +0x28 (left unset), hsHost +0x2C, hsURI +0x38, hsPort +0x44 (ushort).
// Shape: members built in declaration order (vector: three zeros; each string: the STLport 4.5 default ctor --
//   zeroed _String_base, malloc(8), terminator), then the body resets the status: code = -1, the three
//   strings `= ""` (operator=(const char*) -> assign(s, s + length(s)), the length folding to 0), port = 0.
// Source: the shared engine/LHHttpHeaderStatus.h and std::string (link-first, C_LHNET_2); the row-local models are gone.
#include <string.h>
#pragma intrinsic(strlen)
extern "C" void* __cdecl malloc(unsigned int size);                              // 0x00BFEA0E
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_SCOREBOARD   // the copy of ~LHHttpHeaders 0x00569C30 equals retail's
#define FABLE_RETAIL_LHHTTPHEADERSTATUS_LOCATION
#define FABLE_RETAIL_SCOREBOARD_TRANSACTION_PASS28
#include "engine/LHHttp2.h"
#include "engine/LHHttpHeaderStatus.h"

namespace LHNetworkLib {

LHHttpHeaderStatus::LHHttpHeaderStatus()
{
    hsServerCode = HTTP_NOT_DEFINED;
    hsLocation = "";
    hsHost = "";
    hsURI = "";
    hsPort = 0;
}

}
