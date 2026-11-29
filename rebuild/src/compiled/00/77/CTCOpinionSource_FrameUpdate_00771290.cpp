// CTCOpinionSource::FrameUpdate() -- clears the virtual deed once the world frame reaches FrameToClearVirtualDeed
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00771290, length 38 bytes.
// Callees: CWorld::GetWorldFrame() @ 0x0049D870 (static; returns the frame global, manifest label
// "GFGetPreMainMemoryUsed" is propagated).
// Retail CTCOpinionSource offsets (the PDB's 16-byte DefStack vector is 12 bytes in retail): VirtualDeed +0x80,
// VirtualDeedID +0x84, FrameToClearVirtualDeed +0x88 (unsigned: `jb`).
// Shape: the frame getter is a plain static call (no GetWorld, nothing in ecx); the deed is cleared with an immediate store.
class CWorld { public:
    static long __fastcall GetFrame();                    // 0x0049D870
};

// NF486 class port (2026-11-29, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase_00771290`; CTCOpinionSource stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCOpinionSource : public CTCBase { public:
    unsigned char _pad0c[0x80 - 0x0c];
    long          VirtualDeed;                      // +0x80 EOpinionDeedType
    long          VirtualDeedID;                    // +0x84
    unsigned long FrameToClearVirtualDeed;          // +0x88
    void FrameUpdate();
};

void CTCOpinionSource::FrameUpdate()
{
    if (VirtualDeed != 0 && (unsigned long)CWorld::GetFrame() >= FrameToClearVirtualDeed)
        VirtualDeed = 0;
}