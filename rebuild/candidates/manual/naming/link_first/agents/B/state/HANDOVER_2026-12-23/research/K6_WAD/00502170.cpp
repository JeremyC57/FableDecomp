// CWorldMap::CreateWorldLevelWad(const CWideString& worldFile, const CWideString& wadFile) -- development build step:
// when both WAD-building switches are on, read the level list from the world file, open the WAD bank for writing and
// add every real level (from index 1) and its thing file to it, then close the bank
// Leaf: ?CreateWorldLevelWad@CWorldMap@@QAEXABVCWideString@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00502170, 383 bytes, `ret 8`. PDB ?CreateWorldLevelWad@CWorldMap@@QAEXABVCW...
// Callees: CWorldMap::GetLevelFilesFromWorldFile(const CWideString&, vector<CWideString>&) 0x00501D30,
//   CCharString(const char*, long) 0x0099EBF0 / ~ 0x0099EAE0, the __fastcall DisplayProgress(const CCharString&, float,
//   bool, bool) 0x009E9F40, CBankFileAsync ctor 0x009D5F80 (CWADBank vtable 0x012442DC stored inline after it, as
//   the landed CWorldMap::SetAsUsingWAD 0x004FDAB0), the default bank block size 0x00997B30 (`mov eax,800h`),
//   CBankFileAsync::OpenFileReadWrite 0x009D5200, CBankFile::BeginUpdateEntries 0x009CE8D0 / EndUpdateEntries
//   0x009CEA70, CWideString copy ctor 0x0099B720 / ~ 0x0099B510, the bank's add-file update 0x00A3A410, the
//   __fastcall GetThingFilenameFromLevelFilename 0x004FAFF0, CBankFileAsync::Close 0x009D58A0, ~CBankFileAsync
//   0x009D6490, free 0x00BFEA14 (vector storage).
// Layout: no CWorldMap members are touched (`this` only forwarded to GetLevelFilesFromWorldFile); the two switches
//   are bytes 0x01375459 / 0x0137545A; the CWADBank local is 0x164 bytes.
// Name fix (agentNF6 2026-11-10): NProgressDisplay::DisplayProgress 0x009E9F40 is ?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z (Ego_r.pdb / FableWin.pdb; namespace NProgressDisplay, (text, float, bool, bool)); the float takes the stack slot either way under __fastcall, so the call bytes are unchanged.
// The body of 0x00501D30 is in view (shared header, called out of line): only then VC7.1 knows that the address of the level list does not escape and
//   keeps its start and end in ebp / ebx to the end of the function.
// Flags: /Gr /O2 /Oy /W3
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_CWORLDMAP_WORLDLOAD
#define FABLE_RETAIL_CWORLDMAP_LOADLEVEL
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_LEVELDIR
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_OUTOFLINE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CAFILE_READVAR_DECL
#define FABLE_RETAIL_CAFILE_GETSAFESECTORSIZE
#include "engine/CWorldMap_GetLevelFilesFromWorldFile.h"
#include "engine/CWADBank.h"

extern bool GAllowDataGeneration;                          // 0x01375459 (Ego_r / FableWin / Ego_d publics)
extern bool g_WADBuildLevels;                              // 0x0137545A

void CWorldMap::CreateWorldLevelWad(const CWideString& world, const CWideString& destination)
{
    if (!GAllowDataGeneration || !g_WADBuildLevels)
        return;
    std::vector<CWideString> levels;
    GetLevelFilesFromWorldFile(world, levels);
    NProgressDisplay::DisplayProgress("Opening WAD bank", -1.0f, false, false);
    CWADBank bank;
    bank.OpenFileReadWrite(destination, 0, CAFile::GetSafeSectorSize());
    bank.BeginUpdateEntries();
    unsigned long count=levels.size();
    for (unsigned long i=1; i<count; ++i) {
        NProgressDisplay::DisplayProgress("Updating WAD bank entries", -1.0f, false, false);
        CWideString level(levels[i]);
        bank.AddFile(level);
        CWideString thing=GetThingFilenameFromLevelFilename(levels[i]);
        bank.AddFile(thing);
    }
    bank.EndUpdateEntries();
    bank.Close();
}
