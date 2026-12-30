// Leaf: ??_F?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@QAEXXZ
// public: void __thiscall std::vector<struct std::pair<float, class CWideString>, class std::allocator<struct std::pair<float, class CWideString>>>::`default ctor closure'(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00567EA0.
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace {
typedef std::vector<std::pair<float, CWideString> > CRowVector;
void* MakeSome(unsigned int count)
{
    return new CRowVector[count];
}
}
