// PKCBinaryDataWriterStream::PKCBinaryDataWriterStream(void*) -- keeps the public writer.
// Leaf: ??0PKCBinaryDataWriterStream@@QAE@PAX@Z
// Flags: /EHsc
// Naming (R1, 2026-12-24): the self was ??0CVtable_012b1b40@@QAE@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C08D20, oracle length 18 bytes.
#include "engine/LHA_CSystem.h"
#include "libpk/PKCBinaryDataWriterStream.h"

PKCBinaryDataWriterStream::PKCBinaryDataWriterStream(void* writer)
    : m_pWriter(static_cast<LHA::CBinaryDataWriter*>(writer))
{
}
