// CCreatureModeDef::~CCreatureModeDef() -- the compiler-generated destructor: release AvailableIdleModes (+0x34), the STLport vector<long>, then the inline base chain down to
//   CDefPointeeBase (its vftable store is the only one left) and the out-of-line ~CResource 0x009FC550 as the tail jump
// Leaf: ??1CCreatureModeDef@@UAE@XZ
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E0B7D, thiscall; size-optimised def TU (`pop ecx` after free).
// Identity: its only caller is the scalar deleting destructor 0x004E0B61 in slot 0 of vtable 0x01241704, RTTI .?AVCCreatureModeDef@@ :
//   CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource; Ego_r.pdb / FableWin.pdb ??1CCreatureModeDef@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), ??_7CDefPointeeBase@@6B@ (the inline ~CDefPointeeBase's vftable store),
//   CResource::~CResource 0x009FC550.
// Layout: Ego_r.pdb CCreatureModeDef members at the retail offsets (packed 0x25-byte def base, 12-byte STLport containers). No engine header
//   models CCreatureModeDef (engine/_quarantine/CCreatureModeDef.h is a generated pad model with the base flattened: it has no base class to destroy),
//   so it is declared here on the shared engine/CSubDefClassBase.h model (the landed CBrainDef 0x00459ABE form).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include <stddef.h>
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"

class CCreatureModeDef : public CSubDefClassBase {            // Ego_r.pdb CCreatureModeDef (retail 0x40: the STLport vector is 12 bytes)
public:
    long DefaultCreatureMode;                                 // +0x28
    long InitialCreatureMode;                                 // +0x2C
    long DefaultWeaponCreatureMode;                           // +0x30
    std::vector<long> AvailableIdleModes;                     // +0x34
};
FABLE_STATIC_ASSERT(offsetof(CCreatureModeDef, AvailableIdleModes) == 0x34);
FABLE_STATIC_ASSERT(sizeof(CCreatureModeDef) == 0x40);

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable of its own); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCCreatureModeDef(CCreatureModeDef* def)
{
    def->CCreatureModeDef::~CCreatureModeDef();
}
