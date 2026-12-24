// CSimVoice::CSimVoice() -- the base is constructed, the vector map Voices starts empty
// Leaf: ??0CSimVoice@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00455E39, 32 bytes.
// Identity: the table it stores, 0x012337AC, is CSimVoice's (RTTI); Ego_r.pdb and FableWin.pdb have the constructor under this name. Callee: CInitBaseClass::CInitBaseClass 0x0099A310.
//   The words set to zero are the vector's three pointers and the map's dirty flag, by the map's inline constructor.
// The unit also writes the class table and with it the deleting destructor 0x00455E90, an Option S thin row of it.
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CSIMVOICE_CTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "engine/CSimVoice.h"
#pragma optimize("s",on)

CSimVoice::CSimVoice()
{
}
