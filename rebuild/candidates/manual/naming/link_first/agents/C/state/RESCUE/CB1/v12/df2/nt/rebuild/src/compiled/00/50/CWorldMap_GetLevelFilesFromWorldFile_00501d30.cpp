// CWorldMap::GetLevelFilesFromWorldFile(const CWideString& worldFile, std::vector<CWideString>& levelFiles) -- read the world file into a zeroed buffer and parse it: "NewMap <n>" starts map n, "LevelName "<file>"" names its level file under the levels directory, "EndMap" stores that name as levelFiles[n]
// Leaf: ?GetLevelFilesFromWorldFile@CWorldMap@@IAEXABVCWideString@@AAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00501D30, 1087 bytes including the int3 VC7.1 emits after the final no-return
//   `call _CxxThrowException` (the chunk oracle strips it as padding: 1086; grade against the N+1 row as the 2026-10-22
//   int3 rows, GOTCHAS line 555), `ret 8`. Ego_r.pdb / FableWin.pdb
//   ?GetLevelFilesFromWorldFile@CWorldMap@@IAEXABVCWideString@@AAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
//   (protected; `this` is never read). Sole caller CWorldMap::CreateWorldLevelWad 0x00502170 (landed).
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
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY           // ~list<CStringParserCommentBoundaries> 0x004046B0: called, no copy here
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL       // vector<CWideString>::resize 0x00412B70
#define FABLE_RETAIL_STLP_FILL_CHAR                     // vector<char>(n) fills through memset
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY          // the bodies of 0x004115A0 are visible, the calls stay
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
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

class CWorldMap {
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