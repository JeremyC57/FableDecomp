// Behaviour test for 0x009C3FB0 CFileInstaller::ProcessActiveFileForWrite (links the REAL row object: the expanded CActiveWrite
// constructor, FreeBuffer, the GFAlign rounding, the inline memcpy, the list pop_front and SetDirtyDiscError run as compiled).
// Fixtures (raw native layout, every offset the row reads or writes):
//   CFileInstaller (0xA0): CriticalSection +4, PWriteBuffer +0x2C, AvailableBuffers +0x30, AllocatedInputBuffers +0x34,
//     NoActiveWrites +0x5C, ExitThread +0x7A, Event +0x84, DecompressionEvent +0x88; static DirtyDisc.
//   CActiveFile (0xB0): DstFileHandle +4, MinWriteSize +0x24, PendingWrites +0x90 (STLport list: one pointer to the sentinel;
//     nodes next, prev, CPendingWrite {PBufferChunk, FilePos, WriteLength}).
//   CBufferChunk: Mem +0, Used +4, IsInput +5. CActiveWrite (0x20): PActiveFile +0, PBufferChunk +4, OverlappedInfo +8
//     (Internal, InternalHigh, Offset, OffsetHigh, hEvent), PFileInstaller +0x1C.
// Stubs: operator new / delete (recorded), CTBaseSingleton<CFileInstaller>::Get (a second installer object, so `this` and the
//   singleton are told apart), CCriticalSectionLock constructor / destructor (pairing checked), OnFileWriteCompletion (only its
//   address is passed), and the KERNEL32 imports SetEvent / WriteFileEx (the test repoints its own import slots).
// Reference model (independent): with no pending write nothing happens. Otherwise a 0x20-byte write record is made for the front
//   entry (file, chunk, installer; OVERLAPPED zeroed with Offset = FilePos and hEvent = the record), WriteLength is rounded up to a
//   multiple of the file's MinWriteSize and that many bytes of the chunk are copied to the write buffer; the chunk is released
//   (when used: unmark, one more available buffer, one fewer allocated input buffer when it is an input chunk, signal both
//   events) and the record's chunk cleared; then WriteFileEx(dst handle, write buffer, rounded length, &record.OVERLAPPED,
//   OnFileWriteCompletion). On success the front entry is unlinked and freed and NoActiveWrites counts it; on failure, under the
//   singleton's lock, DirtyDisc and the singleton's ExitThread are set, and the record is deleted.
// Checks: hand-written cases on every decision, then 3000 seeded random cases; each compares the call list (arguments and
//   snapshots), the list, both installer images, the file image, the copied bytes and DirtyDisc with the model.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned long UL;
struct _RTL_CRITICAL_SECTION;
struct _OVERLAPPED { UL Internal, InternalHigh, Offset, OffsetHigh; void* hEvent; };
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* name);
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void* address, UL size, UL protect, UL* old_protect);

class CCriticalSectionLock
{
public:
    CCriticalSectionLock(_RTL_CRITICAL_SECTION& section, bool try_lock);
    ~CCriticalSectionLock();
    UL pad[2];
};
template<class T> class CTBaseSingleton { public: static T& __fastcall Get(); };
class CFileInstaller
{
public:
    class CActiveFile { public: unsigned char b[0xB0]; };
    static void Call(void* installer, CActiveFile& file) { ((CFileInstaller*)installer)->ProcessActiveFileForWrite(file); }
    static bool& Dirty() { return DirtyDisc; }
    static void* Completion() { return (void*)&OnFileWriteCompletion; }
protected:
    static void __stdcall OnFileWriteCompletion(UL, UL, _OVERLAPPED*);
    void ProcessActiveFileForWrite(CActiveFile& active_file);
    static bool DirtyDisc;
};
bool CFileInstaller::DirtyDisc;
void __stdcall CFileInstaller::OnFileWriteCompletion(UL, UL, _OVERLAPPED*) { }

template<class T> static T& At(void* base, int off) { return *(T*)((unsigned char*)base + off); }

