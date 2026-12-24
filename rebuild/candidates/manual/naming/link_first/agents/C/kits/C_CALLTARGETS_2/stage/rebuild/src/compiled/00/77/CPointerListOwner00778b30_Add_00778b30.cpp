// CTCFamilyMember::AddRelative(const CThing& relative) -- appends the thing to FamilyMembers.
// Leaf: ?AddRelative@CTCFamilyMember@@QAEXABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00778B30, length 55 bytes.
// Name: Ego_r.pdb and FableWin.pdb; FamilyMembers +0x0C is vector<const CThing*> (Ego_r); caller CThingAICreature::InitialActivate 0x00832260.
// Callees: vector<const CThing*>::_M_insert_overflow 0x0049C370.
// Shape: the pointer is an rvalue, re-stored into the argument slot; the shared STLport push_back.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_AI_RELATIONSHIPS_PASS29
#include "engine/ETCInterfaceType.h"
#include "engine/CTCFamilyMember.h"

void CTCFamilyMember::AddRelative(const CThing& relative)
{
    FamilyMembers.push_back(&relative);
}
