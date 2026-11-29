#pragma optimize("s",on)
// CPersistable_004de3af::Transfer(CPersistContext&) -- 8 members at +0x28..+0x44 handed to the context's typed transfer helpers (0x00431061, 0x00431102)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DE3AF, oracle length 101 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; push edi ; mov edi,[context] ; lea eax,[esi+0x28] ; push eax ; mov ecx,edi ; call Transfer_00431102 ; lea eax,[esi+0x2c] ; push eax ; mov ecx,edi ; call Transfer_00431061 ; lea eax,[esi+0x30] ; push eax ; mov ecx,edi ; call Transfer_00431061 ; lea eax,[esi+0x34] ; push eax ; mov ecx,edi ; call Transfer_00431061 ; lea eax,[esi+0x38] ; push eax ; mov ecx,edi ; call Transfer_00431102 ; lea eax,[esi+0x3c] ; push eax ; mov ecx,edi ; call Transfer_00431061 ; lea eax,[esi+0x40] ; push eax ; mov ecx,edi ; call Transfer_00431061 ; add esi,0x44 ; push esi ; mov ecx,edi ; call Transfer_00431061 ; pop edi ; pop esi ; ret 4
// Virtual persist hook: each member is passed by address to a __fastcall transfer helper of the
// context (2 distinct helpers, one per member type; their labels are propagated so they are
// named by address). The last member's address is formed in place (`add esi,N`). Member types
// are not recoverable beyond their 4-byte size. One of 9 bodies of this shape.
// Leaf: ?Transfer@CShopItemDef@@UAEXAAVCPersistContext@@@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CPersistable_004de3af` replaced by the shared header
//   engine/CShopItemDef.h (declaration line 14, virtual, opt-in FABLE_RETAIL_CSHOPITEMDEF + FABLE_RETAIL_DEF_CLASS_BASE); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?Transfer@CPersistable_004de3af@@UAEXAAVCPersistContext@@@Z. Fields by offset: m_28 -> Type, m_2c -> Item.Quantity, m_30 -> Item.PriceMultiplier, m_34 -> Item.MaxStock, m_38 -> Item.RestockPeriod, m_3c -> Item.RestockPeriodRandomness, m_40 -> Item.SalesPerDay, m_44 -> Item.SalesPerDayRandomness.
//   Local models the header defines, dropped: CPersistContext.
//   Prerequisite includes (unknown types of the header alone): engine/CPersistContext.h.
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPersistContext.h"
#include "engine/CShopItemDef.h"

void CShopItemDef::Transfer(CPersistContext & context)
{
    context.Transfer(*(long*)(&Type));
    context.Transfer(*(float*)(&Item.Quantity));
    context.Transfer(*(float*)(&Item.PriceMultiplier));
    context.Transfer(*(float*)(&Item.MaxStock));
    context.Transfer(*(long*)(&Item.RestockPeriod));
    context.Transfer(*(float*)(&Item.RestockPeriodRandomness));
    context.Transfer(*(float*)(&Item.SalesPerDay));
    context.Transfer(*(float*)(&Item.SalesPerDayRandomness));
}