// Naming (NF485 hand): 0x0083F420 ?ParseLocationData@LHHttpHeaderStatus@LHNetworkLib@@QAEXXZ (was ?glp_helper@@YIXPAUS@@@Z, MEMBER: one-argument __fastcall = thiscall)
struct S; namespace LHNetworkLib { struct LHHttpHeaderStatus { void ParseLocationData(void); }; }  // NF485: PDB declaration (bodiless, r3)
struct S { char pad[0x44]; unsigned short w44; };
unsigned short __fastcall GetLocationPort(S* status){ reinterpret_cast<LHNetworkLib::LHHttpHeaderStatus*>(status)->ParseLocationData(); return status->w44; }