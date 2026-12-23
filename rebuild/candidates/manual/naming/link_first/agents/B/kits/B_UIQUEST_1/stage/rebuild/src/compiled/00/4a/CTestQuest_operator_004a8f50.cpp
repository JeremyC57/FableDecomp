// CTestQuest::operator=(const CTestQuest& other) -- assignment: the six CCharString members in declaration order, ColourIndex copied between the second and the third
// Leaf: ??4CTestQuest@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004A8F50, 87 bytes. Callee: CCharString::operator=(const CCharString&) 0x0099EFB0 (six times).
// Name: Ego_r.pdb ??4CTestQuest@@QAEAAV0@ABV0@@Z. Class: engine/CTestQuest.h (Ego_r.pdb, 28 bytes, no vtable).
// Shape: the source pointer stays in edi; the ColourIndex dword is copied between the second and the third call.
// Kind: the body stands inline in the class (FABLE_RETAIL_CTESTQUEST_ASSIGN_INLINE_BODY), so this home is a pick-any copy. The landed rows that copy CTestQuest records
//   emit the same function as a pick-any copy. Was a strong definition over a class written out in the row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTESTQUEST_ASSIGN_INLINE_BODY
#include "fable_string.h"
#include "engine/CTestQuest.h"

namespace {
// Fidelity: scaffolding, not retail. It makes the compiler emit the inline operator as a COMDAT. Internal to this TU (hashed name), never called.
void EmitAssignment(CTestQuest* target, const CTestQuest& source)
{
    target->CTestQuest::operator=(source);
}
}
