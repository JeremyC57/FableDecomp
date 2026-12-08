// CTCLightningNode::CLightningBranch::~CLightningBranch() -- kill the branch's effect thing (+0x08) and strip component 0x10b from its target thing (+0x00) unless either is already flagged dead, then destroy both intelligent pointers
// Leaf: ??1CLightningBranch@CTCLightningNode@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F2360, length 112 bytes.
// Name (NFB7 2026-12-08, run deletedata): Ego_r.pdb 0x007EB810 + FableWin.pdb 0x027AE830 ??1CLightningBranch@CTCLightningNode@@QAE@XZ (the nested
//   class); was the unscoped ??1CLightningBranch@@QAE@XZ (a row-local top-level CLightningBranch). Callers: the scalar deleting destructor 0x007F3DC0
//   and CCountedPointer<CTCLightningNode::CLightningBranch>::DeleteData 0x007F3F00 (respelt in the same run).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three calls per pointer), CThing::Kill(bool) @ 0x004C9B80,
//          CThing::RemoveTC(long) @ 0x004C9840 (manifest "CBaseObject::OnPropertyChanged" is propagated; see GOTCHAS
//          chunk 140), CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (members last first, the
//          last one a tail jump).
// Shape: the shared engine/CTCLightningNode.h nested CLightningBranch (FABLE_RETAIL_CTCLIGHTNINGNODE_FRAMEUPDATE; its destructor declared by
//   FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL): two 8-byte intelligent pointers (PTarget +0x00, PEffect +0x08, descriptive names) and the
//   long +0x10; the dead flag is bit 0 of the thing's byte +0x91; every use calls GetPItem again (no local).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCLIGHTNINGNODE_FRAMEUPDATE
#define FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCLightningNode.h"

CTCLightningNode::CLightningBranch::~CLightningBranch()
{
    if (PEffect.Get() && !PEffect.Get()->IsDead())
        PEffect.Get()->Kill(true);
    if (PTarget.Get() && !PTarget.Get()->IsDead())
        PTarget.Get()->RemoveTC((ETCInterfaceType)(0x10b));
}
