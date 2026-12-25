// PKCBinaryDataWriterStream::Write(void*, unsigned int) -- hands the bytes to the public writer (its slot 0).
// Leaf: ?Write@PKCBinaryDataWriterStream@@UAE_NPAXI@Z
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?Invoke@CVtable_012b1b40@@UAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C088B0, 7 bytes (`mov ecx,[ecx+4]; mov eax,[ecx]; jmp [eax]`), thiscall; slot 0 of
#include "engine/LHA_CSystem.h"
#include "libpk/PKCBinaryDataWriterStream.h"

bool PKCBinaryDataWriterStream::Write(void* data, unsigned int size)
{
    return m_pWriter->Write(data, size);
}
