// COldFileFormatMapHeader8::ConvertFromOld(old) -- takes over a map header of version 7; the new palette is marked "UNINITIALISED"
// Leaf: ?ConvertFromOld@COldFileFormatMapHeader8@@QAEXPBVCOldFileFormatMapHeader7@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FA7F0, 99 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callee: sprintf 0x00BFEB10.
// Home of an inline function of engine/CFileFormatBrush.h (FableWin.pdb: file_format_map.hpp 173 to 182).
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_CFILEFORMAT_MAPHEADER
#define FABLE_RETAIL_CFILEFORMAT_MAPHEADER_CONVERT
#define FABLE_RETAIL_CFILEFORMAT_MAPHEADER_CONVERT_BODY
#include <stdio.h>
#include "engine/CFileFormatBrush.h"

// Fidelity: scaffolding, not retail. The function is inline in the header; this call makes the compiler write it.
namespace {
void ConvertHeader(COldFileFormatMapHeader8& header, const COldFileFormatMapHeader7& old)
{
    header.ConvertFromOld(&old);
}
}
