// CTCFlourishTarget::SetAttacker(const CThing&) -- sets PAttacker (+0xc) to the attacker through a temporary CIntelligentPointer<const CThing>
// Leaf: ?SetAttacker@CTCFlourishTarget@@QAEXABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085AB00, oracle length 71 bytes.
// Form: an inline member, tc_flourish_target.hpp line 15 (line records of FableWin.pdb).
// The temporary (class table 0x01237F1C) is made with the inlined constructor (base constructor 0x00A01B10, SetPItem 0x00A01B90), its item is
// read back with GetPItem 0x00A01B50 into the member, and it is destroyed with 0x00A01C10.
// Name and signature: FableWin.pdb. The class and its member come from the shared header.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCFLOURISHTARGET_SETTERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCFlourishTarget.h"

inline void CTCFlourishTarget::SetAttacker(const CThing& attacker)
{
    PAttacker = &attacker;
}

namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so that this object holds its copy (pick-any). Internal to this file, never called.
void (CTCFlourishTarget::* ReferenceSetAttacker())(const CThing&)
{
    return &CTCFlourishTarget::SetAttacker;
}
}