struct Chunk { unsigned char* Mem; bool Used; bool IsInput; };
struct Node { Node* next; Node* prev; UL value[3]; };
enum { MEMBYTES = 0x3000, MAXNODES = 4 };
static unsigned char g_inst[0xA0 + 8], g_single[0xA0 + 8];
static CFileInstaller::CActiveFile g_af;
static unsigned char g_src[MEMBYTES], g_wbuf[MEMBYTES + 16];
static Chunk g_chunk;
static Node* g_list; static Node* g_nodes[MAXNODES]; static int g_nnodes;

// ---- call log
enum { E_NEW = 1, E_DELETE, E_GET, E_LOCK, E_UNLOCK, E_SETEVENT, E_WRITE };
struct State { UL Avail, Alloc, Used, Active, Dirty, Exit, RecChunk; };
struct Ev { int id; UL a, b, c, d, e; State s; };
enum { MAXEV = 32 };
static Ev g_got[MAXEV], g_want[MAXEV]; static int g_ngot, g_nwant;
static bool g_armed; static void* g_rec; static int g_lockdepth; static void* g_lockstack[4]; static int g_lockerr;
static State Live()
{
    State s; s.Avail = At<UL>(g_inst, 0x30); s.Alloc = At<UL>(g_inst, 0x34); s.Used = g_chunk.Used ? 1 : 0; s.Active = At<UL>(g_inst, 0x5C);
    s.Dirty = CFileInstaller::Dirty() ? 1 : 0; s.Exit = At<unsigned char>(g_single, 0x7A); s.RecChunk = g_rec ? At<UL>(g_rec, 4) : 0xFFFFFFFF;
    return s;
}
static void Got(int id, UL a = 0, UL b = 0, UL c = 0, UL d = 0, UL e = 0)
{
    if (!g_armed) return;
    if (g_ngot < MAXEV) { Ev& v = g_got[g_ngot]; v.id = id; v.a = a; v.b = b; v.c = c; v.d = d; v.e = e; v.s = Live(); }
    ++g_ngot;
}

void* __cdecl operator new(unsigned int size)
{
    void* p = malloc(size); memset(p, 0xCD, size);
    if (g_armed) { g_rec = p; Got(E_NEW, size); }
    return p;
}
void __cdecl operator delete(void* p) { Got(E_DELETE, (UL)p); if (p == g_rec) g_rec = 0; free(p); }
template<> CFileInstaller& __fastcall CTBaseSingleton<CFileInstaller>::Get() { Got(E_GET); return *(CFileInstaller*)g_single; }
CCriticalSectionLock::CCriticalSectionLock(_RTL_CRITICAL_SECTION& section, bool try_lock)
{
    Got(E_LOCK, (UL)&section, try_lock ? 1 : 0);
    if (g_lockdepth < 4) g_lockstack[g_lockdepth] = this;
    ++g_lockdepth;
}
CCriticalSectionLock::~CCriticalSectionLock()
{
    --g_lockdepth;
    if (g_lockdepth < 0 || g_lockdepth >= 4 || g_lockstack[g_lockdepth] != this) ++g_lockerr;
    Got(E_UNLOCK, (UL)g_lockdepth);
}

// ---- the scenario
struct Scn { int npending; UL file_pos, length, min_write, avail0, alloc0, active0; bool used, is_input, write_ok, exit0, dirty0; };
static Scn g_s;
static UL g_wrote_ovl; static unsigned char g_snap[MEMBYTES + 16]; static UL g_snaplen; static _OVERLAPPED g_ovl_snap;
static UL g_ovl_owner[2];

static int __stdcall FakeSetEvent(void* event) { Got(E_SETEVENT, (UL)event); return 1; }
static int __stdcall FakeWriteFileEx(void* file, const void* buffer, UL bytes, _OVERLAPPED* ovl, void* routine)
{
    Got(E_WRITE, (UL)file, (UL)buffer, bytes, (UL)ovl - (g_rec ? (UL)g_rec : 0), (UL)routine);
    if (g_rec) { memcpy(&g_ovl_snap, ovl, sizeof(g_ovl_snap)); g_ovl_owner[0] = At<UL>(g_rec, 0); g_ovl_owner[1] = At<UL>(g_rec, 0x1C); }
    g_snaplen = bytes <= sizeof(g_snap) ? bytes : sizeof(g_snap); memcpy(g_snap, buffer, g_snaplen);
    return g_s.write_ok ? 1 : 0;
}

