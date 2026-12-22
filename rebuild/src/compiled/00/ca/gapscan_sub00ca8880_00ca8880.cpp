// CBaseOutputPin::EndOfStream() -- strmbase amfilter.cpp: an output pin does not take it from downstream; E_UNEXPECTED
// Leaf: ?EndOfStream@CBaseOutputPin@@UAGJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA8880, 8 bytes, STDMETHODIMP: `this` (the IPin subobject) on the stack, `ret 4`.
// Name: slot 14 of the IPin vftable 0x012BF760 of CDynamicOutputPin (word 0x012BF798, its only reference); EndOfStream, BeginFlush, EndFlush are slots
//   14, 15, 16 of IPin (strmif.h) and CDynamicOutputPin does not override them. The vendor object amfilter.obj holds the three with these bytes.
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBaseOutputPin.h"
long __stdcall CBaseOutputPin::EndOfStream()
{
    return (long)0x8000FFFFL;                   // E_UNEXPECTED
}
