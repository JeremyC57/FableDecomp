// std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> >::`scalar deleting destructor'(unsigned int)
// Leaf: ??_G?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B157D, 30 bytes, size unit; two calls, at 0x005B19D3 and at 0x005B1E42 (_M_erase).
// Name: the element of the tree whose _M_erase 0x005B1E23 destroys each node through this function (landed row, same symbol). The implicit destructor is
//   ~CWideString 0x0099B510 on the member at +4.
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
namespace NUISystem { class CComponent; }
typedef std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> > TEntry;
namespace {
void DeleteOne(TEntry* p) { delete p; }   // emits the leaf as its own COMDAT
}
