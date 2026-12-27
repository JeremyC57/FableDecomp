// NThingShot::CTCShotDefinitionMultiArrow::StatGetClassTypeName() -- the class's name as a string; written inside the class, in the shared header
// Leaf: ?StatGetClassTypeName@CTCShotDefinitionMultiArrow@NThingShot@@SI?AVCCharString@@XZ
// Retail: Fable.exe 0x004D53DB, 19 bytes.
// Name: FableWin.pdb (the name list of one PDB).
// Calls: CCharString::CCharString 0x0099EBF0.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the in-class StatGetClassTypeName so this object emits it out of line as a
// pick-any COMDAT (retail 0x004D53DB is that out-of-line copy). Internal to this TU; never called.
CCharString (__fastcall* ReferenceStatGetClassTypeName())()
{
    return &NThingShot::CTCShotDefinitionMultiArrow::StatGetClassTypeName;
}
}
