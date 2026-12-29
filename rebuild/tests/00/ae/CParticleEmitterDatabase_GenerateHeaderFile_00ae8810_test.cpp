// Links the row object: NParticleEngine::CParticleEmitterDatabase::Save writes the name of the header file, every emitter between its marks, and saves the text to the file.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_strings, g_wrong; static const void* g_live[40];                 // the strings that live, by their address
static void Born(const void* p) { ++g_strings; for (int i = 0; i < 40; ++i) if (!g_live[i]) { g_live[i] = p; return; } ++g_wrong; }
static void Dies(const void* p) { --g_strings; for (int i = 0; i < 40; ++i) if (g_live[i] == p) { g_live[i] = 0; return; } ++g_wrong; }
static bool Lives(const void* p) { for (int i = 0; i < 40; ++i) if (g_live[i] == p) return true; return false; }
class CAFile;
class CCharString { public: CCharString(); CCharString(const char* text, long length); CCharString(const CCharString& other); ~CCharString(); void SaveToFile(CAFile& file) const; char* Text; };
static char* Copy(const char* a, const char* b) { char* r = (char*)malloc(strlen(a) + strlen(b) + 1); strcpy(r, a); strcat(r, b); return r; }
CCharString::CCharString() : Text(Copy("", "")) { Born(this); }
CCharString::CCharString(const char* text, long length) : Text(Copy(text, length == -1 ? "" : "!")) { Born(this); }
CCharString::CCharString(const CCharString& other) : Text(Copy(other.Text, "")) { Born(this); }
CCharString::~CCharString() { Dies(this); free(Text); Text = 0; }
class CPersistContext { public: CPersistContext(CCharString& output); void WriteString(const CCharString& string); CCharString* Output; unsigned long Rest[10]; };
static CPersistContext* g_context; static CCharString* g_output; static char g_saved[400]; static void* g_file; static int g_entries, g_saves;
CPersistContext::CPersistContext(CCharString& output) : Output(&output) { memset(Rest, 0, sizeof Rest); g_context = this; g_output = &output; if (!Lives(&output)) ++g_wrong; }
void CPersistContext::WriteString(const CCharString& string)
{
    if (this != g_context || Output != g_output || !Lives(&string)) { ++g_wrong; return; }
    char* text = Copy(Output->Text, string.Text); free(Output->Text); Output->Text = text;
}
void CCharString::SaveToFile(CAFile& file) const { ++g_saves; if (this != g_output || !Lives(this)) ++g_wrong; g_file = &file; strcpy(g_saved, Text); }
class CAFile { public: static CCharString __fastcall GetRelativeFilePath(const CCharString& path, const CCharString& relative_to); };
CCharString __fastcall CAFile::GetRelativeFilePath(const CCharString& path, const CCharString& relative_to)
{
    char text[80]; sprintf(text, "%s from %s", path.Text, relative_to.Text); return CCharString(text, -1);
}
namespace NParticleEngine {
class CEmitterDatabaseSerialiseInfo;
class CParticleEmitter { public: void DatabaseSerialise(CPersistContext& context, const CEmitterDatabaseSerialiseInfo& info); int Number; };
class CParticleEmitterDatabase { protected: void Save(CAFile& file, const CEmitterDatabaseSerialiseInfo& info); };
class CLook : public CParticleEmitterDatabase { public: void Ask(CAFile& file, const CEmitterDatabaseSerialiseInfo& info) { Save(file, info); } };
void CParticleEmitter::DatabaseSerialise(CPersistContext& context, const CEmitterDatabaseSerialiseInfo& info)
{
    char text[40]; sprintf(text, "E%d %s\r\n", Number, (const char*)&info); ++g_entries; CCharString string(text, -1); context.WriteString(string);
}
}
using namespace NParticleEngine;
struct SEntry { long Handle; CParticleEmitter* Emitter; void* Info; };
#define CHECK(x) if (!(x)) { printf("00ae8810_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static unsigned long self[0x60 / 4]; static SEntry entries[3]; static CParticleEmitter emitters[3]; static char file[8]; static char info[8] = "info";
    for (int i = 0; i < 3; ++i) { emitters[i].Number = i + 1; entries[i].Handle = 10 + i; entries[i].Emitter = &emitters[i]; }
    self[0x28 / 4] = (unsigned long)entries; self[0x2c / 4] = (unsigned long)(entries + 2); self[0x30 / 4] = (unsigned long)(entries + 3);
    self[0x44 / 4] = (unsigned long)"par"; self[0x48 / 4] = (unsigned long)"header"; self[0x40 / 4] = self[0x4c / 4] = (unsigned long)"wrong";
    CLook* look = (CLook*)self;
    look->Ask(*(CAFile*)file, *(const CEmitterDatabaseSerialiseInfo*)info);
    CHECK(strcmp(g_saved, "HeaderFilename \"par from header\"\r\nBEGIN_DATABASE\r\nBEGIN_EMITTER\r\nE1 info\r\nEND_EMITTER\r\nBEGIN_EMITTER\r\nE2 info\r\nEND_EMITTER\r\nEND_DATABASE\r\n") == 0)
    CHECK(g_file == file && g_entries == 2 && g_saves == 1 && g_strings == 0 && g_wrong == 0)
    self[0x2c / 4] = self[0x28 / 4]; look->Ask(*(CAFile*)file, *(const CEmitterDatabaseSerialiseInfo*)info);                     // no emitter
    CHECK(strcmp(g_saved, "HeaderFilename \"par from header\"\r\nBEGIN_DATABASE\r\nEND_DATABASE\r\n") == 0 && g_entries == 2 && g_saves == 2 && g_strings == 0 && g_wrong == 0)
    printf("00ae8810_TEST PASS\n");
    return 0;
}
