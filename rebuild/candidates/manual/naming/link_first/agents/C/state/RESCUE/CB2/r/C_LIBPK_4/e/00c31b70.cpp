// PKSerialiseCParser::TransferShort(unsigned short* value) -- libpk's serialise parser: transfer one value of 2 bytes
// Leaf: ?TransferShort@PKSerialiseCParser@@QAE_NPAG@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31B70, 15 bytes, `ret 4`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): SSampleHeader::Serialise 0x00C3B850 sends the channel count and the format tag through it, SDriverRecord::Serialise 0x00C3B970 its eight half-words.
//   The sister of the landed TransferSize 0x00C31B50, which has the same body.
// Callee: Transfer 0x00C31B30.
#include "libpk/PKSerialiseCParser.h"
bool PKSerialiseCParser::TransferShort(unsigned short* value)
{
    return Transfer(value, 2);
}
