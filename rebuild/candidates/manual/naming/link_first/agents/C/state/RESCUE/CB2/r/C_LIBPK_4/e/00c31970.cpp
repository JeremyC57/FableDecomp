// PKSerialiseCParser::PKSerialiseCParser(IDataStream* reader) -- libpk's serialise parser for reading: keeps the reader, no writer
// Leaf: ??0PKSerialiseCParser@@QAE@PAUIDataStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31970, 18 bytes, `ret 4`, returns this.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the only caller, PKSerialiseLoad<CBankData> 0x00C17940, makes the parser from its memory stream and hands it to
//   CBankData::Transfer 0x00C2EE80; IsReading 0x00C31960 tests the first word.
#include "libpk/PKSerialiseCParser.h"
PKSerialiseCParser::PKSerialiseCParser(IDataStream* reader)
    : Reader(reader), Writer(0)
{
}
