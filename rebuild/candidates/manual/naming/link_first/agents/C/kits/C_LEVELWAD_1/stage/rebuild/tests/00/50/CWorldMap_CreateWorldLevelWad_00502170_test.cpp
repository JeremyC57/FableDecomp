// Behaviour test for 0x00502170: CWorldMap::CreateWorldLevelWad(const CWideString& worldFile, const CWideString& wadFile) -- a step of the development build: puts every level of a world file, and its thing file, into a bank file
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected lists and calls were read from the code of Fable.exe. The world files are short texts; a small reader stands for CStringParser.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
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
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS   // CExceptionBase(const char*), both PDBs (engine/CExceptionBase.h opt-in)
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR     // ??0CGenericException@@QAE@PBD@Z, text handed to the base (opt-in)
#include "engine/CGenericException.h"
#include "engine/CBaseClass.h"
#define FABLE_RETAIL_CSTRINGPARSER
#include "engine/CStringParser.h"
#include "engine/CWADBank.h"                            // CWADBank, 0x164 bytes; class table 0x012442DC
#include "engine/CDateAndTime.h"
#include "engine/CFileInformation.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer

#include <wchar.h>
class CWorldMap {
public:
    void CreateWorldLevelWad(const CWideString& worldFile, const CWideString& wadFile);
    static CWideString __fastcall GetThingFilenameFromLevelFilename(const CWideString& levelFile);
    static void Read(const CWideString& world, std::vector<CWideString>& levels) { ((CWorldMap*)g_blob)->GetLevelFilesFromWorldFile(world, levels); }
protected:
    void GetLevelFilesFromWorldFile(const CWideString& worldFile, std::vector<CWideString>& levelFiles);
};
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float progress, bool a, bool b); }
namespace NResourceDirectoryNames { CWideString __fastcall GetLevelDir(); }
extern bool g_WADBuildLevels, GAllowDataGeneration; bool g_WADBuildLevels, GAllowDataGeneration;
// Strings of the test: the string word points to a block whose first word is the text, as the row's comparison reads it; no word for an empty string.
// Wide strings hold the same block; the row never looks into them. Every string that is made has to be ended: g_strings counts them.
static int g_strings; static int g_files, g_displays; static const char* g_world; static const void* g_worldName; static const void* g_wad; static char g_order[2048];
struct Block { const char* text; unsigned a, b, c; long owners; };
static void* Make(const char* s, size_t n) { if (!n) return 0; Block* b = (Block*)calloc(1, sizeof(Block)); char* t = (char*)calloc(1, n + 1); memcpy(t, s, n); b->text = t; b->owners = 1; return b; }
static const char* TextOf(const void* s) { Block* b = *(Block* const*)s; return b ? b->text : ""; }
static void Put(void* s, const char* t) { *(void**)s = Make(t, strlen(t)); }
static CCharString Narrow(const char* t, size_t n) { CCharString s; *(void**)&s = Make(t, n); return s; }
static void Note(const char* s) { strcat(g_order, s); }
// A small reader of words, numbers and signs in the place of CStringParser's functions. It reads the text that the row hands to Init.
static const char* g_at;
static void Blank() { while (*g_at == ' ' || *g_at == '\n') ++g_at; }
static bool Letter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
static bool Digit(char c) { return c >= '0' && c <= '9'; }
static CCharString Word() { Blank(); const char* s = g_at; while (Letter(*g_at) || Digit(*g_at)) ++g_at; return Narrow(s, g_at - s); }
static CCharString Sign() { Blank(); const char* s = g_at; if (*g_at) ++g_at; return Narrow(s, g_at - s); }
// Stand-ins.
CBankFile::CBankFile() { }
CBankFileAsync::CBankFileAsync() { Note("bank "); }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CCharString::CCharString(const CCharString& other) : PStringData(0) { ++g_strings; Put(this, TextOf(&other)); }
CCharString::CCharString(const char* text, long length) : PStringData(0) { CHECK(length == -1); ++g_strings; Put(this, text); }
CCharString::CCharString() : PStringData(0) { ++g_strings; }
CDiskFileWin32::CDiskFileWin32(const CWideString& name, FileAccessType access, unsigned long flags) { CHECK((void*)&name == g_worldName && access == FILE_ACCESS_READ && flags == 2); At<long>(this, 0xc) = strlen(g_world); ++g_files; }
CWideString::CWideString(const CWideString& other) : PStringData(0) { ++g_strings; Put(this, TextOf(&other)); }
CWideString::CWideString() : PStringData(0) { ++g_strings; }
template std::_List_base<CStringParserCommentBoundaries, std::allocator<CStringParserCommentBoundaries> >::~_List_base();
CBankFile::~CBankFile() { }
CBankFileAsync::~CBankFileAsync() { Note("gone "); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CCharString::~CCharString() { --g_strings; }
CWideString::~CWideString() { --g_strings; }
const CCharString& CCharString::operator=(const CCharString& other) { Put(this, TextOf(&other)); return *this; }
const CWideString& CWideString::operator=(const CWideString& other) { Put(this, TextOf(&other)); return *this; }
CCharString __fastcall operator+(const CCharString& left, const CCharString& right) { char s[256]; strcpy(s, TextOf(&left)); strcat(s, TextOf(&right)); return Narrow(s, strlen(s)); }
void CBankFile::AddEntryMultipleFiles(CCharString const &, unsigned long, CArray<CCharString> const &, CCountedPointer<CBankStateBlock>) { Log("CBankFile::AddEntryMultipleFiles", this); }
void CWADBank::AddFile(const CWideString& name) { Note("add "); Note(TextOf(&name)); Note(" "); }
unsigned long CBankFile::AdjustUpdateEntries() { Log("CBankFile::AdjustUpdateEntries", this); return 0; }
void CBankFile::BeginUpdateEntries() { Note("begin "); }
CAFile * CDiskFileWin32::Clone() const { Log("CDiskFileWin32::Clone", this); return 0; }
void CBankFile::Close() { Log("CBankFile::Close", this); }
void CBankFileAsync::Close() { Note("close "); }
void CDiskFileWin32::Close() { --g_files; }
void __fastcall NProgressDisplay::DisplayProgress(const CCharString& text, float progress, bool a, bool b) { CHECK(progress == -1.0f && !a && !b); const char* s = TextOf(&text); if (strcmp(s, "Getting level files from world map") == 0) { ++g_displays; return; } Note("["); Note(s); Note("] "); }
void CBankFile::EndUpdateEntries() { Note("end "); }
long CAFile::GetAlignment() const { Log("CAFile::GetAlignment", this); return 0; }
unsigned long CWADBank::GetDataFormatVersion() { Log("CWADBank::GetDataFormatVersion", this); return 0; }
CCharString CBankFile::GetEnumerationType(unsigned long) const { Log("CBankFile::GetEnumerationType", this); return *(const CCharString*)g_blob; }
CFileInformation CAFile::GetFileInformation() { Log("CAFile::GetFileInformation", this); return *(const CFileInformation*)g_blob; }
CFileInformation CDiskFileWin32::GetFileInformation() { Log("CDiskFileWin32::GetFileInformation", this); return *(const CFileInformation*)g_blob; }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { Log("CBankFile::GetLastModifiedTime", this); return *(const CDateAndTime*)g_blob; }
CWideString __fastcall NResourceDirectoryNames::GetLevelDir() { CWideString s; Put(&s, "Levels/"); return s; }
CWideString CDiskFileWin32::GetPathname() const { Log("CDiskFileWin32::GetPathname", this); return *(const CWideString*)g_blob; }
long CDiskFileWin32::GetPosition() const { Log("CDiskFileWin32::GetPosition", this); return 0; }
long __fastcall CAFile::GetSafeSectorSize() { return 0x800; }
CWideString __fastcall CWorldMap::GetThingFilenameFromLevelFilename(const CWideString& level) { char s[256]; strcpy(s, TextOf(&level)); strcat(s, "+things"); CWideString w; Put(&w, s); return w; }
void CStringParser::Init(const char* text, void (__fastcall* error)(const CCharString&), const CCharString& file, long line) { CHECK(error == 0 && line == 0 && !*TextOf(&file) && strcmp(text, g_world) == 0); g_at = text; }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { Log("CBankFile::IsDiskFile", this); return false; }
bool CAFile::IsIOFinished() const { Log("CAFile::IsIOFinished", this); return false; }
bool CDiskFileWin32::IsOpen() const { Log("CDiskFileWin32::IsOpen", this); return false; }
void CDiskFileWin32::MovePosition(long) { Log("CDiskFileWin32::MovePosition", this); }
bool CStringParser::NextItemExists() { Blank(); return *g_at != 0; }
void CBankFile::NotifyBankOpened() { Log("CBankFile::NotifyBankOpened", this); }
void CBankFile::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &) { Log("CBankFile::NotifyBankSize", this); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryAdded", this); }
void CBankFile::NotifyEntryRemoved(unsigned long) { Log("CBankFile::NotifyEntryRemoved", this); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, CArray<char> const &) { Log("CBankFile::NotifyEntryUpdated", this); }
void CBankFile::NotifyPostEntriesLoaded() { Log("CBankFile::NotifyPostEntriesLoaded", this); }
const char CCharString::NullChar = 0;
void CDiskFileWin32::Open(CWideString const &, FileAccessType, unsigned long) { Log("CDiskFileWin32::Open", this); }
bool CBankFile::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFile::OpenFileReadOnly", this); return false; }
bool CBankFileAsync::OpenFileReadOnly(CWideString const &, unsigned long) { Log("CBankFileAsync::OpenFileReadOnly", this); return false; }
void CBankFile::OpenFileReadWrite(CWideString const &, unsigned long, unsigned long) { Log("CBankFile::OpenFileReadWrite", this); }
void CBankFileAsync::OpenFileReadWrite(const CWideString& name, unsigned long flags, unsigned long alignment) { CHECK((void*)&name == g_wad && flags == 0 && alignment == 0x800); Note("open "); }
bool CBankFile::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFile::OpenReadOnly", this); return false; }
bool CBankFileAsync::OpenReadOnly(CCharString const &, unsigned long) { Log("CBankFileAsync::OpenReadOnly", this); return false; }
void CBankFile::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFile::OpenReadWrite", this); }
void CBankFileAsync::OpenReadWrite(CCharString const &, unsigned long, unsigned long) { Log("CBankFileAsync::OpenReadWrite", this); }
EParsedItemType CStringParser::PeekNextItemType() { Blank(); return Letter(*g_at) ? PARSED_ITEM_STRING : Digit(*g_at) ? PARSED_ITEM_INTEGER : PARSED_ITEM_SYMBOL; }
void CBankFile::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream &, CDataOutputStream &) { Log("CBankFile::PrepareDataForInclusion", this); }
void CDiskFileWin32::Read(void* to, long size, CASuspendableProcess* process) { char* b = (char*)to; CHECK(size == (long)strlen(g_world) && process == 0); for (long i = 0; i <= size; ++i) CHECK(b[i] == 0); memcpy(b, g_world, size); b[size] = 0x55; g_at = 0; }   // the row has to end the text itself
long CStringParser::ReadAsInteger() { Blank(); long n = 0; while (Digit(*g_at)) n = 10 * n + *g_at++ - '0'; return n; }
CCharString CStringParser::ReadAsString() { return Word(); }
CCharString CStringParser::ReadAsStringUntilString(const CCharString& end) { const char* s = g_at; const char* e = strstr(s, TextOf(&end)); if (!e) e = s + strlen(s); g_at = e; return Narrow(s, e - s); }
CCharString CStringParser::ReadAsSymbol() { return Sign(); }
bool CStringParser::ReadNextItem(CParsedItem&) { if (Digit(*g_at)) Word(); else Sign(); return true; }
void CDiskFileWin32::SetLength(long) { Log("CDiskFileWin32::SetLength", this); }
void CDiskFileWin32::SetPosition(long) { Log("CDiskFileWin32::SetPosition", this); }
CCharString CWideString::ToCharString() const { return Narrow(TextOf(this), strlen(TextOf(this))); }
CWideString CCharString::ToWideString() const { CWideString s; Put(&s, TextOf(this)); return s; }
void CBankFile::Update() { Log("CBankFile::Update", this); }
void CDiskFileWin32::Write(void const *, long, CASuspendableProcess *) { Log("CDiskFileWin32::Write", this); }

