// PKCBinaryDataWriterStream::PKCBinaryDataWriterStream(LHA::CBinaryDataWriter*) -- keeps the public writer.
// Leaf: ??0PKCBinaryDataWriterStream@@QAE@PAVCBinaryDataWriter@LHA@@@Z
// Flags: /EHsc
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ??0CVtable_012b1b40@@QAE@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C08D20, oracle length 18 bytes.
#include "engine/LHA_CSystem.h"
#include "libpk/PKCBinaryDataWriterStream.h"

PKCBinaryDataWriterStream::PKCBinaryDataWriterStream(LHA::CBinaryDataWriter* writer)
    : m_pWriter(writer)
{
}
