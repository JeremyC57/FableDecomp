// CSkeletalMorphDef::~CSkeletalMorphDef() -- the compiler-generated destructor: release SkeletalMorphs (+0x28), the CArray<CDefString> (an STLport vector), then the inline base chain down to
//   CDefPointeeBase (its vftable store is the only one left) and the out-of-line ~CResource 0x009FC550 as the tail jump
// Leaf: ??1CSkeletalMorphDef@@UAE@XZ
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E3E0B, thiscall; size-optimised def TU (`pop ecx` after free).
// Identity: its only caller is the scalar deleting destructor 0x004E3DEF in slot 0 of vtable 0x012429EC, RTTI .?AVCSkeletalMorphDef@@ :
//   CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource; Ego_r.pdb / FableWin.pdb ??1CSkeletalMorphDef@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), ??_7CDefPointeeBase@@6B@ (the inline ~CDefPointeeBase's vftable store),
//   CResource::~CResource 0x009FC550.
// Layout: Ego_r.pdb CSkeletalMorphDef members at the retail offsets (packed 0x25-byte def base, 12-byte STLport containers). No engine header
//   models CSkeletalMorphDef (engine/_quarantine/CSkeletalMorphDef.h is a generated pad model with the base flattened: it has no base class to destroy),
//   so it is declared here on the shared engine/CSubDefClassBase.h model (the landed CBrainDef 0x00459ABE form).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include <stddef.h>
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CArray.h"

class CSkeletalMorphDef : public CSubDefClassBase {           // Ego_r.pdb CSkeletalMorphDef (retail 0x34: the STLport CArray is 12 bytes)
public:
    CArray<CDefString> SkeletalMorphs;                        // +0x28
};
FABLE_STATIC_ASSERT(offsetof(CSkeletalMorphDef, SkeletalMorphs) == 0x28);
FABLE_STATIC_ASSERT(sizeof(CSkeletalMorphDef) == 0x34);

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable of its own); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCSkeletalMorphDef(CSkeletalMorphDef* def)
{
    def->CSkeletalMorphDef::~CSkeletalMorphDef();
}
