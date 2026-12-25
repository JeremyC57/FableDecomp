// PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::PKCTRKeyedList(PKCContainer_00c17b70* impl) -- the keyed list's constructor: hands the base the container implementation, then stores its own abstract table
// Leaf: ??0?$PKCTRKeyedList@UCBufferedSample@@K$1?GetPosition@1@QBEABKXZ@@QAE@PAVPKCContainer_00c17b70@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FBE0, 18 bytes, thiscall, `ret 4`: the container pointer (+4), then the table; the stores of the two tables below it are dead
// Identity: descriptive, libpk has no PDB or RTTI. The only code that stores the table 0x012B2440. Nothing in Fable.exe calls it: the bank's constructor 0x00C0EDF0 has it inline.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::PKCTRKeyedList(PKCContainer_00c17b70* impl);
