// PKSerialiseCParser::PKSerialiseCParser(PKSerialiseCWriter* writer) -- libpk's serialise parser for writing: no reader, keeps the writer
// Leaf: ??0PKSerialiseCParser@@QAE@PAVPKSerialiseCWriter@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31990, 18 bytes, `ret 4`, returns this.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the only caller, SerialiseBankMetaData 0x00C17820, makes the parser from its second argument and hands it to
//   CBankData::Transfer 0x00C2EE80. The writer is the one that ValidateWriter 0x00C31A70 returns.
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_CONSTRUCTORS
#include "engine/PKSerialiseCParser.h"

PKSerialiseCParser::PKSerialiseCParser(PKSerialiseCWriter* writer)
    : pReader(0), pWriter(writer)
{
}
