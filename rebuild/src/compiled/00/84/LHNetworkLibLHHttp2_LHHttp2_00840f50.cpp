// LHNetworkLib::LHHttp2::LHHttp2() -- the HTTP client's constructor: the five STLport strings (Hostname, PreparedRequest, both header strings, ProxyHost) built empty in their 8-byte blocks and the three vectors nulled, then the body clears the socket, re-assigns the request / hostname / proxy strings to "", sets the 60 s time-out and 10 forwardings, and zeroes the transfer state and the document buffer
// Leaf: ??0LHHttp2@LHNetworkLib@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00840F50, 374 bytes (padded to 384), `__fastcall`, returns `this`, plain `ret`; no EH frame
//   (the network library TU, like the landed LAddress ctor 0x00841E90, has no unwind state for its member strings).
// Callees: malloc @ 0x00BFEA0E (each string's 8-byte initial block), basic_string<char>::assign(const char*, const char*)
//   @ 0x005693B0 with the empty literal 0x0122D70E as both bounds.
// Layout: the landed LHHttp2::Reset 0x0083FF80 (Ego_r.pdb names, retail offsets): Host +0, Hostname +4, Port +0x10,
//   PreparedRequest +0x14, MyHeaders +0x28 / ReceivedHeaders +0x40 (vector<string> + HeaderString), TimeOutValue +0x58, ...,
//   ProxyHost +0x874, ProxyPort +0x880, DocumentParts +0x884, ..., CurrentDocumentChunk +0x10a4.
// Shape: the landed LAddress string model (_String_base nulls start / finish / the _STLP_alloc_proxy end, then allocates and
//   terminates); vectors as STLport _Vector_base with the proxy end member; the body in the order the stores sit between
//   the assign calls (Host before the PreparedRequest assign, Port before the Hostname assign, ProxyPort after the ProxyHost
//   assign); one zero register (ebx), the CurrentDocumentPart memset as `rep stosd`.
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_SCOREBOARD
#include "engine/LHHttp2.h"
#include "stlport/fable_string_bodies.h"
extern template std::string& std::string::assign(const char*, const char*);   // 0x005693B0, emitted by its own unit
#include <string.h>
#pragma intrinsic(memset)

namespace LHNetworkLib {

LHHttp2::LHHttp2()
{
    Host = 0;
    PreparedRequest = "";
    Port = 0;
    Hostname = "";
    TimeOutValue = 60;
    ActionStartTime = 0;
    CurrentAction = 0;
    CurrentHeaderPos = 0;
    CurrDownSize = 0;
    ActionStarted = false;
    DocumentLength = 0;
    Forwardings = 10;
    CurrForwarding = 0;
    DocumentEstimatedLength = 0;
    memset(CurrentDocumentPart, 0, sizeof(CurrentDocumentPart));
    CurrentDocumentPos = 0;
    InChunkMode = false;
    CurrentDocumentChunk = 0;
    ProxyHost = "";
    ProxyPort = 0;
}

}