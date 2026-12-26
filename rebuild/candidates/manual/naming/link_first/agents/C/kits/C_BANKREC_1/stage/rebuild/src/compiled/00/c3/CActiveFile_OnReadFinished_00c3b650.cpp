// PKCAutoDeleteArray<unsigned long>::~PKCAutoDeleteArray() -- frees the array and clears the pointer
// Leaf: ??1?$PKCAutoDeleteArray@K@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3B650, 26 bytes. Its only caller is the unwind code of CEventRecord's copy constructor 0x00C3B710, at 0x01214E50.
// Name: descriptive: the class of libpk\PKCAutoDeleteArray.h, which the assertions of 0x00C31810 and 0x00C2EBC0 on the same object name (libpk has no PDB and no RTTI).
// Naming (kit C_BANKREC_1): the self was ?OnReadFinished@CActiveFile@@QAEXXZ.
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#include "libpk/PKCAutoDeleteArray.h"

template PKCAutoDeleteArray<unsigned long>::~PKCAutoDeleteArray();
