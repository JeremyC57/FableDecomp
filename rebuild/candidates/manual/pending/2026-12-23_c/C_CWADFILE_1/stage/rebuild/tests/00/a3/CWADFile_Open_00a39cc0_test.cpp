// Behaviour test for 0x00A39CC0: CWADFile::InternalOpen(const CWideString&, FileAccessType, unsigned long) -- finds the entry by the checksum of its name
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_PRIMITIVE_STAT_NAMES
#define FABLE_RETAIL_CBANKFILE_PEEKENTRYUPDATEDATA
#define FABLE_RETAIL_CBANKFILE_GETALIGNMENT_DECL
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CBANKFILE_READENTRYDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYSYMBOL
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_READINFO
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CWADFILE
#define FABLE_RETAIL_CWADFILE_COMPLETE
#include "fable_string.h"
#include "engine/CWADBank.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CFileInformation.h"
#include "engine/CWADFile.h"
#include "engine/CDateAndTime.h"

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
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
struct Text { const char* data; unsigned long length; }; static Text g_text; static const void* g_string; static const char* g_expected; static unsigned long g_offset, g_size;
enum { SLOT_PATH = 11, SLOT_INFORMATION = 15 };                                // places in the class table 0x0129CF8C
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString& other) { *(void**)this = *(void* const*)&other; }
CDateAndTime::CDateAndTime() { strcat(g_log, "Time "); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
unsigned long __fastcall CCRC::Calc(unsigned long seed, const void* text, unsigned long length) { CHECK(seed == 0 && length == strlen(g_expected) && memcmp(text, g_expected, length + 1) == 0); strcat(g_log, "Calc "); return 0xC0FFEE; }
unsigned long CBankFile::FindIndexBySymbolCRC(unsigned long crc) const { CHECK((void*)this == g_blob && crc == 0xC0FFEE); strcat(g_log, "Find "); return 4711; }
long CAFile::GetAlignment() const { Log("CAFile::GetAlignment", this); return 0; }
unsigned long CBankFile::GetAlignment() const { CHECK((void*)this == g_blob); strcat(g_log, "Alignment "); return 0x2222; }
unsigned long CBankFile::GetEntryDataSize(unsigned long index) const { CHECK((void*)this == g_blob && index == 4711); strcat(g_log, "Size "); return 0x1111; }
CCharString CBankFile::GetEntrySymbol(unsigned long index) const { CHECK((void*)this == g_blob && index == 4711); strcat(g_log, "Symbol "); void* text = &g_text; return *(const CCharString*)&text; }
CFileInformation CAFile::GetFileInformation() { Log("CAFile::GetFileInformation", this); return *(const CFileInformation*)g_blob; }
bool CAFile::IsIOFinished() const { Log("CAFile::IsIOFinished", this); return false; }
const char CCharString::NullChar = 0;
void CBankFile::ReadEntryData(unsigned long index, unsigned long offset, void* buffer, unsigned long size) { CHECK((void*)this == g_blob && index == 4711 && buffer == g_blob + 0x80); g_offset = offset; g_size = size; strcat(g_log, "Read "); }
void CBankFileEntryUpdateData::ReadInfo(unsigned long offset, void* buffer, unsigned long size) const { CHECK((void*)this == g_blob + 0x100 && offset == 0 && size == 88); for (int i = 0; i < 22; ++i) ((long*)buffer)[i] = 100 + i; strcat(g_log, "ReadInfo "); }
CCharString CWideString::ToCharString() const { CHECK((void*)this == g_blob + 8); strcat(g_log, "ToCharString "); return *(const CCharString*)&g_string; }
CWideString::CWideString(const CWideString& other) { *(void**)this = *(void* const*)&other; }
CWideString CCharString::ToWideString() const { CHECK(*(void**)this == &g_text); strcat(g_log, "ToWideString "); void* wide = g_blob + 0x20; return *(const CWideString*)&wide; }

static void Name(int text) { g_text.data = "level.wad"; g_text.length = 9; g_string = text ? &g_text : 0; g_expected = text ? "level.wad" : ""; }
static void Test()
{
    CHECK(sizeof(CWADFile) == 0x10); CWADBank& bank = *(CWADBank*)g_blob; const CWideString& name = *(const CWideString*)(g_blob + 8);
    char* memory = Memory(0xAB); new (memory) CWADFile(bank); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 ");      // 0x00A39B40
    CHECK(At<void*>(memory, 4) == g_blob && At<int>(memory, 8) == 0 && At<int>(memory, 0xC) == 0 && At<int>(memory, 0x10) == (int)0xABABABAB); void** table = *(void***)memory; CAFile* file = (CAFile*)memory;   // from here on through the class table
    CHECK(!file->IsOpen()); At<int>(memory, 8) = 1; CHECK(file->IsOpen()); At<int>(memory, 8) = (int)0x80000000; CHECK(file->IsOpen()); EXPECT("");   // 0x00A39DE0
    for (int text = 0; text < 2; ++text) {                                        // 0x00A39DC0 and 0x00A39CC0
        Name(text); At<int>(memory, 0xC) = 99; file->Open(name, (FileAccessType)1, 2); EXPECT("ToCharString Calc Find CCharString::~CCharString- "); CHECK(At<int>(memory, 8) == 4711 && At<int>(memory, 0xC) == 0 && At<void*>(memory, 4) == g_blob);
    }
    file->SetPosition(50); file->SetPosition(1234); CHECK(At<int>(memory, 0xC) == 1234 && file->GetPosition() == 1234); file->MovePosition(-34); CHECK(At<int>(memory, 0xC) == 1200 && file->GetPosition() == 1200);      // 0x00A39BF0, 0x00A39C10, 0x00A39C00
    file->Read(g_blob + 0x80, 32, (CASuspendableProcess*)g_blob); EXPECT("Read "); CHECK(g_offset == 1200 && g_size == 32 && At<int>(memory, 0xC) == 1232);      // 0x00A39BB0
    char before[16]; memcpy(before, memory, 16); file->Write(g_blob, 5, 0); file->SetLength(7); CHECK(memcmp(before, memory, 16) == 0 && file->IsIOFinished()); EXPECT("");      // 0x00A39BE0, 0x00A39DD0, 0x00A39C30
    CHECK(file->GetLength() == 0x1111); EXPECT("Size "); CHECK(file->GetAlignment() == 0x2222); EXPECT("Alignment ");      // 0x00A39C20, 0x00A39C70
    char path[4]; union { void* at; void* (Any::*call)(void*); } u; u.at = table[SLOT_PATH]; CHECK((((Any*)memory)->*u.call)(path) == path); EXPECT("Symbol ToWideString CCharString::~CCharString- "); CHECK(*(void**)path == g_blob + 0x20);      // 0x00A39C40
    static CBankFileEntryUpdateData* entries[4800]; entries[4711] = (CBankFileEntryUpdateData*)(g_blob + 0x100); *(void**)(g_blob + 0x2C) = entries; long information[24]; memset(information, 0xAB, sizeof information); u.at = table[SLOT_INFORMATION];
    CHECK((((Any*)memory)->*u.call)(information) == information); EXPECT("Time Time Time ReadInfo "); for (int i = 0; i < 22; ++i) CHECK(information[i] == 100 + i); CHECK(information[22] == (long)0xABABABAB);      // 0x00A39D20
    char other[16]; memset(other, 0xCD, sizeof other); new (other) CWADFile(*(const CWADFile*)memory); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable- "); CHECK(memcmp(other, memory, 16) == 0);      // 0x00A39B70
    char* clone = (char*)file->Clone(); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable- "); CHECK(clone && clone != memory && memcmp(clone, memory, 16) == 0);      // 0x00A39C80
    file->Close(); CHECK(At<int>(memory, 8) == 0 && At<int>(memory, 0xC) == 0 && At<void*>(memory, 4) == g_blob); EXPECT("");      // 0x00A39BA0
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00A39DF0
        *(void***)memory = table; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory); if (flag) EXPECT("CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete "); else EXPECT("CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    }
    memory = Memory(0xAB); Name(1); new (memory) CWADFile(bank, name, (FileAccessType)2, 0x55); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 ToCharString Calc Find CCharString::~CCharString- ");      // 0x00A39D80
    CHECK(At<void*>(memory, 4) == g_blob && At<int>(memory, 8) == 4711 && At<int>(memory, 0xC) == 0 && *(void***)memory == table);
}

int main()
{
    Test();
    printf(g_fails ? "00a39cc0_TEST FAIL\n" : "00a39cc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
