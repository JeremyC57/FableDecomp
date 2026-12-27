// CReactionMatch::`scalar deleting destructor'(unsigned int) -- empty destructor: stores the class table, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCReactionMatch@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00677520, 31 bytes, thiscall, `ret 4`; slot 0 of the class table 0x0125B6D0 (RTTI: CReactionMatch; slots 1 to 4 are pure).
// Callee: operator delete 0x00BFE9BC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS
#define FABLE_RETAIL_CREACTIONMATCH_SECONDARYAXISMRSHIFTED_CLASS
#include "engine/CReactionMatch_SecondaryAxisMRShifted.h"

namespace {
// CReactionMatch is abstract. Its class table, and with it the deleting destructor, is written where a derived class is constructed or destroyed.
void EmitTable_00677520(const CReactionMatch_SecondaryAxisMRShifted* original)
{
    delete new CReactionMatch_SecondaryAxisMRShifted(*original);
}
}
