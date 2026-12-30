// CPersistTraits<CIntelligentPointer<CThing> >::CPersistTraits() -- constructs DefaultVal: base CBaseIntelligentPointer(), then the table of CIntelligentPointer<CThing>
// Leaf: ??0?$CPersistTraits@V?$CIntelligentPointer@VCThing@@@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C4CE0, 18 bytes.
// Name: FableWin.pdb (one PDB name set). Layout: the only class of 8 bytes that holds just a CIntelligentPointer<CThing> and has a constructor without arguments.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPERSISTTRAITS
#include "engine/CIntelligentPointer.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
class CThing;

template CPersistTraits<CIntelligentPointer<CThing> >::CPersistTraits();
