// std::pair<CDateAndTime const, CWideString>::`scalar deleting destructor'(unsigned int) -- STLport 4.6: destroy the pair, then operator delete when bit 0 of the flags is set
// Leaf: ??_G?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059271D, 31 bytes, compiled for size.
// Identity: FableWin.pdb has this name (one PDB); _M_erase 0x00593795 of map<CDateAndTime, CWideString> calls it on the node value.
// The explicit instantiation of std::_Destroy makes VC7.1 emit it as its own COMDAT; the pair is stlport/fable_map.h's.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATEANDTIME_LESS
#include "fable_string.h"
#include "engine/CDateAndTime.h"
#pragma optimize("s", on)
template void std::_Destroy(std::pair<const CDateAndTime, CWideString>*);
