// CTCLook::GetHeadPos() -- the head position: when the global head-position override flag is set ask the parent creature (GetHeadPos(false)), otherwise return the cached CachedHeadPos
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00751B30, length 64 bytes.
// Callees: CThingCreatureBase::GetHeadPos(bool) @ 0x00661B40 (C3DVector by hidden pointer, our own result pointer passed on).
// Global: the byte flag @ 0x013BAE1B (tested first; set = always query the creature).
// Layout (local model, no engine header): PParentCreature +0x10; TargetAcquired +0xa0 and CachedHeadPos +0xa1 (PDB +0xa4/+0xa5,
// minus 4 after the 12-byte retail vector TurningAnims; the PDB already places the C3DVector unaligned right after the bool,
// so the record is packed here to keep it at +0xa1). Shape: a C3DVector with a user constructor comes back through the
// hidden pointer (`ret 4`, eax = result); the cached copy is three dword moves through edx/ecx, which needs the
// memberwise user copy constructor (the implicit copy of the packed member is a block copy through esi).
// Leaf: ?GetHeadPos@CTCLook@@ABE?AVC3DVector@@XZ
// Name (NF120, PRIORITY q5147): Ego_r.pdb 0x00763230 / FableWin.pdb 0x025B4F90 ?GetHeadPos@CTCLook@@ABE?AVC3DVector@@XZ (private const,
//   hidden result); the landed callers 0x00753380 / 0x007534B0 bind this spelling. Was public non-const (QAE); the row's local model is
//   respelled in place.
#include "engine/C3DVector.h"

class CThingCreatureBase { public:
public:
    C3DVector GetHeadPos(bool) const;   // 0x00661B40
};

// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE1B binds ?CheapHeadLooking@CTCAIScratchpad@@2_NA (was the descriptive g_bQueryCreatureHeadPos): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

#pragma pack(push, 1)
class CTCLook { public:
    unsigned char       _pad_0x00[0x10];
    CThingCreatureBase* PParentCreature;         // +0x10
    unsigned char       _pad_0x14[0xa0 - 0x14];
    bool                TargetAcquired;          // +0xa0 (PDB +0xa4)
    C3DVector           CachedHeadPos;           // +0xa1 (PDB +0xa5)
private:
    C3DVector GetHeadPos() const;
};
#pragma pack(pop)

C3DVector CTCLook::GetHeadPos() const
{
    if (CTCAIScratchpad::CheapHeadLooking)
        return PParentCreature->GetHeadPos(false);
    return CachedHeadPos;
}