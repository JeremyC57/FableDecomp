// Leaf: ??1CCreatureAction_ActivateQuest@@UAE@XZ
// virtual CCreatureAction_ActivateQuest::~CCreatureAction_ActivateQuest(void) -- implicit destructor: members at +0xad, +0xa8 destroyed out of line, the +0 member by tail call
//   Was the stand-in label: CAggregate_00629060::~CAggregate_00629060() -- implicit destructor: members at +0xad, +0xa8 destroyed out of line, the +0 member by tail call
// Naming (naming wave 22, ccs): the string type is the PDB CCharString (was CMember_0099eae0); name-only.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00629060, oracle length 33 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0xad] ; call CMember_00a01c10::~CMember_00a01c10 ; lea ecx,[esi+0xa8] ; call CCharString::~CCharString ; mov ecx,esi ; pop esi ; jmp CPhysicsMeshInfo::~CPhysicsMeshInfo
// Implicit (compiler-generated) destructor of a non-polymorphic aggregate: members are destroyed
// in reverse declaration order through their out-of-line destructors and the first member's
// destructor (@ 0x00693EF0) is reached by tail call. Member types are named from the destructor
// labels when unique, else by the destructor address. The manifest label (`_Dest_val<...>` /
// `~CSymbolInfo>_>`) is propagated. One of 19 bodies of this shape.
// TU: VC7.1 emits ??1CCreatureAction_ActivateQuest@@UAE@XZ as a pick-any COMDAT in the landed row 0x007B57C0 (CTCCarriedActionUseActivateQuest_OnActionUse_007b57c0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/7b/CTCCarriedActionUseActivateQuest_OnActionUse_007b57c0.cpp"