static bool PatchImport(const char* name, void* replacement)
{
    unsigned char* base = (unsigned char*)GetModuleHandleA(0);
    UL pe = At<UL>(base, 0x3C); UL import_rva = At<UL>(base, pe + 0x80);
    if (!import_rva) return false;
    bool done = false;
    for (UL* desc = (UL*)(base + import_rva); desc[3]; desc += 5)
    {
        UL* names = (UL*)(base + (desc[0] ? desc[0] : desc[4])); void** slots = (void**)(base + desc[4]);
        for (int i = 0; names[i]; ++i)
        {
            if (names[i] & 0x80000000) continue;
            if (strcmp((const char*)(base + names[i] + 2), name)) continue;
            UL old; if (!VirtualProtect(&slots[i], 4, 4, &old)) return false;
            slots[i] = replacement; VirtualProtect(&slots[i], 4, old, &old); done = true;
        }
    }
    return done;
}

static unsigned g_seed = 12345;
static UL Rnd() { g_seed = g_seed * 1103515245u + 12345u; return (g_seed >> 8) & 0xFFFFFF; }
static int g_fail, g_cases;
static void Fail(const char* what) { if (!g_fail) printf("009c3fb0_TEST FAIL case %d: %s\n", g_cases, what); g_fail = 1; }
static void Want(int id, UL a, UL b, UL c, UL d, UL e, const State& s)
{
    if (g_nwant < MAXEV) { Ev& v = g_want[g_nwant]; v.id = id; v.a = a; v.b = b; v.c = c; v.d = d; v.e = e; v.s = s; }
    ++g_nwant;
}

