// PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample>::PKCTRMultiKeyedList(PKCContainer_00c17b70* impl) -- the keyed list's constructor: hands the base the container implementation, then stores its own abstract table
// Leaf: ??0?$PKCTRMultiKeyedList@UCDriver@@PAUCSample@@$1?GetSample@1@QBEABQAU2@XZ@@QAE@PAVPKCContainer_00c17b70@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FD30, 18 bytes, thiscall, `ret 4`: the container pointer (+4), then the table; the stores of the two tables below it are dead
// Identity: descriptive, libpk has no PDB or RTTI. The only code that stores the table 0x012B2488. Nothing in Fable.exe calls it: the bank's constructor 0x00C0EDF0 has it inline.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample>::PKCTRMultiKeyedList(PKCContainer_00c17b70* impl);
