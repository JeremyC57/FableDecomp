#pragma optimize("s",on)
// CPersistable_004525e9::Transfer(CPersistContext&) -- 8 members at +0x28..+0x44 handed to the context's typed transfer helpers (0x00431061, 0x00431102)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004525E9, oracle length 101 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; push edi ; mov edi,[context] ; lea eax,[esi+0x28] ; push eax ; mov ecx,edi ; call Transfer_00431102 ; lea eax,[esi+0x2c] ; push eax ; mov ecx,edi ; call Transfer_00431102 ; lea eax,[esi+0x30] ; push eax ; mov ecx,edi ; call Transfer_00431102 ; lea eax,[esi+0x34] ; push eax ; mov ecx,edi ; call Transfer_00431102 ; lea eax,[esi+0x38] ; push eax ; mov ecx,edi ; call Transfer_00431102 ; lea eax,[esi+0x3c] ; push eax ; mov ecx,edi ; call Transfer_00431061 ; lea eax,[esi+0x40] ; push eax ; mov ecx,edi ; call Transfer_00431061 ; add esi,0x44 ; push esi ; mov ecx,edi ; call Transfer_00431061 ; pop edi ; pop esi ; ret 4
// Virtual persist hook: each member is passed by address to a __fastcall transfer helper of the
// context (2 distinct helpers, one per member type; their labels are propagated so they are
// named by address). The last member's address is formed in place (`add esi,N`). Member types
// are not recoverable beyond their 4-byte size. One of 9 bodies of this shape.
// Leaf: ?Transfer@CCreatureStatsDef@@UAEXAAVCPersistContext@@@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CPersistable_004525e9` replaced by the shared header
//   engine/CCreatureStatsDef.h (declaration line 15, virtual, opt-in FABLE_RETAIL_CCREATUREDEF_TRANSFER + FABLE_RETAIL_DEF_CLASS_BASE); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?Transfer@CPersistable_004525e9@@UAEXAAVCPersistContext@@@Z. Fields by offset: m_28 -> MoralityForKill, m_2c -> MoralityForPunch, m_30 -> MoralityForWeaponHit, m_34 -> ExperienceWorth, m_38 -> RenownWorth, m_3c -> Speed, m_40 -> Dexterity, m_44 -> StrengthDamageMultiplier.
//   Local models the header defines, dropped: CPersistContext.
//   Prerequisite includes (unknown types of the header alone): engine/CPersistContext.h.
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPersistContext.h"
#include "engine/CCreatureStatsDef.h"

void CCreatureStatsDef::Transfer(CPersistContext & context)
{
    context.Transfer(*(long*)(&MoralityForKill));
    context.Transfer(*(long*)(&MoralityForPunch));
    context.Transfer(*(long*)(&MoralityForWeaponHit));
    context.Transfer(*(long*)(&ExperienceWorth));
    context.Transfer(*(long*)(&RenownWorth));
    context.Transfer(*(float*)(&Speed));
    context.Transfer(*(float*)(&Dexterity));
    context.Transfer(*(float*)(&StrengthDamageMultiplier));
}