// LHNetworkLib::LHHttp2::HelperGetDocument(bool redirected) -- blocking GET driver: pump SendRequestAsync until the request is out, pump ReceiveHeaderAsync until the header is in, read the status; 200 pumps ReceiveDocumentAsync to completion, a 3xx with a Location reconnects to the new host/URI and recurses once per hop
// Grade: RELOCATION_MATCH (fg, no flags) -- B13A run 1: the old residue (the materialised Open()==LH_OK && PrepareRequest()==8 bool at [esp+0xa], retail [esp+0xb] sharing the allocator temporary's byte) closes when the TU has the body of STLport basic_string(const char*, const allocator&) (still called out of line, 0x00568440; overlay opt-in FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED): with the callee visible c2 lets the empty allocator temporary share the bool's slot (GOTCHAS 177 / 314).
// Leaf: ?HelperGetDocument@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008411D0, 510 bytes + 2 int3, thiscall `ret 4`, LH_HTTP_STATUS in eax.
// Identity: Ego_r.pdb ?HelperGetDocument@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@_N@Z (debug build 0x0084FD20, after
//   GetHeader(LHHttpHeaderStatus&)); its only caller is itself (0x008413B4, `push 1`). The catalog's
//   "LHHttp2_HandleResponse" is descriptive.
// Callees: LHHttpHeaderStatus ctor 0x00569C50 / dtor 0x00569D30 / Reset 0x0083FB60 / ParseLocationData 0x0083F420 /
//   GetLocationHost 0x0083F5C0 / GetLocationURI 0x0083F600 (GetLocationPort 0x0083F640 inline), LHHttp2 SendRequestAsync
//   0x008405F0 / ReceiveHeaderAsync 0x00840740 / GetHeader(LHHttpHeaderStatus&) 0x00840B60 / ReceiveDocumentAsync
//   0x0083EFE0 / Close 0x00840070 / Reset 0x0083FF80 / Open(const string&, unsigned short) 0x0083FB20 (landed as
//   SetConnectionDetails, proven wrong: Ego_r 0x0084E950 / FableWin 0x029E7210 Open(string, port) stores host + port then calls
//   Open(), as retail does; SetConnectionDetails returns 0 without Open(); NAME_FIXES.tsv) / PrepareRequest 0x008400B0, STLport operator!=(string,
//   const char*) 0x00566EA0 (cdecl), string(const char*, const allocator&) 0x00568440, free 0x00BFEA14.
// Strings: "" 0x0122D70E.
// Headers: engine/LHHttp2.h + engine/LHHttpHeaderStatus.h (retail opt-ins) on stlport/fable_string.h; overlay opt-ins in hdr/README.md.
// Layout: LHHttp2 CurrForwarding +0x6C; LHHttpHeaderStatus (retail STLport strings, 0x48 bytes) hsServerCode +0,
//   hsLocation +0x1C, hsPort +0x44 (the landed ctor 0x00569C50).
// Shape: three `do ... while (ret != a && ret != b && ret != c)` pumps (VC7.1 clones the epilogue onto each loop's
//   fall-through exit); the redirect range test is unsigned (`jb`/`jae`: an enum compares signed under VC7.1, so the
//   code is read through `unsigned long`); the Open && PrepareRequest condition owns four conditional temporaries
//   (host string 1, allocator 2 -- STLport's user-declared `~allocator() {}` -- the "" string 4, URI string 8) whose
//   flags live in ebx and whose STLport destructors (`if (p) free(p)`) run inline before the materialised bool is tested.
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_SENDREQUEST
#define FABLE_RETAIL_LHHTTP2_RESET
#define FABLE_RETAIL_LHHTTP2_GETHEADER
#define FABLE_RETAIL_LHHTTP2_RECEIVEDOCUMENT
#define FABLE_RETAIL_LHHTTP2_HELPERGETDOCUMENT
#define FABLE_RETAIL_LHHTTPHEADERSTATUS_LOCATION
#define FABLE_RETAIL_LHHTTPHEADERSTATUS_RESET
#define FABLE_RETAIL_LHHTTPHEADERSTATUS_GETLOCATIONPORT
#define FABLE_RETAIL_SCOREBOARD_TRANSACTION_PASS28
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_STLP_STRING_NE_CSTR_OUTOFLINE
#include "stlport/fable_string.h"
#include "engine/LHHttp2.h"
#include "engine/LHHttpHeaderStatus.h"

namespace LHNetworkLib {

LH_HTTP_STATUS LHHttp2::HelperGetDocument(bool redirected)
{
    LH_HTTP_STATUS ret = HTTP_STATUS_ERROR;                // FableWin 0x029E9D4E (dead in retail)
    LHHttpHeaderStatus status;

    if (!redirected)
        CurrForwarding = 0;

    do {
        ret = SendRequestAsync();
    } while (ret != HTTP_STATUS_NO_REQUEST_PREPARED && ret != HTTP_STATUS_REQUEST_SENT && ret != HTTP_STATUS_SENDING_ERROR);

    if (ret == HTTP_STATUS_REQUEST_SENT) {
        do {
            ret = ReceiveHeaderAsync();
        } while (ret != HTTP_STATUS_HEADER_RECEIVED && ret != HTTP_STATUS_RECEIVING_ERROR && ret != HTTP_STATUS_TIMEOUT_ERROR);
        if (ret == HTTP_STATUS_HEADER_RECEIVED) {
            GetHeader(status);
            if (status.hsServerCode == HTTP_DOCUMENT_FOUND) {
                do {
                    ret = ReceiveDocumentAsync();
                } while (ret != HTTP_STATUS_DOCUMENT_RECEIVED && ret != HTTP_STATUS_RECEIVING_ERROR && ret != HTTP_STATUS_TIMEOUT_ERROR);
            }
            else if ((unsigned long)status.hsServerCode >= HTTP_DOCUMENT_MULTIPLE_CHOICES && (unsigned long)status.hsServerCode < HTTP_BAD_REQUEST
                     && status.hsLocation != "") {
                Close();
                Reset();
                if (Open(status.GetLocationHost(), status.GetLocationPort()) == LH_OK
                    && PrepareRequest(GET, status.GetLocationURI(), 0, "", 0) == HTTP_STATUS_DOCUMENT_PREPARED) {
                    status.Reset();
                    ret = HelperGetDocument(true);
                }
            }
        }
    }
    return ret;
}

}