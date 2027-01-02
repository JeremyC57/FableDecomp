// std::pair<CIntelligentPointer<CThing>, CTCBase*>::pair(const CIntelligentPointer<CThing>&, CTCBase* const&) -- the pointer is copied (base constructor, own vtable, item of the source), then the component
// Leaf: ??0?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAE@ABV?$CIntelligentPointer@VCThing@@@@ABQAVCTCBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CBB80, 46 bytes, thiscall, returns this, `ret 8`; no caller and no stored address in Fable.exe.
// Name: the types are those of FableWin.pdb: thing.obj has this pair only with CTCBase* (the element of CThing::TCsToBeRemoved); its deleting destructor is 0x004CB450. The
//   constructor itself is spelled as in STLport, which no PDB has. The second type was `int` before, which has the same bytes; the pair with `int` is 0x0080DEF0.
// Callees: CBaseIntelligentPointer: constructor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CTCBase;

typedef std::pair<CIntelligentPointer<CThing>, CTCBase*> TComponentToRemove;
template TComponentToRemove::pair(const CIntelligentPointer<CThing>&, CTCBase* const&);
