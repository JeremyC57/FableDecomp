// CCountedPointer<NCreatureMode::CModeScorpionKingVulnerable>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCModeScorpionKingVulnerable@NCreatureMode@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C57F0, 11 bytes, `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` (delete through the virtual destructor, slot 0). A static __fastcall member (data in ecx): only its address is
//   used, stored as the count block's delete function by the landed 0x008C5980 CCountedPointer<CModeScorpionKingVulnerable>(T*).
// New manifest row (missing-code inventory, kit MC1_DELDATA_1): no manifest line held it; the full-link probe found the leaf unresolved.
// Names: the exact spelling the landed binder references (reloc_bindings.tsv binds it to 0x008C57F0),
//   a FableWin.pdb public (one PDB set: Ego_r.pdb and Ego_d have no line for it). Compiled as /O2.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`); the explicit instantiation emits the COMDAT.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeScorpionKingVulnerable.h"
#include "engine/CCountedPointer.h"
template void FABLE_FASTCALL CCountedPointer<NCreatureMode::CModeScorpionKingVulnerable>::DeleteData(void*);
