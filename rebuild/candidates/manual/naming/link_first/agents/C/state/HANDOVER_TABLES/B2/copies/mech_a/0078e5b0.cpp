// CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer<CThingCreatureBase>(CIntelligentPointer<CThingCreatureBase>&) -- the
// member-template converting constructor instantiated with U = T: base CBaseIntelligentPointer(), this instantiation's vtable, then
// SetPItem(other.GetPItem()).
// Leaf: ??$?0VCThingCreatureBase@@@?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@AAV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078E5B0, 37 bytes, thiscall, `ret 4`: base ctor 0x00A01B10, vptr 0x0123E7D8 (RTTI
//   .?AV?$CIntelligentPointer@VCThingCreatureBase@@@@), GetPItem 0x00A01B50 on the source, SetPItem 0x00A01B90.
// Name: Ego_r.pdb + FableWin.pdb (FableWin 0x025206A0) ??$?0VCThingCreatureBase@@@?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@AAV0@@Z.
//   FableWin's CTCDivineWrath::FrameUpdate 0x0267DB40 calls this template constructor and never the copy constructor (FableWin
//   0x018F05F0); retail's FrameUpdate 0x0078FD60 calls 0x0078E5B0 itself (reloc_bindings witness 0x0078FD60 under this spelling).
// Not an ICF fold: 0x006EF410 carries the same 37 bytes as the copy constructor ??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@ABV0@@Z
//   (witness 0x007A1B20), and retail 0x0078FD60 itself calls both 0x0078E5B0 and 0x006EF410 (one call each): two byte-identical
//   COMDATs referenced from one object survived the link at two addresses, so each address is one member. FableWin.pdb names both
//   (0x025206A0 template, 0x018F05F0 copy); Ego_r.pdb names only the template one.
// Respelt (account B name fix acctB_b12b) from the copy-constructor spelling onto the shared engine/CIntelligentPointer.h
//   (CONVERT_MUTABLE_OUTOFLINE declaration; the body as the landed 0x0091F990 instance).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE_OUTOFLINE
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // 0x004D6915 as in Fable.exe
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
template<class T> template<class U> CIntelligentPointer<T>::CIntelligentPointer(CIntelligentPointer<U>& other)
{
    SetPItem(other.GetPItem());
}
template CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(CIntelligentPointer<CThingCreatureBase>&);
