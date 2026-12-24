// CNetworkClient::CNetworkClient() -- the base, the embedded server and the client's own event package are constructed
// Leaf: ??0CNetworkClient@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00419323, 47 bytes.
// Identity: the table it stores, 0x0122EDAC, is CNetworkClient's and the one at +0x08, 0x0122ED30, CNetworkServer's (RTTI); Ego_r.pdb and FableWin.pdb have the constructor under this name.
//   Callees: CInitBaseClass::CInitBaseClass 0x0099A310 (its own base, and the server's through the server's inline constructor), CGameEventPackage::CGameEventPackage 0x00419220 for the member at +0x2010.
// The unit also writes the class table and with it the deleting destructor 0x00419365, an Option S thin row of it.
#define FABLE_RETAIL_CNETWORKCLIENT_UPDATE
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CNETWORKCLIENT_SERVER_MEMBER
#define FABLE_RETAIL_CNETWORKCLIENT_EVENTPACKAGE_MEMBER
#define FABLE_RETAIL_CNETWORKCLIENT_CTOR              // the constructor, and the destructor without a body: the deleting destructor calls 0x00419352
#define FABLE_RETAIL_CGAMEEVENTPACKAGE
#define FABLE_RETAIL_CGAMEEVENTPACKAGE_CTOR
#include "engine/CNetworkClient.h"
#pragma optimize("s",on)

CNetworkClient::CNetworkClient()
{
}
