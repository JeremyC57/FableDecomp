// CNetworkClient::WaitForSync() -- does nothing in Fable.exe
// Leaf: ?WaitForSync@CNetworkClient@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE9C0, 1 byte. Its caller is CMainGameComponent::Run 0x004189C2.
// Name: Ego_r.pdb and FableWin.pdb; Run in FableWin.exe calls it first, as in Fable.exe.
#define FABLE_RETAIL_CNETWORKCLIENT_UPDATE
#define FABLE_RETAIL_CNETWORKCLIENT_WAITFORSYNC
#include "engine/CNetworkClient.h"

void CNetworkClient::WaitForSync()
{
}
