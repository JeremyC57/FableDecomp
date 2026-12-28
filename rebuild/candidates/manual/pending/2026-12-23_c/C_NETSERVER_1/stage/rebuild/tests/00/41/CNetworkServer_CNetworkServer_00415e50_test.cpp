// Behaviour test for CNetworkServer::CNetworkServer 0x00415E50, linked with the row's object: the base constructor runs once on the object, before the class table is stored; the
// constructor returns the object and writes nothing else. The table's two slots are the deleting destructor of the object (base destructor, then the free) and CInitBaseClass::Validate.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SServer { const void* const* table; unsigned char valid; unsigned char rest[3]; };   // CNetworkServer, 8 bytes
static int g_faults = 0, g_makes = 0, g_drops = 0, g_frees = 0, g_validates = 0;
static SServer g_objects[3]; static SServer* const g_server = g_objects + 1;
static const void* const g_baseTable[2] = { 0, 0 };

extern "C" SServer* __fastcall MakeBase(SServer* self)                                       // CInitBaseClass::CInitBaseClass
{
    if (self != g_server || self->table != 0) ++g_faults;
    ++g_makes; self->table = g_baseTable; self->valid = 0x5a; return self;
}
extern "C" void __fastcall DropBase(SServer* self) { if (self != g_server || g_frees) ++g_faults; ++g_drops; }          // CInitBaseClass::~CInitBaseClass
extern "C" void __fastcall ValidateBase(const SServer* self) { if (self != g_server) ++g_faults; ++g_validates; }   // CInitBaseClass::Validate
void* __cdecl operator new(size_t size) { return malloc(size); }
void __cdecl operator delete(void* p) { if (p != g_server) { ++g_faults; return; } ++g_frees; }
#pragma comment(linker, "/alternatename:??0CInitBaseClass@@QAE@XZ=@MakeBase@4")
#pragma comment(linker, "/alternatename:??1CInitBaseClass@@UAE@XZ=@DropBase@4")
#pragma comment(linker, "/alternatename:?Validate@CInitBaseClass@@UBEXXZ=@ValidateBase@4")
extern "C" SServer* __fastcall Construct(SServer* self);
#pragma comment(linker, "/alternatename:@Construct@4=??0CNetworkServer@@QAE@XZ")
typedef void* (__fastcall *Destroy)(const SServer* self, int, unsigned int flags);
typedef void (__fastcall *Check)(const SServer* self);

static int Fail(const char* what, int value) { printf("FAIL %s %d\n", what, value); return 1; }

int main()
{
    if (sizeof(SServer) != 8) return Fail("size", sizeof(SServer));
    memset(g_objects, 0, sizeof g_objects);
    if (Construct(g_server) != g_server) return Fail("returned object", 0);
    if (g_faults || g_makes != 1 || g_drops || g_frees || g_validates) return Fail("calls of the constructor", g_makes);
    if (!g_server->table || g_server->table == g_baseTable || g_server->valid != 0x5a) return Fail("class table", g_server->valid);
    const SServer clean = { 0, 0, { 0, 0, 0 } };
    if (memcmp(g_objects, &clean, sizeof clean) || memcmp(g_objects + 2, &clean, sizeof clean) || g_server->rest[0] || g_server->rest[1] || g_server->rest[2]) return Fail("write outside", 0);

    ((Check)g_server->table[1])(g_server);
    if (g_faults || g_validates != 1 || g_drops || g_frees) return Fail("slot 1", g_validates);
    if (((Destroy)g_server->table[0])(g_server, 0, 0) != g_server || g_faults || g_drops != 1 || g_frees) return Fail("slot 0 without the free", g_drops);
    if (((Destroy)g_server->table[0])(g_server, 0, 1) != g_server || g_faults || g_drops != 2 || g_frees != 1) return Fail("slot 0 with the free", g_frees);
    printf("00415e50_TEST PASS\n");
    return 0;
}
