// CWorldMap::SaveWorldToBinaryFile(CWideString& fileName) -- serialise the world topology (map count and every
// real map from index 1, region count and every real region from index 1) into a memory stream and write it to a
// new disk file
// Leaf: ?SaveWorldToBinaryFile@CWorldMap@@QAEXAAVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FBDE0, 371 bytes, `ret 4`. Ego_r.pdb 0x004CF6E0 / FableWin.pdb 0x01C7FD20
//   ?SaveWorldToBinaryFile@CWorldMap@@QAEXAAVCWideString@@@Z; CMapInfo / CRegion ::SaveBinary(CDataOutputStream&) (QAE, non-const).
// Port (agent BEH54, 2026-12-07): onto the shared headers (engine/CWorldMap.h retail branch: Maps CArray<CMapInfo> +0x20, Regions
//   vector<CRegion> +0x2c; CMapInfo.h / CRegion.h; the stream / file classes as the landed NAnimationEvents::CManager::SaveBinary
//   0x006F92A0). The row-local models are gone, with the made-up non-virtual ??1CMemoryDataOutputStream@@QAE@XZ: the stream is the
//   polymorphic retail class, destroyed in place through the PDB ??1CMemoryDataOutputStream@@UAE@XZ (0x00996B30).
// Callees: CMemoryDataOutputStream ctor 0x00996AF0 / dtor 0x00996B30, CDataOutputStream::WriteSLONG 0x00993EB0,
//   CMapInfo::SaveBinary 0x004FB3E0, CRegion::SaveBinary 0x006BBFD0, CDiskFileWin32(const CWideString&, FileAccessType,
//   unsigned long) 0x0099AD80, CDiskFileWin32::Write 0x0099AA90, CMemoryDataOutputStream::GetLength 0x00994B40 / PeekData
//   0x00995E70; the inlined ~CDiskFileWin32 (vtable 0x0122D06C, Close 0x0099A920, ~CWideString 0x0099B510,
//   ~CBaseClassNonCopyable 0x0099A300).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_TGA_DISK_POSITION_PASS29     // the header's out-of-line GetPosition (vftable slot 7 = 0x0099ABD0, as retail)
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_SAVEWORLDTOBINARY
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_SAVEBINARY
#define FABLE_RETAIL_CMAPINFO_SAVEBINARY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataOutputStream.h"
#include "engine/CArray.h"
#include "engine/CMapInfo.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"

void CWorldMap::SaveWorldToBinaryFile(CWideString& fileName)
{
    CMemoryDataOutputStream stream;
    stream.WriteSLONG(Maps.size());
    for (unsigned long i = 1; i < Maps.size(); ++i)
        Maps[i].SaveBinary(stream);
    stream.WriteSLONG(Regions.size());
    for (unsigned long j = 1; j < Regions.size(); ++j)
        Regions[j].SaveBinary(stream);
    CDiskFileWin32 file(fileName, FILE_ACCESS_CREATE, 2);
    file.Write(stream.PeekData(), stream.GetLength(), 0);
}
