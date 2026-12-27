// CWorldMap::GetLevelFilesFromWorldFile(const CWideString& worldFile, std::vector<CWideString>& levelFiles) -- read the world file into a zeroed buffer and parse it: "NewMap <n>" starts map n, "LevelName "<file>"" names its level file under the levels directory, "EndMap" stores that name as levelFiles[n]
// Leaf: ?GetLevelFilesFromWorldFile@CWorldMap@@IAEXABVCWideString@@AAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00501D30, 1087 bytes including the int3 VC7.1 emits after the final no-return
//   `call _CxxThrowException` (the chunk oracle strips it as padding: 1086; grade against the N+1 row as the 2026-10-22
//   int3 rows, GOTCHAS line 555), `ret 8`. Ego_r.pdb / FableWin.pdb
//   ?GetLevelFilesFromWorldFile@CWorldMap@@IAEXABVCWideString@@AAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
//   (protected; `this` is never read). Sole caller CWorldMap::CreateWorldLevelWad 0x00502170, the second function of this file.
// Unit: 0x00501D30 and 0x00502170 stand in one source file here; the row 0x00502170 includes this file. In 0x00502170 Fable.exe keeps the list's begin and
//   end in registers after the call: the compiler saw that the callee does not keep the list's address. So the bodies of STLport's resize,
//   _M_fill_insert and _M_insert_overflow are visible (FABLE_RETAIL_STLP_VECTOR), as in Fable.exe's source file.
// Flag /Gr: STLport's free functions that those bodies call are __fastcall in Fable.exe (for example 0x0040DD60, 0x0040F5B0).
// Callees of 0x00502170: 0x00501D30, DisplayProgress 0x009E9F40, CBankFileAsync's constructor 0x009D5F80 and destructor 0x009D6490 (CWADBank's own are the
//   compiler's; class table 0x012442DC), CAFile::GetSafeSectorSize 0x00997B30, OpenFileReadWrite 0x009D5200, BeginUpdateEntries 0x009CE8D0, AddFile
//   0x00A3A410, GetThingFilenameFromLevelFilename 0x004FAFF0, EndUpdateEntries 0x009CEA70, Close 0x009D58A0.
// Callees: CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) 0x0099AD80, CDiskFileWin32::Read 0x0099A960 (called
//   directly on the local), malloc 0x00BFEA0E / free 0x00BFEA14 (the STLport vector<char> buffer), CCharString() 0x0099E4B0,
//   CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, CCharString::operator= 0x0099EFB0, CBaseClass() 0x0099A2D0,
//   CStringParser::Init(const char*, callback, const CCharString&, long) 0x009B9530 (the inline char* ctor; its out-of-line copy
//   is 0x00414E30), NextItemExists 0x009BA4F0, PeekNextItemType 0x009BA900, ReadNextItem(CParsedItem&) 0x009BA080,
//   ReadAsString 0x009BA6F0, ReadAsInteger 0x009BA540, ReadAsSymbol 0x009BA790, ReadAsStringUntilString 0x009BA330,
//   CBasicString<char>::operator==(const char*) 0x004115A0 (the inline CCharString compare's non-null arm),
//   NProgressDisplay::DisplayProgress(const CCharString&, float, bool, bool) 0x009E9F40 (__fastcall),
//   vector<CWideString>::resize(size_type) 0x00412B70, CCharString::ToWideString 0x0099E480, CWideString::operator= 0x0099B7D0,
//   ~CWideString 0x0099B510, NResourceDirectoryNames::GetLevelDir 0x0041A060 (__fastcall), CWideString::ToCharString 0x0099B2C0,
//   operator+(const CCharString&, const CCharString&) 0x0099F570 (__fastcall), _stricmp 0x00BFEBA8, the compiler-generated
//   ~CStringParser (~list<CStringParserCommentBoundaries> 0x004046B0, ~CBaseClass 0x0099A2E0), the inline ~CDiskFileWin32
//   (vtable 0x0122D06C, Close 0x0099A920, ~CBaseClassNonCopyable 0x0099A300), _CxxThrowException 0x00BFEB84 with
//   __TI2?AVCGenericException@@ 0x013692F8 (RTTI: CGenericException : CExceptionBase, 1 byte).
// Literals: "" 0x0122D70E, "Getting level files from world map" 0x01244730, "NewMap" 0x01244780, "EndMap" 0x01244778,
//   "LoadedOnPlayerProximity" 0x01244760, "LevelName" 0x01244754, "TRUE" 0x0122D6D4, "\"" 0x0122DF24; NullChar 0x0129AAF4.
// Layout: engine/CStringParser.h (0x28 bytes), engine/CDiskFileWin32.h (0x1c bytes), CParsedItem 12 bytes, STLport 12-byte vectors.
// Shape: the file length is read once into a named local (the vector size, Read's count); buffer[file.GetLength()] rereads the
//   member after Read. The vector<char>(n) ctor stores _M_start in each arm of allocate (retail `mov [esp+6Ch],0 ; mov ebp,
//   [esp+6Ch]`) and memsets the n bytes. The visible CBasicString<char> Compare / operator== bodies (switches of fable_string.h)
//   let VC7.1 keep the token's PStringData in esi across the out-of-line compare chain and thread the null arm into
//   four back-to-back strcmp intrinsics. The non-string arm is written first; the LoadedOnPlayerProximity value is a named
//   local (its result is unused in retail: only the _stricmp call is left); operator[] is STLport's `*(begin() + n)` (a plain
//   `_M_start + n` computes the element address before the ToWideString call).


// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_STLP_VECTOR                        // the bodies of resize 0x00412B70 and _M_fill_insert 0x004126E0
#define FABLE_RETAIL_STLP_FILL_CHAR                     // vector<char>(n) fills through memset
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD   // STLport 4.6 _algobase.h: the helper of _M_fill_insert has the name and the loop of 0x0040FBF0
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY          // the bodies of 0x004115A0 are visible, the calls stay
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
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
#include "engine/CDiskFileWin32.h"
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570

namespace NResourceDirectoryNames { CWideString __fastcall GetLevelDir(); }   // 0x0041A060
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float fraction, bool a, bool b); }   // 0x009E9F40

#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS   // CExceptionBase(const char*), both PDBs (engine/CExceptionBase.h opt-in)
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR     // ??0CGenericException@@QAE@PBD@Z, text handed to the base (opt-in)
#include "engine/CGenericException.h"

#include "engine/CBaseClass.h"
class CASuspendableProcess;

#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30        // the constructor from text, expanded here; ~_List_base 0x004046B0 declared only
#include "engine/CStringParser.h"

#include "engine/CWADBank.h"                            // CWADBank, 0x164 bytes; class table 0x012442DC
extern bool GAllowDataGeneration;                       // 0x01375459
extern bool g_WADBuildLevels;                           // 0x0137545A, descriptive name as at HEAD
class CWorldMap {
public:
    void CreateWorldLevelWad(const CWideString& worldFile, const CWideString& wadFile);                // 0x00502170
    static CWideString __fastcall GetThingFilenameFromLevelFilename(const CWideString& levelFile);     // 0x004FAFF0
protected:
    void GetLevelFilesFromWorldFile(const CWideString& worldFile, std::vector<CWideString>& levelFiles);
};

void CWorldMap::GetLevelFilesFromWorldFile(const CWideString& worldFile, std::vector<CWideString>& levelFiles)
{
    CDiskFileWin32 file(worldFile, FILE_ACCESS_READ, 2);
    long length = file.GetLength();
    std::vector<char> buffer(length + 1);
    file.Read(&buffer[0], length, 0);
    buffer[file.GetLength()] = 0;
    CParsedItem item;
    CStringParser parser(&buffer[0]);
    CCharString levelName;
    long map = 0;
    while (parser.NextItemExists()) {
        if (parser.PeekNextItemType() != PARSED_ITEM_STRING) {
            parser.ReadNextItem(item);
        } else {
            CCharString token = parser.ReadAsString();
            if (token == "NewMap") {
                NProgressDisplay::DisplayProgress("Getting level files from world map", -1.0f, false, false);
                map = parser.ReadAsInteger();
            } else if (token == "EndMap") {
                if (map != 0) {
                    if (levelFiles.size() < (unsigned int)(map + 1))
                        levelFiles.resize(map + 1);
                    levelFiles[map] = levelName.ToWideString();
                }
            } else if (token == "LoadedOnPlayerProximity") {
                CCharString value = parser.ReadAsString();
                bool loadedOnPlayerProximity = value.EqualsCaseInsensitive("TRUE");
            } else if (token == "LevelName") {
                if (!(parser.ReadAsSymbol() == "\""))
                    throw CGenericException("GetLevelFilesFromWorldFile");
                levelName = NResourceDirectoryNames::GetLevelDir().ToCharString() + parser.ReadAsStringUntilString("\"");
            }
        }
    }
}

// 0x00502170: a step of the development build. When both switches are on, every level of the world file (the first real one has index 1) and its thing
// file go into the bank.
void CWorldMap::CreateWorldLevelWad(const CWideString& worldFile, const CWideString& wadFile)
{
    if (!GAllowDataGeneration || !g_WADBuildLevels)
        return;
    std::vector<CWideString> levelFiles;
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
