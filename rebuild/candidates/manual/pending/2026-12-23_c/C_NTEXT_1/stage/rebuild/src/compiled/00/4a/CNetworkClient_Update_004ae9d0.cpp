// CNetworkClient::Update(long, unsigned long, unsigned long) -- a local game takes over the frame number and the two checksums
// Leaf: ?Update@CNetworkClient@@QAEXJKK@Z
// Name: all three PDBs.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE9D0, 43 bytes.
#define FABLE_RETAIL_CNETWORKCLIENT_UPDATE
#include "engine/CNetworkClient.h"

void CNetworkClient::Update(long frame, unsigned long checksum1, unsigned long checksum2)
{
    if (LocalGame) {
        LocalFrame = frame;
        Checksum1 = checksum1;
        Checksum2 = checksum2;
    }
}