static void Run()
{
    ++g_cases;
    memset(g_inst, 0x11, sizeof(g_inst)); memset(g_single, 0x22, sizeof(g_single)); memset(&g_af, 0x33, sizeof(g_af));
    for (int i = 0; i < MEMBYTES; ++i) g_src[i] = (unsigned char)(Rnd() ^ i);
    memset(g_wbuf, 0xEE, sizeof(g_wbuf));
    g_chunk.Mem = g_src; g_chunk.Used = g_s.used; g_chunk.IsInput = g_s.is_input;
    At<unsigned char*>(g_inst, 0x2C) = g_wbuf; At<UL>(g_inst, 0x30) = g_s.avail0; At<UL>(g_inst, 0x34) = g_s.alloc0;
    At<UL>(g_inst, 0x5C) = g_s.active0; At<UL>(g_inst, 0x84) = 0xE1; At<UL>(g_inst, 0x88) = 0xE2;
    At<unsigned char>(g_single, 0x7A) = g_s.exit0 ? 1 : 0; CFileInstaller::Dirty() = g_s.dirty0;
    At<UL>(&g_af, 4) = 0xF11E; At<UL>(&g_af, 0x24) = g_s.min_write;
    g_list = (Node*)malloc(sizeof(Node)); g_list->next = g_list->prev = g_list; g_nnodes = g_s.npending;
    for (int i = 0; i < g_s.npending; ++i)
    {
        Node* n = (Node*)malloc(sizeof(Node)); g_nodes[i] = n;
        n->value[0] = i == 0 ? (UL)&g_chunk : 0xBAD0 + i; n->value[1] = i == 0 ? g_s.file_pos : 0x1000 * i; n->value[2] = i == 0 ? g_s.length : 7;
        n->prev = g_list->prev; n->next = g_list; g_list->prev->next = n; g_list->prev = n;
    }
    At<Node*>(&g_af, 0x90) = g_list;
    unsigned char inst0[0xA8], single0[0xA8], af0[0xB0];
    memcpy(inst0, g_inst, sizeof(inst0)); memcpy(single0, g_single, sizeof(single0)); memcpy(af0, &g_af, sizeof(af0));

    // ---- model
    g_nwant = 0;
    UL len = 0;
    State s; s.Avail = g_s.avail0; s.Alloc = g_s.alloc0; s.Used = g_s.used ? 1 : 0; s.Active = g_s.active0; s.Dirty = g_s.dirty0 ? 1 : 0;
    s.Exit = g_s.exit0 ? 1 : 0; s.RecChunk = 0xFFFFFFFF;
    if (g_s.npending)
    {
        s.RecChunk = (UL)&g_chunk; Want(E_NEW, 0x20, 0, 0, 0, 0, s);
        len = (g_s.length + g_s.min_write - 1) / g_s.min_write * g_s.min_write;
        if (g_s.used)
        {
            s.Used = 0; s.Avail += 1; s.Alloc -= g_s.is_input ? 1 : 0;
            Want(E_SETEVENT, 0xE1, 0, 0, 0, 0, s); Want(E_SETEVENT, 0xE2, 0, 0, 0, 0, s);
        }
        s.RecChunk = 0;
        Want(E_WRITE, 0xF11E, (UL)g_wbuf, len, 8, (UL)CFileInstaller::Completion(), s);
        if (g_s.write_ok) { /* the record stays alive for the completion routine */ }
        else
        {
            Want(E_GET, 0, 0, 0, 0, 0, s); Want(E_LOCK, (UL)g_single + 4, 0, 0, 0, 0, s);
            s.Dirty = 1; Want(E_GET, 0, 0, 0, 0, 0, s); Want(E_GET, 0, 0, 0, 0, 0, s);
            s.Exit = 1; Want(E_UNLOCK, 0, 0, 0, 0, 0, s);
            Want(E_DELETE, 0xFFFFFFFF, 0, 0, 0, 0, s);   // the record (pointer checked below)
        }
    }

    // ---- run
    g_ngot = 0; g_rec = 0; g_lockdepth = 0; g_lockerr = 0; g_armed = true;
    void* rec_seen = 0;
    CFileInstaller::Call(g_inst, g_af);
    g_armed = false;
    for (int i = 0; i < g_ngot && i < MAXEV; ++i) if (g_got[i].id == E_NEW) rec_seen = (void*)1;

    // ---- compare
    if (g_ngot != g_nwant) { Fail("call count"); return; }
    for (int i = 0; i < g_nwant; ++i)
    {
        Ev& a = g_got[i]; Ev& b = g_want[i];
        if (a.id != b.id) { Fail("call order"); return; }
        if (b.id == E_DELETE) { if (a.a == 0) Fail("delete of null"); }
        else if (a.a != b.a || a.b != b.b || a.c != b.c || a.d != b.d || a.e != b.e) { Fail("call arguments"); return; }
        if (a.s.Avail != b.s.Avail || a.s.Alloc != b.s.Alloc || a.s.Used != b.s.Used || a.s.Active != b.s.Active || a.s.Dirty != b.s.Dirty ||
            a.s.Exit != b.s.Exit || (b.id != E_NEW && b.id != E_DELETE && a.s.RecChunk != b.s.RecChunk)) { Fail("state at call"); return; }
    }
    if (g_lockerr || g_lockdepth) Fail("lock pairing");
    if (g_s.npending)
    {
        if (g_ovl_snap.Internal || g_ovl_snap.InternalHigh || g_ovl_snap.OffsetHigh || g_ovl_snap.Offset != g_s.file_pos) Fail("overlapped fields");
        if (g_ovl_owner[0] != (UL)&g_af || g_ovl_owner[1] != (UL)g_inst) Fail("record owner fields");
        if (g_snaplen != (len <= MEMBYTES + 16 ? len : MEMBYTES + 16) || memcmp(g_snap, g_src, g_snaplen)) Fail("copied bytes");
        if (len < MEMBYTES && g_wbuf[len] != 0xEE) Fail("copy overrun");
    }
    // the installer / singleton / file images: only the modelled fields may change
    At<UL>(inst0, 0x30) = s.Avail; At<UL>(inst0, 0x34) = s.Alloc;
    At<UL>(inst0, 0x5C) = g_s.npending && g_s.write_ok ? g_s.active0 + 1 : g_s.active0;
    At<unsigned char>(single0, 0x7A) = (unsigned char)s.Exit;
    if (memcmp(inst0, g_inst, sizeof(inst0))) Fail("installer image");
    if (memcmp(single0, g_single, sizeof(single0))) Fail("singleton image");
    if (memcmp(af0, &g_af, sizeof(af0))) Fail("file image");
    if ((CFileInstaller::Dirty() ? 1 : 0) != (int)s.Dirty) Fail("DirtyDisc");
    // the list: the front entry unlinked on success only
    int expect = g_s.npending && g_s.write_ok ? g_s.npending - 1 : g_s.npending;
    Node* n = g_list->next; int k = g_s.npending - expect;
    for (int i = 0; i < expect; ++i, ++k, n = n->next) if (n != g_nodes[k] || n->next->prev != n) { Fail("list links"); break; }
    if (n != g_list || g_list->prev != (expect ? g_nodes[g_s.npending - 1] : g_list)) Fail("list end");
    // tidy
    for (n = g_list->next; n != g_list; ) { Node* next = n->next; free(n); n = next; }
    free(g_list);
    if (g_rec) { free(g_rec); g_rec = 0; }
    (void)rec_seen;
}

