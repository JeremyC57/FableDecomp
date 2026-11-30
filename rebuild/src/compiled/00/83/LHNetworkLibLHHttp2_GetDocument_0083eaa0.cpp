// LHNetworkLib::LHHttp2::GetDocument(char* buffer) -- copies every non-null received document part back to back into the caller's buffer; returns LH_HTTP_STATUS 1000
// Leaf: ?GetDocument@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@PAD@Z
// NF543 (2026-11-30; item 1, NF542 screen, NF533-1 header test): the self ?GetDocument@LHHttp2@LHNetworkLib@@QAEJPAD@Z respelled to the Ego_r.pdb / FableWin.pdb spelling
//   ?GetDocument@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@PAD@Z (returns LHNetworkLib::LH_HTTP_STATUS, from engine/LHNetworkTypes.h: R489-3; 1000 = HTTP_STATUS_OK); engine/LHHttp2.h declares it so. Old spelling bound by this row only (tracker rec).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083EAA0, 96 bytes. Intrinsic memcpy (rep movsd/movsb). Ego_r.pdb
// ?GetDocument@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@PAD@Z.
// Layout: retail LHHttp2 offsets (engine/LHHttp2.h is the PDB layout and does not fit retail; see GetDocumentSize 0x0083EA70):
// DocumentParts (vector<LHHttpDocumentParts*>) +0x884.
// Shape: `this` spilled to the push-ecx slot (rep movs takes ecx) and reloaded after each copy; the end pointer is re-read
// every iteration because the copy may alias it. The status is the constant 1000 (0x3E8).
extern "C" void* __cdecl memcpy(void* dest, const void* source, unsigned int count);
#pragma intrinsic(memcpy)
#include "engine/LHNetworkTypes.h"
struct LSocket;                                    // global, as the landed LSocket rows bind it

struct CRetailString {                             // STLport basic_string<char>, 12 bytes in retail (global, the landed 0x00841E90 name)
    char* _M_start;
    char* _M_finish;
    char* _M_end_of_storage;
};

namespace LHNetworkLib {


struct LHHttpDocumentParts {                       // Ego_r.pdb, 12 bytes (destructor 0x0083EA10)
    char*         Buffer;                          // +0x00
    unsigned long BufferLength;                    // +0x04
    unsigned long CurrBufPos;                      // +0x08
};

struct LDocumentPartVector {                       // STLport vector<LHHttpDocumentParts*>, 12 bytes in retail
    LHHttpDocumentParts** _M_start;
    LHHttpDocumentParts** _M_finish;
    LHHttpDocumentParts** _M_end_of_storage;
    LHHttpDocumentParts** begin() { return _M_start; }
    LHHttpDocumentParts** end() { return _M_finish; }
};

class LHHttp2 { public:                                   // retail offsets (Ego_r.pdb names; its 0x1C-byte strings shift every field)
    LSocket*            Host;                      // +0x000
    CRetailString       Hostname;                  // +0x004
    unsigned short      Port;                      // +0x010
    CRetailString       PreparedRequest;           // +0x014
    unsigned long       RequestBytesSent;          // +0x020
    unsigned long       RequestLength;             // +0x024
    unsigned char       _pad028[0x48];             // +0x028 MyHeaders, ReceivedHeaders, TimeOutValue .. CurrForwarding
    char                CurrentHeaderPart[2048];   // +0x070
    unsigned long       CurrentHeaderPos;          // +0x870
    CRetailString       ProxyHost;                 // +0x874
    unsigned long       ProxyPort;                 // +0x880
    LDocumentPartVector DocumentParts;             // +0x884
    unsigned long       DocumentEncoding;          // +0x890
    unsigned long       DocumentEstimatedLength;   // +0x894
    unsigned long       DocumentLength;            // +0x898
    LH_HTTP_STATUS GetDocument(char* buffer);
};

LH_HTTP_STATUS LHHttp2::GetDocument(char* buffer)
{
    unsigned long offset = 0;
    for (LHHttpDocumentParts** it = DocumentParts.begin(); it != DocumentParts.end(); ++it) {
        LHHttpDocumentParts* part = *it;
        if (part) {
            memcpy(buffer + offset, part->Buffer, part->BufferLength);
            offset += part->BufferLength;
        }
    }
    return HTTP_STATUS_OK;
}

}