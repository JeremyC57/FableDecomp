// PKSerialiseCParser::TransferLong(long* value) -- libpk's serialise parser: transfer one value of 4 bytes
// Leaf: ?TransferLong@PKSerialiseCParser@@QAE_NPAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31B60, 15 bytes, `ret 4`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): SSampleHeader::Serialise 0x00C3B850 sends the two loop points through it and SDriverRecord::Serialise 0x00C3B970 the loop count and the frequency divisor, all of type long or int.
//   The sister of the landed TransferSize 0x00C31B50, which has the same body.
// Callee: Transfer 0x00C31B30.
#include "libpk/PKSerialiseCParser.h"
bool PKSerialiseCParser::TransferLong(long* value)
{
    return Transfer(value, 4);
}
