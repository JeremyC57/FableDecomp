// Byte-exact reconstruction of LHNetworkLib::LHHttp2::IsDataAvailable() @ 0x0083ea50
// Leaf: ?IsDataAvailable@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@XZ
// Identity: Ego_r.pdb and FableWin.pdb name the member; its caller 0x0083EFE0 binds it. LSocket::IsReadable 0x008F8210 is the callee.
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_RECEIVEDOCUMENT
#include "engine/LHHttp2.h"
#include "engine/LSocket.h"

namespace LHNetworkLib {

LH_RETURN LHHttp2::IsDataAvailable()
{
    if (Host)
        return Host->IsReadable(0) ? LH_OK : LH_FAIL;
    return LH_ERROR;
}

}
