// PKSerialiseCParser::PKSerialiseCParser(CRequest_00c09110* writer) -- libpk's serialise parser for writing: no reader, keeps the writer
// Leaf: ??0PKSerialiseCParser@@QAE@PAUCRequest_00c09110@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31990, 18 bytes, `ret 4`, returns this.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the only caller, SerialiseBankMetaData 0x00C17820, makes the parser from its second argument and hands it to
//   CBankData::Transfer 0x00C2EE80. The writer is the one that ValidateWriter 0x00C31A70 returns.
#include "libpk/PKSerialiseCParser.h"
PKSerialiseCParser::PKSerialiseCParser(CRequest_00c09110* writer)
    : Reader(0), Writer(writer)
{
}
