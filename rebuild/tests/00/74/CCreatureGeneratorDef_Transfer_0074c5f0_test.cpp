// Behaviour test of 0x0074C5F0, CCreatureGeneratorDef::Transfer, run on the row's own object.
// Expected from the code of Fable.exe: every member in turn: the check with an empty key, then mode 3 writes it, mode 2 reads it out of a stream whose chunks end anywhere, the modes 0, 1, 4 and 5
// leave it alone; the vector is read in mode 2 and handed to the writer in every other mode. No other byte of the object changes. The object's copies of Transfer(value), which the function has expanded, do the same one by one.
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "stlport/fable_containers.h"
class CMemoryDataInputStream; class CDataOutputStream;
typedef unsigned long D;
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
struct Member { int Offset; char Kind; };   // D definition string, L long, V vector of longs
static const Member g_members[4] = { { 0x28, 'V' }, { 0x34, 'D' }, { 0x38, 'L' }, { 0x3c, 'L' } };
static char g_def[0x48], g_context[0x30], g_log[1024], g_want[1024]; static int g_out;
static D Bits(const void* p) { D v; memcpy(&v, p, 4); return v; }
static void Say(const char* kind, D bits) { sprintf(g_log + strlen(g_log), "%s%lX ", kind, bits); }
static void Want(const char* kind, D bits) { sprintf(g_want + strlen(g_want), "%s%lX ", kind, bits); }
static D Place(void* p) { return (D)((char*)p - g_def); }
// the stream: position +4, current pointer +0xC, size +0x10, bytes left of the chunk +0x14
static char g_bytes[256], g_stream[0x1C]; static int g_chunk, g_refills;
static void Take(char* to, int n) { long& position = At<long>(g_stream, 4); memcpy(to, g_bytes + position, n); position += n; At<char*>(g_stream, 0xC) = g_bytes + position; long& left = At<long>(g_stream, 0x14); left -= n; if (left <= 0) left = g_chunk; }
extern "C" void __fastcall Overflow(char* s, D, char* to, long n) { CHECK(s == g_stream && n >= At<long>(s, 0x14)); ++g_refills; Take(to, n); }
extern "C" void __fastcall Check(void* c, D, const char* name) { CHECK(c == g_context && name[0] == 0); Say("K", 0); }
extern "C" void __fastcall WriteLong(void* out, D, long v) { CHECK(out == &g_out); Say("L", (D)v); }
extern "C" void __fastcall ReadString(void* self, D, char* s) { CHECK(s == g_stream); Take((char*)self, 4); }
template<class T> void __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream&, std::vector<T, std::allocator<T> >&);
template<> void __fastcall GFSerialiseVectorBinaryIn<long>(CMemoryDataInputStream& s, std::vector<long>& v) { CHECK((char*)&s == g_stream); Say("R", Place(&v)); }
template<class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream&, std::vector<T, std::allocator<T> >&);
template<> void __fastcall GFSerialiseVectorBinaryOut<long>(CDataOutputStream& out, std::vector<long>& v) { CHECK((void*)&out == (At<long>(g_context, 0x18) == 3 ? (void*)&g_out : 0)); Say("W", Place(&v)); }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@Check@12")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z=@ReadString@12")
extern "C" void __fastcall Function(char* self, D, void* context);
#pragma comment(linker, "/alternatename:@Function@12=?Transfer@CCreatureGeneratorDef@@UAEXAAVCPersistContext@@@Z")
extern "C" void __fastcall One_string(char* context, D, void* value);
#pragma comment(linker, "/alternatename:@One_string@12=??$Transfer@VCDefString@@@CPersistContext@@QAEXAAVCDefString@@@Z")
extern "C" void __fastcall One_long(char* context, D, void* value);
#pragma comment(linker, "/alternatename:@One_long@12=??$Transfer@J@CPersistContext@@QAEXAAJ@Z")
extern "C" void __fastcall One_vector(char* context, D, void* value);
#pragma comment(linker, "/alternatename:@One_vector@12=??$TransferVector@J@CPersistContext@@QAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z")
static void (__fastcall* One(char kind))(char*, D, void*) { switch (kind) { case 'D': return One_string; case 'L': return One_long; case 'V': return One_vector; } return 0; }
static void Run(void (__fastcall* function)(char*, D, void*), char* object, void* argument)
{
    char* level = (char*)_alloca(16); function(object, 0, argument); CHECK(level - (char*)_alloca(16) == 16);   // the function takes its argument off the stack
}
static char g_result[sizeof g_def]; static int g_taken;
static void Start(int mode, int chunk)
{
    int i; for (i = 0; i < (int)sizeof g_def; ++i) g_def[i] = (char)Random(256); for (i = 0; i < 256; ++i) g_bytes[i] = (char)(Random(3) ? Random(256) : 0);
    memset(g_context, 0x5B, sizeof g_context); At<long>(g_context, 0x18) = mode; At<void*>(g_context, 0x24) = mode == 2 ? g_stream : 0; At<void*>(g_context, 0x28) = mode == 3 ? &g_out : 0;
    memset(g_stream, 0, sizeof g_stream); g_chunk = chunk; At<char*>(g_stream, 0xC) = g_bytes; At<long>(g_stream, 0x10) = sizeof g_bytes; At<long>(g_stream, 0x14) = chunk; g_log[0] = g_want[0] = 0; g_taken = g_refills = 0;
    for (i = 0; i < 4; ++i) { char kind = g_members[i].Kind; if (kind == 'B') g_def[g_members[i].Offset] &= 1; }
    memcpy(g_result, g_def, sizeof g_def);
}
// what one member has to do: the calls and the new value
static void Expect(const Member& m, int mode)
{
    char* now = g_result + m.Offset; Want("K", 0);
    if (m.Kind == 'V') { Want(mode == 2 ? "R" : "W", m.Offset); return; }
    if (mode == 3) { if (m.Kind == 'B') Want("B", (unsigned char)*now); else Want(m.Kind == 'F' ? "F" : "L", Bits(now)); }
    if (mode != 2) return;
    if (m.Kind == 'B') *now = g_bytes[g_taken++] != 0; else { memcpy(now, g_bytes + g_taken, 4); g_taken += 4; }
}
static void Compare() { CHECK(!strcmp(g_log, g_want)); CHECK(!memcmp(g_def, g_result, sizeof g_def)); CHECK(At<long>(g_stream, 4) == g_taken); }
int main()
{
    int refills = 0;
    for (int round = 0; round < 40; ++round) for (int mode = 0; mode < 6; ++mode) for (int chunk = 0; chunk < 60; chunk += chunk < 9 ? 1 : 17) {
        int i; Start(mode, chunk); for (i = 0; i < 4; ++i) Expect(g_members[i], mode); Run(Function, g_def, g_context); Compare(); refills += g_refills;
        for (i = 0; i < 4; ++i) { Start(mode, chunk); Expect(g_members[i], mode); Run(One(g_members[i].Kind), g_context, g_def + g_members[i].Offset); Compare(); }
    }
    CHECK(refills > 0); printf(g_fails ? "FAIL\n" : "0074c5f0_TEST PASS\n"); return g_fails ? 1 : 0;
}
