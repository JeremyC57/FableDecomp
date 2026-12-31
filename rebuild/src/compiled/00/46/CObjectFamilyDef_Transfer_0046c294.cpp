// CObjectFamilyDef::Transfer(CPersistContext&) -- persist the def's object / probability list (+0x3c) through the context
// Leaf: ?Transfer@CObjectFamilyDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046C294, 16 bytes, virtual thiscall, `ret 4`: `add ecx,3Ch ; push ecx ; mov ecx,[esp+8] ; call`.
// Identity (HP28, 2026-11-30, NF520 SLOT_QUEUE header_lane): Ego_r.pdb / FableWin.pdb ?Transfer@CObjectFamilyDef@@UAEXAAVCPersistContext@@@Z;
//   retail ??_7CObjectFamilyDef@@6B@ 0x01234A84 slot 18 = 0x0046C294 (rtti-vtables-full.tsv; CDefClassBase slot 18 Transfer), the slot the
//   landed ctor 0x0045851D's object binds under this spelling (SLOT_QUEUE witness 0x0045851D). Was the stand-in
//   ?Transfer@CObjectFamilyDef@@QAEXPAVCPersistContext@@@Z on a local pad struct. Pointer -> reference (R489-3): the body only forwards ctx.
// Callee: 0x0046C2A4 (the Objects vector's transfer, CPersistContext::TransferVector<CObjectFamilyEntry>
//   on HEAD's local CPersistContext model: its respell is the callee row's own, F520-2).
// Layout: engine/CObjectFamilyDef.h (FABLE_RETAIL_REWARD_PICKUP_PASS27: CParentDefClassBase 0x3c, Objects +0x3c, sizeof 0x48).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
class CPersistContext { public: template <class T> void TransferVector(std::vector<T>& value); };   // 0x0046C2A4 for CObjectFamilyEntry
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_COBJECTFAMILYDEF_HP28_DECLS
#include "engine/CObjectFamilyDef.h"
void CObjectFamilyDef::Transfer(CPersistContext& ctx) { ctx.TransferVector(Objects); }
