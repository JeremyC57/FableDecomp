// std::pair<CIntelligentPointer<CThingObject>, bool>::`scalar deleting destructor'(unsigned int)
// Leaf: ??_G?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CA500, thiscall, `ret 4`; nothing in Fable.exe refers to it.
// Name: descriptive by its place, among the functions of list<pair<CIntelligentPointer<CThingObject>, bool> > (CTCHeroReceiveItems::Items). The element has no
//    deleting destructor of its own here: that one is virtual and stands in another unit.
// Callee: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingObject;
typedef std::pair<CIntelligentPointer<CThingObject>, bool> Value;
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
void DeleteObject(Value* object) { delete object; }
}
