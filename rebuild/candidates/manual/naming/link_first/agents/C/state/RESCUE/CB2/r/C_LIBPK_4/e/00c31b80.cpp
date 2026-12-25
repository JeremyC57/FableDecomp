// PKSerialiseCParser::TransferFloat(float* value) -- libpk's serialise parser: transfer one value of 4 bytes
// Leaf: ?TransferFloat@PKSerialiseCParser@@QAE_NPAM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31B80, 15 bytes, `ret 4`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): SDriverRecord::Serialise 0x00C3B970, the only caller, sends the two distances through it.
//   The sister of the landed TransferSize 0x00C31B50, which has the same body.
// Callee: Transfer 0x00C31B30.
#include "libpk/PKSerialiseCParser.h"
bool PKSerialiseCParser::TransferFloat(float* value)
{
    return Transfer(value, 4);
}
