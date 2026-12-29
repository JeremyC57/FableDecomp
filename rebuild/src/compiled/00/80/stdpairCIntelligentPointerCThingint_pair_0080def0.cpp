// std::pair<CIntelligentPointer<CThing>,int>::pair(const CIntelligentPointer<CThing>& a, const int& b) -- STLport pair two-argument constructor
// Leaf: ??0?$pair@V?$CIntelligentPointer@VCThing@@@@H@std@@QAE@ABV?$CIntelligentPointer@VCThing@@@@ABH@Z
// Retail: Fable.exe @ 0x0080DEF0, 46 bytes (+2 int3), `ret 8`: __fastcall, this -> esi, returns this.
// No callers (unreferenced COMDAT). The catalog label make_pair<CIntelligentPointer<CThing>,int> is propagated: the
// body is not make_pair (that one, 0x0080E200, takes a hidden result pointer on the stack) but the pair constructor
// make_pair inlines -- `this` in ecx, both arguments by reference, `ret 8`, `mov eax,esi` at the end.
// Byte twin 0x0080DF20 is the pair<CIntelligentPointer<CThing>,long> instantiation (Ego_r.pdb has exactly these two
// pair<CIntelligentPointer<CThing>,int/long> constructors); which twin is the int one is not provable from the bytes.
// Shape: first(a) is CIntelligentPointer<CThing>'s copy constructor inlined: CBaseIntelligentPointer() @ 0x00A01B10,
// the derived vtable 0x01238C6C (RTTI .?AV?$CIntelligentPointer@VCThing@@@@), SetPItem(a.GetPItem())
// @ 0x00A01B50/0x00A01B90 (the landed out-of-line copy is 0x0080DEC0); then the 4-byte second.
// Layout: CBaseIntelligentPointer is 8 bytes (vptr + PData, Ego_r.pdb), so `second` sits at +8.
class CThing;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
template std::pair<CIntelligentPointer<CThing>, int>::pair(const CIntelligentPointer<CThing>&, const int&);   // only this constructor: the class has other copies elsewhere
