// CCreatureAction_SendMessage::`scalar deleting destructor'(unsigned int) -- intelligent pointer at +0xb8 destroyed, shared block at +0xa8 released and nulled, the action base destructor, flag-tested delete
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00982550, length 74 bytes (vtable 0x0129947C slot 0).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10, the action base destructor @ 0x00693EF0
// (stores vtable 0x01259D24; manifest "CPhysicsMeshInfo::~CPhysicsMeshInfo" is propagated), operator delete @ 0x00BFE9BC.
// The catalog label "CThingHolySite::vector_deleting_destructor" is propagated: the only reference is
// slot 0 of the CCreatureAction_SendMessage vtable 0x0129947C.
// Shape: no vtable store of its own = the wave 24g/24m model: a non-polymorphic record whose FIRST
// member is the 0xa8-byte action base, then the shared pointer (+0xa8), three plain words and the intelligent
// pointer (+0xb8), destroyed in reverse order with the implicit destructor inlined into the `??_G` of a
// `delete` helper. The shared block's release lives on the block (keeps it in ecx).
// Leaf: ??_GCCreatureAction_SendMessage@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ??_GCCreatureAction_SendMessage@@QAEPAXI@Z).
// TU: written by the compiler with the class table; thin row of 0x009810B0 (Option S, the 0x004FB310 form).
#include "../src/compiled/00/98/CAIStateGroupBase_AIActionFindAGuardAndGiveMessage_009810b0.cpp"
