// CAIStateGroup_JackOfBladesStage3::Alloc() -- the AI state-group factory: new CAIStateGroup_JackOfBladesStage3 (operator new 0x00BFEA1A, 0x4C bytes) with its compiler-generated default constructor inlined: CAIStateGroup_JackOfBladesBase::CAIStateGroup_JackOfBladesBase 0x00902FE8, then the CAIStateGroup_JackOfBladesStage3 vftable 0x0128D404
// Leaf: ?Alloc@CAIStateGroup_JackOfBladesStage3@@SIPAVCAIStateGroupBase@@XZ
// The deleting destructor of CIntelligentPointer<CThingCreatureBase> is size-mode code in Fable.exe (0x004D6915); the switch must stand before the pragma.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "engine/CIntelligentPointer.h"
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009032BC, 36 bytes (/Os: push esi ; push 0x4c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_JackOfBladesBase::CAIStateGroup_JackOfBladesBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_JackOfBladesStage3@@SIPAVCAIStateGroupBase@@XZ; push 0x4c = sizeof (header assert); vftable 0x0128D404.
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_JackOfBladesStage3's default ctor compiler-generated: none declared, the implicit one inlines.
// Header: engine/CAIStateGroup_JackOfBladesStage3.h with the new add-only FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE3_ALLOC_DECLS (the Alloc declaration), over the landed
//   Stage1 Alloc 0x009034D9's JackOfBladesBase preamble.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACK_SETUPARENA_PASS23
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE3_ALLOC_DECLS
#include "rebuild_abi.h"
#include "engine/C3DVector.h"      // the JackOfBladesBase update block names C3DVector before the class header declares it
#include "engine/CAIStateGroup_JackOfBladesStage3.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_JackOfBladesStage3::Alloc()
{
    return new CAIStateGroup_JackOfBladesStage3;
}
// Pick-any (agent BEH61, 2026-12-07, R60-1; Fidelity: scaffolding, not retail; the DEF46 / R45-1 form): optimize("s") covers the leaf only. VC7.1
//   generates the implicit members and template instances at the end of the TU, under the settings in force there, so the gained pick-any
//   ~vector<CIntelligentPointer<CThing> > copy (from the inline ~CAIStateGroup_JackOfBladesBase) compiles under the command-line /O2: retail's kept
//   0x004406D0 body, symeq-identical (relocations included) to the copy 31 landed objects emit (the 0x004406D0 row's own among them). Under a
//   TU-wide optimize("s") it is the 30-byte /Os body (NF532-4). The leaf is unchanged; pk_all: EQ 8, NEQ 0 (the 20 NOADDR copies are not compared).
#pragma optimize("", on)