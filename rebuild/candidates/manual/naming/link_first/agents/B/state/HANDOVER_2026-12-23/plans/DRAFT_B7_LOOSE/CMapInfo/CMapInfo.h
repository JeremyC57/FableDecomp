#ifndef FABLE_ENGINE_CMAPINFO_H
#define FABLE_ENGINE_CMAPINFO_H
#include "engine/C2DBoxI.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
class CMap;
#ifdef FABLE_RETAIL_CMAPINFO_LOADBINARY
class CDataInputStream;
#endif
// Layout: original Ego_r CMapInfo TPI0x27b7a size72; native004fc65d
// indexes72-byte entries and reads PMap at+16. All original fields retained.
class CMapInfo {
public:
 C2DBoxI Area;
 CCountedPointer<CMap> PMap;
 CCharString LevelName,LevelScriptName;
 unsigned long MapUID;
 bool Used,Placed,Activated,Loading,LoadedOnPlayerProximity;
 CCharString SerialiseScript;
#ifdef _MSC_VER
 unsigned __int64 LevStamp,TngStamp;
#else
 unsigned char LevStamp[8],TngStamp[8];
#endif
 bool IsSea;
#ifdef FABLE_RETAIL_CMAPINFO_LOADBINARY
 // Retail opt-in (chunk 1013b, row 0x00507650): Ego_r.pdb ??0CMapInfo@@QAE@XZ, ??0CMapInfo@@QAE@ABV0@@Z and
 // ?LoadBinary@CMapInfo@@QAEXAAVCDataInputStream@@@Z (retail 0x004FB4F0), out of line.
#ifndef FABLE_RETAIL_CMAPINFO_CLEAR_CTOR
 CMapInfo();
#endif
 CMapInfo(const CMapInfo& other);
 void LoadBinary(CDataInputStream& stream);
#endif
#ifdef FABLE_RETAIL_CMAPINFO_CLEAR_CTOR
 // Opt-in (row 0x0051BE20 vector<CMapInfo>::resize): Ego_r.pdb ??0CMapInfo@@QAE@XZ with its body visible (home 0x004FDE50) and ?Clear@CMapInfo@@QAEXXZ.
 CMapInfo() { Clear(); }
 void Clear();                                               // 0x004FDDE0
#endif
#if defined(FABLE_RETAIL_CMAPINFO_COPY_DECL) && !defined(FABLE_RETAIL_CMAPINFO_LOADBINARY)
 // Opt-in (row 0x00519CD0): Ego_r.pdb ??0CMapInfo@@QAE@ABV0@@Z (0x005110B0) and ??4CMapInfo@@QAEAAV0@ABV0@@Z (0x00513BF0), out of line there. Declarations only.
 CMapInfo(const CMapInfo& other);                            // 0x005110B0
 CMapInfo& operator=(const CMapInfo& other);                 // 0x00513BF0
#endif
#ifdef FABLE_RETAIL_CMAPINFO_SAVEBINARY
 // Opt-in (agent BEH54, 2026-12-07, row 0x004FBDE0 CWorldMap::SaveWorldToBinaryFile): Ego_r.pdb 0x004CEA50 / FableWin.pdb 0x01C9FCF0
 // ?SaveBinary@CMapInfo@@QAEXAAVCDataOutputStream@@@Z, out of line in retail (0x004FB3E0). Declaration only.
 void SaveBinary(class CDataOutputStream& stream);           // 0x004FB3E0
#endif
};
FABLE_STATIC_ASSERT_AT(34, sizeof(CMapInfo)==72);
#endif
