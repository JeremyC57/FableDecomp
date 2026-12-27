// CTCHeroOpinionDeedLog::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCTCHeroOpinionDeedLog@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C9C30, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c676): slot 0 of RTTI vtable 0x0125EA44 (.?AVCTCHeroOpinionDeedLog@@), calls ~CTCHeroOpinionDeedLog 0x006C5D70 then operator delete on bit 0; Ego_r ??_GCTCHeroOpinionDeedLog@@UAEPAXI@Z.
// Callees: CTCHeroOpinionDeedLog::~CTCHeroOpinionDeedLog 0x006C5D70 (??1CTCHeroOpinionDeedLog@@UAE@XZ), operator delete 0x00BFE9BC.
// TU (account C, 2026-12-27): VC7.1 writes it beside the class table, in the unit of the destructor 0x006C5D70, included below with no code of its own.
#include "../src/compiled/00/6c/CTCHeroOpinionDeedLog_CTCHeroOpinionDeedLog_006c5d70.cpp"
