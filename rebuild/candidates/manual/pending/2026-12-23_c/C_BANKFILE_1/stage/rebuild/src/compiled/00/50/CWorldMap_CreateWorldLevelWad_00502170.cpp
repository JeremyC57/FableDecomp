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
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
// CX1: CCharString / CWideString from the shared fable_string.h and CAFile from engine/CAFile.h (opt-in FABLE_RETAIL_CAFILE_GETSAFESECTORSIZE:
//   Ego_r.pdb / FableWin.pdb ?GetSafeSectorSize@CAFile@@SIJXZ, 0x00997B30); the row-local string models are gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE_GETSAFESECTORSIZE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_CBANKFILE_EDITOR_ENTRY_UPDATE
#define FABLE_RETAIL_CBANKFILE_ENTRIES
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CWADBank.h"                            // CWADBank, 0x164 bytes: its constructor and destructor are compiler-made; class table 0x012442DC
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float progress, bool a, bool b); }   // 0x009E9F40
extern bool GAllowDataGeneration;                          // 0x01375459 (Ego_r / FableWin / Ego_d publics; NF236: was g_WADBuildEnabled)
extern bool g_WADBuildLevels;                           // 0x0137545A
template <class T> struct vector {                      // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    ~vector()
    {
        for (T* p = _M_start; p != _M_finish; ++p)
            p->~T();
        if (_M_start)
            free(_M_start);
    }
    unsigned long size() const { return _M_finish - _M_start; }
    T& operator[](unsigned long n) { return _M_start[n]; }
};
// Naming (NF480 gen, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x004FAFF0 ?GetThingFilenameFromLevelFilename@CWorldMap@@SI?AVCWideString@@ABV2@@Z (was ?GetThingFilenameFromLevelFilename@@YI?AVCWideString@@ABV1@@Z)
class CWorldMap { public:
    void GetLevelFilesFromWorldFile(const CWideString& worldFile, vector<CWideString>& levelFiles);   // 0x00501D30
    void CreateWorldLevelWad(const CWideString& worldFile, const CWideString& wadFile);
 public: static CWideString __fastcall GetThingFilenameFromLevelFilename(CWideString const&); };
CWideString* ReadLevelFileList(const CWideString& worldFile, CWideString* first, CWideString* last);
// Same-TU stand-in for GetLevelFilesFromWorldFile 0x00501D30 (retail's LTCG knowledge): with its body visible VC7.1
// knows the level-file vector's address does not escape, so begin/end stay in registers across the later calls.
#pragma auto_inline(off)
void CWorldMap::GetLevelFilesFromWorldFile(const CWideString& worldFile, vector<CWideString>& levelFiles)
{
    levelFiles._M_finish = ReadLevelFileList(worldFile, levelFiles._M_start, levelFiles._M_end_of_storage);
}
#pragma auto_inline(on)
void CWorldMap::CreateWorldLevelWad(const CWideString& worldFile, const CWideString& wadFile)
{
    if (!GAllowDataGeneration || !g_WADBuildLevels)
        return;
    vector<CWideString> levelFiles;
    GetLevelFilesFromWorldFile(worldFile, levelFiles);
    NProgressDisplay::DisplayProgress("Opening WAD bank", -1.0f, false, false);
    CWADBank bank;
    bank.OpenFileReadWrite(wadFile, 0, CAFile::GetSafeSectorSize());
    bank.BeginUpdateEntries();
    unsigned long count = levelFiles.size();
    for (unsigned long i = 1; i < count; ++i) {
        NProgressDisplay::DisplayProgress("Updating WAD bank entries", -1.0f, false, false);
        CWideString levelFile(levelFiles[i]);
        bank.AddFile(levelFile);
        CWideString thingFile = CWorldMap::GetThingFilenameFromLevelFilename(levelFiles[i]);
        bank.AddFile(thingFile);
    }
    bank.EndUpdateEntries();
    bank.Close();
}