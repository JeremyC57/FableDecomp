// CBase_00cbd510_Derived_00d1cbd0::`scalar deleting destructor'(unsigned int) -- non-virtual: 2 members destroyed out of line, CScriptBase::~CScriptBase, flag-tested delete
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D1CBD0, oracle length 54 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0x88] ; call CMember_00cdbc90::~CMember_00cdbc90 ; lea ecx,[esi+0x80] ; call CTimer::~CTimer ; mov ecx,esi ; call CScriptBase::~CScriptBase ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// `??_G` of a NON-polymorphic class (no vtable store anywhere): VC7.1 emits a scalar deleting
// destructor for any class with a non-trivial destructor that a translation unit deletes. The
// implicit destructor is inlined: members at +0x88, +0x80 are destroyed in reverse
// declaration order, then the base class destructor @ 0x00CBD510 runs, and bit 0 of the flag
// argument selects the flag-tested operator delete @ 0x00BFE9BC. The manifest label (`vector
// deleting destructor`) is propagated; names come from the destructor labels when unique.
// One of 15 bodies of this shape.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The delete-expression that makes the compiler emit CBase_00cbd510_Derived_00d1cbd0::`scalar deleting destructor'.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00d1cbd0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??_GCQ_BountyHuntScript@NScript@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CQ_BountyHuntScript.h"

#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) {}

inline NScript::CQ_BountyHuntScript::CQ_BountyHuntScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}

namespace {
// Fidelity: scaffolding, not retail. Instantiate the class to emit its vtable.
CScriptBase* NewBountyHuntScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new NScript::CQ_BountyHuntScript(data, game);
}
}
