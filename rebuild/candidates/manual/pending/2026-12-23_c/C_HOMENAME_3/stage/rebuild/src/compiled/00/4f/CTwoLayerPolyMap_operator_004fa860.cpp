// CFileFormatMapHeader::ConvertFromOld(old) -- takes over a map header of version 8; the checksum of the static map is 0
// Leaf: ?ConvertFromOld@CFileFormatMapHeader@@QAEXPBVCOldFileFormatMapHeader8@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FA860, 109 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Home of an inline function of engine/CFileFormatBrush.h (FableWin.pdb: file_format_map.hpp 201 to 211).
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_CFILEFORMAT_MAPHEADER
#define FABLE_RETAIL_CFILEFORMAT_MAPHEADER_CONVERT
#define FABLE_RETAIL_CFILEFORMAT_MAPHEADER_CONVERT_BODY
#include <stdio.h>
#include "engine/CFileFormatBrush.h"

// Fidelity: scaffolding, not retail. The function is inline in the header; this call makes the compiler write it.
namespace {
void ConvertHeader(CFileFormatMapHeader& header, const COldFileFormatMapHeader8& old)
{
    header.ConvertFromOld(&old);
}
}
