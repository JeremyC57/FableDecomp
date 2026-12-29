// Links the row object: CMiniMapDisplay::InitialiseMiniMapFileLoading_Region loads the minimap file of the region or makes a new one, by the files that are there, their times and the wish to make it again.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>
class CTexture; class CWorldMap; class CRegion;
static int g_strings, g_bad;
class CWideString { public: CWideString(const unsigned short* text); CWideString(const CWideString& other); ~CWideString(); unsigned short* Text; };
class CCharString { public: CCharString(const char* text); CCharString(const CCharString& other); ~CCharString(); CWideString ToWideString() const; char* Text; };
#define W(x) ((const wchar_t*)(x))
static unsigned short* Join(const unsigned short* a, const unsigned short* b) { wchar_t* r = (wchar_t*)malloc(2 * (wcslen(W(a)) + wcslen(W(b)) + 1)); wcscpy(r, W(a)); wcscat(r, W(b)); return (unsigned short*)r; }
static const unsigned short g_none[1] = { 0 };
CWideString::CWideString(const unsigned short* text) : Text(Join(text, g_none)) { ++g_strings; }
CWideString::CWideString(const CWideString& other) : Text(Join(other.Text, g_none)) { ++g_strings; }
CWideString::~CWideString() { --g_strings; free(Text); Text = 0; }
CWideString __fastcall operator+(const CWideString& a, const CWideString& b) { unsigned short* t = Join(a.Text, b.Text); CWideString r(t); free(t); return r; }
CWideString __fastcall operator+(const CWideString& a, const unsigned short* b) { unsigned short* t = Join(a.Text, b); CWideString r(t); free(t); return r; }
CCharString::CCharString(const char* text) : Text(strcpy((char*)malloc(strlen(text) + 1), text)) { ++g_strings; }
CCharString::CCharString(const CCharString& other) : Text(strcpy((char*)malloc(strlen(other.Text) + 1), other.Text)) { ++g_strings; }
CCharString::~CCharString() { --g_strings; free(Text); Text = 0; }
CCharString __fastcall operator+(const CCharString& a, const char* b) { char t[80]; strcpy(t, a.Text); strcat(t, b); return CCharString(t); }
CWideString CCharString::ToWideString() const { unsigned short t[80]; int i = 0; do t[i] = Text[i]; while (Text[i++]); return CWideString(t); }
CWideString minimapFilePathArtist((const unsigned short*)L"art/"); CWideString minimapFilePathProgmr((const unsigned short*)L"prog/");
class CDateAndTime { public: CDateAndTime(long year, unsigned long month, unsigned long day, unsigned long hour, unsigned long minute, unsigned long second, unsigned long millisecond); bool operator>(const CDateAndTime& other) const; long Fields[7]; };
CDateAndTime::CDateAndTime(long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f, unsigned long g) { Fields[0] = a; Fields[1] = b; Fields[2] = c; Fields[3] = d; Fields[4] = e; Fields[5] = f; Fields[6] = g; }
bool CDateAndTime::operator>(const CDateAndTime& other) const { for (int i = 1; i < 7; ++i) if (Fields[i] != i || other.Fields[i] != i) ++g_bad; return Fields[0] > other.Fields[0]; }
class CAFile { public: static bool __fastcall PathExists(const CWideString& path); static CDateAndTime __fastcall GetFileModifiedTime(const CWideString& path); static void __fastcall CreateDirectoryW(const CWideString& path); };
static bool g_artDir, g_progDir, g_art, g_prog, g_valid; static int g_artTime, g_progTime, g_worldTime; static char g_log[300];
static void Log(const char* what, const CWideString* path) { strcat(g_log, what); if (path) { char t[80]; int i = 0; do t[i] = (char)path->Text[i]; while (path->Text[i++]); strcat(g_log, t); } strcat(g_log, ";"); }
#define IS(path, text) (wcscmp(W(path.Text), text) == 0)
bool __fastcall CAFile::PathExists(const CWideString& path)
{
    if (IS(path, L"art/")) return g_artDir; if (IS(path, L"prog/")) return g_progDir; if (IS(path, L"art/Oakvale.tga")) return g_art; if (IS(path, L"prog/Oakvale.tga")) return g_prog; ++g_bad; return false;
}
CDateAndTime __fastcall CAFile::GetFileModifiedTime(const CWideString& path)
{
    int t = 0; if (IS(path, L"Data\\Levels\\Albion.wld")) t = g_worldTime; else if (IS(path, L"art/Oakvale.tga")) t = g_artTime; else if (IS(path, L"prog/Oakvale.tga")) t = g_progTime; else ++g_bad;
    return CDateAndTime(t, 1, 2, 3, 4, 5, 6);
}
void __fastcall CAFile::CreateDirectoryW(const CWideString& path) { Log("dir ", &path); }
struct CRegionMinimap { void Initialise(); void InitialiseRegionMinimapSize(const CWorldMap& map, const CRegion& region); void LoadRegionMinimapTGAFile(const CWideString& path);
    void CreateRegionMinimapTGAFile(const CWorldMap& map, const CWideString& path); bool IsValid() const; void InitialiseTexture(); CTexture* GetRegionMinimapTexture(); void ReleaseSurface(); };
