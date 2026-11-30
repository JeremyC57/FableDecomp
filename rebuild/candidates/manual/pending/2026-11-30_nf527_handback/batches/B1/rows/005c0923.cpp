// CPersistContext_TransferableVector<NInventory::CItem>::Size() -- the element count of the transferred vector
// Leaf: ?Size@?$CPersistContext_TransferableVector@VCItem@NInventory@@@@EAEJXZ
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private Size override (slot 0) of engine/
//   CPersistContext_TransferableVector.h (Ego_r / FableWin ?Size@?$CPersistContext_TransferableVector@<T>@@EAEJXZ, member TransVector +4),
//   in the landed 0x00615920 / 0x006C5080 form (template member definition + explicit instantiation). Was the row-local model's
//   ?vfunc_0@CPersistContext_TransferableVector@@QAEJXZ.
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x005C0923, slot 0 of the vftable (??_7?$CPersistContext_TransferableVector@VCItem@NInventory@@@@6B@#0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CPersistContext_TransferableVector.h"
#pragma optimize("s",on)
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<NInventory::CItem >::Size();
