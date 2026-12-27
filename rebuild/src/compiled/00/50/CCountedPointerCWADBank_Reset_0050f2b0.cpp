// CCountedPointer<CWADBank>::Reset(CWADBank* data) -- gives up the present object (and deletes it when this was the last owner), then takes over data with a new count block
// Leaf: ?Reset@?$CCountedPointer@VCWADBank@@@@QAEXPAVCWADBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0050F2B0, 103 bytes. Only caller: CWorldMap::SetAsUsingWAD 0x004FDAB0, which has it expanded in two other places (Reset(0)).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Form: SetAsUsingWAD expands this function in two places and calls it in a third, so its body stood in the header: the text of engine/CCountedPointer.h, instantiated here.
//   As a member of a class template it is a pick-any function; it was landed as a specialization that is written out.
// Callees: the delete function of the count block, operator new 0x00BFEA1A, operator delete 0x00BFE9BC; keeps the address of DeleteData 0x0050BCC0.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CWADBank;
template void CCountedPointer<CWADBank>::Reset(CWADBank*);
