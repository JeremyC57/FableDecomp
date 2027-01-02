// Part of the bootstrap program only, not of the game: Fable.exe has no such function. It lets phase6_runtime_boundary.cpp call the landed CDefStringTable::SetTableFilename 0x009D4A40.
// Both models of the class have the file name at +0x30.
#include "engine/CDefStringTable.h"

void FableSetDefinitionTableFilename(void* table, const CWideString& filename)
{
    static_cast<CDefStringTable*>(table)->SetTableFilename(filename);
}
