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
// Layout: shared headers (retail CStringParser 0x28 bytes, CDiskFileWin32 0x1c bytes, CParsedItem 12 bytes, STLport 12-byte vectors).
// Shape: the file length is read once into a named local (the vector size, Read's count); buffer[file.Length] rereads the
//   member after Read. The vector<char>(n) ctor stores _M_start in each arm of allocate (retail `mov [esp+6Ch],0 ; mov ebp,
//   [esp+6Ch]`) and memsets the n bytes. The row-local CBasicString<char> Compare / operator== bodies (landed 0x00837E40
//   precedent) let VC7.1 keep the token's PStringData in esi across the out-of-line compare chain and thread the null arm into
//   four back-to-back strcmp intrinsics. The non-string arm is written first; the LoadedOnPlayerProximity value is a named
//   local (its result is unused in retail: only the _stricmp call is left); operator[] is STLport's `*(begin() + n)` (a plain
//   `_M_start + n` computes the element address before the ToWideString call).
// Flags: /Gr /O2 /Oy /W3
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_CWORLDMAP_WORLDLOAD
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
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
#define FABLE_RETAIL_CWORLDMAP_GETLEVELFILES_OWNER
#include "engine/CWorldMap_GetLevelFilesFromWorldFile.h"

// The body is an inline member of the shared header; this helper only makes the compiler write it out here.
namespace {
void ReadLevelFiles(CWorldMapLevelFiles& map, const CWideString& worldFile, std::vector<CWideString>& levelFiles)
{
    map.Read(worldFile, levelFiles);
}
}
