// CIntelligentPointer<CThing>::CIntelligentPointer(CIntelligentPointer<CThing>&) -- the constructor from a pointer that is not const: base constructor, own vtable, then the item of the source
// Leaf: ??$?0VCThing@@@?$CIntelligentPointer@VCThing@@@@QAE@AAV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A2BA0, 37 bytes, thiscall, returns this, `ret 4`; no caller and no stored address in Fable.exe.
// Name: Ego_r.pdb and FableWin.pdb have this template constructor beside the copy constructor. Both give the same bytes; the copy constructor is 0x004A9730, which has callers.
//   It was named as the copy constructor before.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
class CThing;
template CIntelligentPointer<CThing>::CIntelligentPointer(CIntelligentPointer<CThing>&);
