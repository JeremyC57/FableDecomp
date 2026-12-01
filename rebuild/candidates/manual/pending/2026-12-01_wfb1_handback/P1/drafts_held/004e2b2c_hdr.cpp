// CParticleAttacherDef::~CParticleAttacherDef() -- the compiler-generated destructor: release ParticlesToAttach (+0x28), the STLport vector<NParticleAttachment::CParticleAttachmentInfo>, then the inline base chain down to
//   CDefPointeeBase (its vftable store is the only one left) and the out-of-line ~CResource 0x009FC550 as the tail jump
// Leaf: ??1CParticleAttacherDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E2B2C, thiscall; size-optimised def TU (`pop ecx` after free).
// Identity: its only caller is the scalar deleting destructor 0x004E2B10 in slot 0 of vtable 0x01242364, RTTI .?AVCParticleAttacherDef@@ :
//   CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource; FableWin.pdb ??1CParticleAttacherDef@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), ??_7CDefPointeeBase@@6B@ (the inline ~CDefPointeeBase's vftable store),
//   CResource::~CResource 0x009FC550.
// Port: engine/CParticleAttacherDef.h (the new header this row asks the header lane for, F-B1-2; proven here through an overlay).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CParticleAttacherDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes, F519-3: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable of its own); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCParticleAttacherDef(CParticleAttacherDef* def)
{
    def->CParticleAttacherDef::~CParticleAttacherDef();
}
