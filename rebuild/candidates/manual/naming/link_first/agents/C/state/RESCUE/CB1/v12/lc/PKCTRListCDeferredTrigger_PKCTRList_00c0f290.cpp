// PKCTRList<CDeferredTrigger>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract table, then the container implementation pointer (+4)
// Leaf: ??0?$PKCTRList@UCDeferredTrigger@@@@QAE@PAVPKCContainer_00c17b70@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F290, 18 bytes, thiscall, `ret 4`: the table, then the container pointer (+4); as the landed 0x00C0F180 of CDriver
// Identity: descriptive, libpk has no PDB or RTTI. The only code that stores the table 0x012B22C8. Nothing in Fable.exe calls it: the bank's constructor 0x00C0EDF0 has it inline.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CDeferredTrigger;

template PKCTRList<CDeferredTrigger>::PKCTRList(PKCContainer_00c17b70* impl);
