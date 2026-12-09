// LHNetworkLib::LHHttp2::Close() -- closes and deletes the host socket, clears the pointer, resets the connection state; returns LH_RETURN 0
// Leaf: ?Close@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@XZ
// Respell (agent DEF71, 2026-12-09, run lhhttp; queue line acctB_b13a1 0x00840070): the self was ?Close@LHHttp2@LHNetworkLib@@QAEJXZ (a `long` return in the
//   row-local model); Ego_r.pdb 0x0084EB80 + FableWin.pdb 0x029E7710 return LH_RETURN (engine/LHNetworkTypes.h). Bytes unchanged.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00840070, 55 bytes (+ int3 padding). Ego_r.pdb ?Close@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@XZ.
// Callees: LHNetworkLib::LSocket::Close @ 0x008F8C70, LHNetworkLib::LSocket::~LSocket @ 0x008F9780 (landed; manifest "CWound::Kill" is propagated),
// operator delete @ 0x00BFE9BC, LHHttp2::Reset @ 0x0083FF80 (manifest "LHHttp2_Clear"; it deletes Host and empties the
// strings and headers, the PDB's Reset).
// Layout: engine/LHHttp2.h (Host +0).
// Header port (agent DEF72, 2026-12-09, run lhmod; DEF71 DEBT 00840070 00563410): the row-local LHHttp2 / LSocket / string / vector models are
//   gone; the class is engine/LHHttp2.h (FABLE_RETAIL_LHHTTP2 + _DTOR for Close + _RESET), the socket engine/LSocket.h (the form of the landed
//   ~LHHttp2 0x008410D0, which carries this body inline). The two socket callees are now referenced as LHNetworkLib::LSocket members
//   (Ego_r.pdb + FableWin.pdb ?Close@LSocket@LHNetworkLib@@QAE_NXZ / ??1LSocket@LHNetworkLib@@QAE@XZ; both already in the table, witness
//   0x0090AA40), not as the global stand-in LSocket the self rows 0x008F8C70 / 0x008F9780 still carry (T3 nf308 family unit).
// Shape: `delete Host` re-reads the member after the Close call (null test + destructor + operator delete), the clear sits
// inside the outer if; the edi push is shrink-wrapped into that block.
#include <string.h>
#pragma intrinsic(strlen)
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_DTOR
#define FABLE_RETAIL_LHHTTP2_RESET
#define FABLE_RETAIL_LSOCKET_DTOR
#define FABLE_RETAIL_LSOCKET_SEND_PASS23
#include "rebuild_abi.h"
#include "engine/LHHttp2.h"
#include "engine/LSocket.h"

namespace LHNetworkLib {

LH_RETURN LHHttp2::Close()
{
    if (Host) {
        Host->Close();
        delete Host;
        Host = 0;
    }
    Reset();
    return LH_OK;
}

}