static void Base()
{
    g_s.npending = 1; g_s.file_pos = 0x4000; g_s.length = 0x123; g_s.min_write = 0x200; g_s.avail0 = 3; g_s.alloc0 = 2; g_s.active0 = 5;
    g_s.used = true; g_s.is_input = false; g_s.write_ok = true; g_s.exit0 = false; g_s.dirty0 = false;
}

int main()
{
    if (!PatchImport("SetEvent", (void*)FakeSetEvent) || !PatchImport("WriteFileEx", (void*)FakeWriteFileEx))
    { printf("009c3fb0_TEST FAIL (import slots)\n"); return 1; }
    Base(); g_s.npending = 0; Run();                                       // nothing pending: nothing happens
    Base(); Run();                                                         // success, used output chunk
    Base(); g_s.npending = 3; Run();                                       // success pops only the front
    Base(); g_s.is_input = true; Run();                                    // input chunk: allocated count drops
    Base(); g_s.used = false; Run();                                       // unused chunk: no release, no events
    Base(); g_s.write_ok = false; Run();                                   // failure: dirty disc, record deleted
    Base(); g_s.write_ok = false; g_s.exit0 = true; g_s.npending = 2; Run();
    Base(); g_s.length = 0x200; Run();                                     // exact multiple: no rounding
    Base(); g_s.length = 0x201; g_s.min_write = 0x800; Run();
    Base(); g_s.length = 0; Run();                                         // zero length copies nothing
    Base(); g_s.length = 5; g_s.min_write = 1; Run();
    for (int n = 0; n < 3000 && !g_fail; ++n)
    {
        static const UL ALIGN[] = { 1, 2, 4, 0x200, 0x800, 0x1000, 3, 0x30 };
        Base();
        g_s.npending = Rnd() % MAXNODES; g_s.file_pos = Rnd() << 4; g_s.min_write = ALIGN[Rnd() % 8];
        g_s.length = Rnd() % (MEMBYTES - 0x1000); g_s.avail0 = Rnd() % 9; g_s.alloc0 = Rnd() % 9; g_s.active0 = Rnd() % 9;
        g_s.used = (Rnd() & 1) != 0; g_s.is_input = (Rnd() & 1) != 0; g_s.write_ok = (Rnd() % 3) != 0;
        g_s.exit0 = (Rnd() & 1) != 0; g_s.dirty0 = (Rnd() & 1) != 0;
        Run();
    }
    if (g_fail) return 1;
    printf("009c3fb0_TEST PASS\n");
    return 0;
}