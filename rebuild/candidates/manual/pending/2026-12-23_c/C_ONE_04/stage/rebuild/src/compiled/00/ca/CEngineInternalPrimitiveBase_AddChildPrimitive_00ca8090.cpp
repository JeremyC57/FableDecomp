// CBasePin::CompleteConnect(IPin*) of the DirectShow base classes (amfilter.cpp: returns NOERROR); called by CRendererInputPin::CompleteConnect 0x00CA5190.
// Leaf: ?CompleteConnect@CBasePin@@UAEJPAUIPin@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA8090.
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBasePin.h"

long CBasePin::CompleteConnect(IPin*)
{
    return 0;                                     // NOERROR
}