// Runs 0x00501D30 on a world file and compares the list it fills; "|" ends each name.
static void Levels(const char* world, const char* expected, int displays)
{
    char got[1024]; got[0] = 0; g_world = world; g_displays = 0; g_strings = 0; g_files = 0;
    {
        CWideString name; g_worldName = &name; std::vector<CWideString> levels; CWorldMap::Read(name, levels);
        for (CWideString* p = levels.begin(); p != levels.end(); ++p) { strcat(got, TextOf(p)); strcat(got, "|"); }
    }
    if (strcmp(got, expected)) { ++g_fails; printf("got      %s\n   expected %s\n", got, expected); }
    CHECK(g_displays == displays && g_strings == 0 && g_files == 0);       // every string and the file are ended
}
static void TestLevels()
{
    Levels("", "", 0);                                                     // nothing in the file
    Levels("Version 7; START_INITIAL_QUESTS", "", 0);                      // other words are passed over
    Levels("NewMap 1;\nMapX 32;\nLevelName \"Oakvale.lev\";\nEndMap;\n", "|Levels/Oakvale.lev|", 1);
    Levels("NewMap 1; LevelName \"A.lev\"; EndMap; NewMap 2; LevelName \"B.lev\"; LoadedOnPlayerProximity TRUE; EndMap; NewMap 5; LevelName \"C.lev\"; EndMap;",
           "|Levels/A.lev|Levels/B.lev|||Levels/C.lev|", 3);                // the list grows to the number of the map
    Levels("NewMap 3; LevelName \"C.lev\"; EndMap; NewMap 1; LevelName \"A.lev\"; EndMap;", "|Levels/A.lev||Levels/C.lev|", 2);      // any order, no shrinking
    Levels("NewMap 0; LevelName \"Z.lev\"; EndMap;", "", 1);               // map 0 is not stored
    Levels("NewMap 2; EndMap;", "|||", 1);                                 // a map without a name gets the empty one
    Levels("LoadedOnPlayerProximity NewMap 4; EndMap;", "", 0);            // the value of the switch is read as a value, not as a key
    Levels("NewMap 1; LevelName \"open", "", 1);                           // no closing sign: read to the end
    g_world = "NewMap 1; LevelName Oakvale; EndMap;"; bool thrown = false; // a name without the opening sign
    { CWideString name; g_worldName = &name; std::vector<CWideString> levels; try { CWorldMap::Read(name, levels); } catch (CGenericException&) { thrown = true; } CHECK(thrown && levels.size() == 0); }
}
// Runs 0x00502170: the levels come from 0x00501D30 in the same object, read from the text.
static void Wad(const char* world, const char* expected)
{
    g_world = world; g_order[0] = 0; g_strings = 0; g_files = 0;
    { CWideString name, wad; g_worldName = &name; g_wad = &wad; ((CWorldMap*)g_blob)->CreateWorldLevelWad(name, wad); }
    if (strcmp(g_order, expected)) { ++g_fails; printf("ran      %s\n   expected %s\n", g_order, expected); }
    CHECK(g_strings == 0 && g_files == 0);
}
static void TestWad()
{
    const char* two = "NewMap 1; LevelName \"A.lev\"; EndMap; NewMap 2; LevelName \"B.lev\"; EndMap;";
    GAllowDataGeneration = false; g_WADBuildLevels = true; Wad(two, ""); GAllowDataGeneration = true; g_WADBuildLevels = false; Wad(two, "");   // both switches are needed
    g_WADBuildLevels = true;
    Wad("", "[Opening WAD bank] bank open begin end close gone ");
    Wad("NewMap 1; LevelName \"A.lev\"; EndMap;", "[Opening WAD bank] bank open begin [Updating WAD bank entries] add Levels/A.lev add Levels/A.lev+things end close gone ");
    Wad(two, "[Opening WAD bank] bank open begin [Updating WAD bank entries] add Levels/A.lev add Levels/A.lev+things [Updating WAD bank entries] add Levels/B.lev add Levels/B.lev+things end close gone ");
}
static void Test() { TestWad(); TestLevels(); }

int main()
{
    Test();
    printf(g_fails ? "00502170_TEST FAIL\n" : "00502170_TEST PASS\n");
    return g_fails ? 1 : 0;
}
