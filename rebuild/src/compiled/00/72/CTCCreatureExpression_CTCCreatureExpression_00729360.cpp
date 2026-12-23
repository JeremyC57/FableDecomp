// CTCCreatureExpression::CTCCreatureExpression(CThing&) -- CTCBase(owner), the class table 0x012665CC, an empty expression-state list, not blinking
// Leaf: ??0CTCCreatureExpression@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00729360, 52 bytes.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, malloc 0x00BFEA0E (the list's sentinel node).
// Name: Ego_r.pdb and FableWin.pdb. Same function as before, now on the shared class with std::list.
// Row 0x00729A00 compiles this unit too: the compiler emits the class's deleting destructor beside the class table.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
#define FABLE_RETAIL_CTCCREATUREEXPRESSION_CTOR_DECL
#include "engine/CTCCreatureExpression.h"

CTCCreatureExpression::CTCCreatureExpression(CThing& owner)
    : CTCBase(owner), Blinking(false)
{
}