class CMiniMapDisplay { public: void InitialiseMiniMapFileLoading_Region(const CRegion& region, const CCharString& level, bool regenerate); };
static unsigned long g_display[40]; static const void *g_region, *g_map = &g_display[39];
#define ME if ((void*)this != &g_display[0x54 / 4]) ++g_bad
void CRegionMinimap::Initialise() { ME; Log("init", 0); }
void CRegionMinimap::InitialiseRegionMinimapSize(const CWorldMap& map, const CRegion& region) { ME; if (&map != g_map || &region != g_region) ++g_bad; Log("size", 0); }
void CRegionMinimap::LoadRegionMinimapTGAFile(const CWideString& path) { ME; Log("load ", &path); }
void CRegionMinimap::CreateRegionMinimapTGAFile(const CWorldMap& map, const CWideString& path) { ME; if (&map != g_map) ++g_bad; Log("make ", &path); }
bool CRegionMinimap::IsValid() const { ME; return g_valid; }
void CRegionMinimap::InitialiseTexture() { ME; Log("texture", 0); }
CTexture* CRegionMinimap::GetRegionMinimapTexture() { ME; return (CTexture*)0x1234; }
void CRegionMinimap::ReleaseSurface() { ME; Log("release", 0); }
class CMainGameComponent { protected: static CMainGameComponent* PMainGameComponent; public: static void Set(void* p) { PMainGameComponent = (CMainGameComponent*)p; } };
CMainGameComponent* CMainGameComponent::PMainGameComponent = 0;
struct World { virtual void a() {} virtual void b() {} virtual void c() {} virtual void d() {} virtual void e() {} virtual void f() {} virtual void g() {} virtual void h() {} virtual void i() {} virtual void j() {} virtual void k() {} virtual void l() {} virtual void m() {}
    virtual const void* Map() const { return g_map; } virtual const void* Other() const { return 0; } };
static bool Try(const CCharString& level, bool artDir, bool progDir, int art, int prog, int world, bool again, bool valid, const char* log)
{
    g_artDir = artDir; g_progDir = progDir; g_art = art != 0; g_artTime = art; g_prog = prog != 0; g_progTime = prog; g_worldTime = world; g_valid = valid; g_log[0] = 0; g_display[0x50 / 4] = 7;
    int strings = g_strings; ((CMiniMapDisplay*)g_display)->InitialiseMiniMapFileLoading_Region(*(const CRegion*)g_region, level, again);
    return strcmp(g_log, log) == 0 && g_strings == strings && g_display[0x50 / 4] == (valid ? 0x1234u : 7u);
}
#define CHECK(x) if (!(x)) { printf("00829d90_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long region[12], component[16]; World world; CCharString name("Oakvale"), level("Albion"); memset(region, 0, sizeof region); memset(component, 0, sizeof component);
    region[6] = (unsigned long)name.Text; g_region = region; component[9] = (unsigned long)&world; CMainGameComponent::Set(component);
#define DONE "texture;release;"
    CHECK(Try(level, false, false, 0, 0, 5, false, false, "init;dir art/;dir prog/;size;"))
    CHECK(Try(level, true, false, 0, 0, 5, true, true, "init;dir prog/;size;make prog/Oakvale.tga;" DONE))
    CHECK(Try(level, false, true, 5, 3, 5, true, true, "init;dir art/;size;load art/Oakvale.tga;" DONE))
    CHECK(Try(level, true, true, 4, 3, 5, true, true, "init;size;make prog/Oakvale.tga;" DONE))
    CHECK(Try(level, true, true, 4, 3, 5, false, true, "init;size;load art/Oakvale.tga;" DONE))
    CHECK(Try(level, true, true, 0, 5, 5, true, false, "init;size;load prog/Oakvale.tga;"))
    CHECK(Try(level, true, true, 0, 4, 5, true, true, "init;size;make prog/Oakvale.tga;" DONE))
    CHECK(Try(level, true, true, 0, 4, 5, false, true, "init;size;load prog/Oakvale.tga;" DONE))
    CHECK(g_bad == 0)
    printf("00829d90_TEST PASS\n");
    return 0;
}
