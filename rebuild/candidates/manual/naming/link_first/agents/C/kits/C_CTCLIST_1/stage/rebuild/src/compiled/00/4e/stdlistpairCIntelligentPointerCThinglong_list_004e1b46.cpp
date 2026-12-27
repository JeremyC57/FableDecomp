// std::list<std::pair<CIntelligentPointer<CThing>, long> >::list(const allocator&) -- the list base makes the empty list
// Leaf: ??0?$list@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E1B46, 18 bytes, `ret 4`; called by CTCDExplosiveTrail::CTCDExplosiveTrail 0x004E3401. It calls the list base constructor 0x004DB72D.
// TU: a member of STLport's list (its default argument is the allocator). The file of 0x004E3401 makes it; that file is included with no code of its own.
#include "../src/compiled/00/4e/CTCDExplosiveTrail_CTCDExplosiveTrail_004e3401.cpp"
