"""mktests.py : the tests of the eight script rows (on the row's own object; what the unit calls is given at the link)"""
import os,sys,glob,struct
W=os.environ['W'].rstrip('/')+'/'; K=os.path.dirname(os.path.abspath(__file__))
def undef(p):
    d=open(p,'rb').read(); so,n=struct.unpack_from('<II',d,8); st=so+18*n; i=0; r=[]
    while i<n:
        b=d[so+18*i:so+18*i+8]; v,s,t,c,na=struct.unpack_from('<IhHBB',d,so+18*i+8)
        if s==0 and c==2 and v==0: r.append(d[st+struct.unpack_from('<I',b,4)[0]:].split(b'\0',1)[0].decode() if b[:4]==b'\0'*4 else b.rstrip(b'\0').decode())
        i+=1+na
    return r
# members in the order of the class: kind, offset, count; kinds: string, thing, timer, rounds / things / strings / floats (vectors)
C=[('CQ_ArenaScript','cf','00cfa660','00cfac40',0x11C,[('string',0x48,20),('rounds',0x98,1),('thing',0xC0,1),('timer',0x100,1),('thing',0x108,1)]),
('CQ_HangingTreeGoodScript','d7','00d6ef20','00d782e0',0xDC,[('thing',0x68,1),('thing',0x74,1),('thing',0x80,1),('thing',0x8C,1),('string',0x98,1),('string',0x9C,1),('things',0xA0,1),('things',0xAC,1),('strings',0xB8,1),('strings',0xC4,1),('floats',0xD0,1)]),
('CV_FisticuffsClubScript','e8','00e81f60','00e8b750',0xC8,[('timer',0x5C,1),('timer',0x60,1),('thing',0x64,1),('thing',0x70,1),('thing',0x9C,1),('string',0xB4,5)]),
('CV_SwordInTheStoneScript','ed','00ed4aa0','00ed7640',0x80,[('thing',0x64,1),('thing',0x70,1),('timer',0x7C,1)])]
GIVEN={'??0CCharString@@QAE@XZ':'@MakeString@4','??1CCharString@@QAE@XZ':'@EndString@4','??0CBaseClass@@QAE@XZ':'@MakeBase@4','??1CBaseClass@@UAE@XZ':'@EndBase@4','??0CScriptBase@@QAE@XZ':'@MakeScript@4','??1CScriptBase@@UAE@XZ':'@EndScript@4','?pDSTGame@@3PAVCGameScriptInterfaceBase@@A':'_g_game'}
LIB=('__fltused','_free','_malloc','??3@YAXPAX@Z','??2@YAPAXI@Z','_memset','_memcpy','_memmove','__except_list','___CxxFrameHandler')
COMMON=r'''#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %%d: %%s\n", __LINE__, #c); } } while (0)
static char g_log[4096]; static void LogF(const char* format, ...) { va_list v; va_start(v, format); vsprintf(g_log + strlen(g_log), format, v); va_end(v); strcat(g_log, " "); }
static void Expect(const char* want, int line) { if (strcmp(g_log, want)) { ++g_fails; printf("line %%d: ran      %%s\n   expected %%s\n", line, g_log, want); } g_log[0] = 0; }
static void FillStack(int fill) { char area[0x400]; memset(area, fill, sizeof area); }                     // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                // what only other functions of the unit use
%(unused)s
// the class: what stands where
enum EKind { STRING, THING, TIMER, ROUNDS, THINGS, STRINGS, FLOATS }; struct SMember { EKind Kind; int Offset, Count; };
static const SMember kMembers[] = { %(members)s }; static const int kCount = sizeof kMembers / sizeof kMembers[0], kSize = %(size)#x;
static char g_self[0x140], g_old[0x140]; static int Where(const void* p) { return (int)((const char*)p - g_self); }
extern "C" { void* g_game; } static void* g_slots[918]; static void* g_object; static long g_timers;
static long __fastcall Wrong(void*) { CHECK(!"slot"); exit(1); return 0; }
static long __fastcall Register(void* game) { CHECK(game == &g_object); LogF("register%%d", ++g_timers); return 100 + g_timers; }
static void __fastcall Deregister(void* game, void*, long timer) { CHECK(game == &g_object); LogF("timer%%d", timer); }
static void Start(int fill) { for (int i = 0; i < 918; ++i) g_slots[i] = (void*)Wrong; g_slots[87] = (void*)Register; g_slots[88] = (void*)Deregister; g_object = g_slots; g_game = &g_object; g_timers = 0; memset(g_self, fill, sizeof g_self); g_log[0] = 0; }
extern "C" void* __fastcall MakeString(long* self) { LogF("string+%%x", Where(self)); *self = 0x5500 + Where(self); return self; }
extern "C" void __fastcall EndString(const long* self) { LogF("string%%d", *self); }
extern "C" void* __fastcall MakeBase(void* self) { LogF("base+%%x", Where(self)); return self; }
extern "C" void __fastcall EndBase(const void* self) { LogF("base%%x", Where(self)); }
extern "C" void* __fastcall MakeScript(void* self) { CHECK(self == g_self); LogF("script+"); return self; }
extern "C" void __fastcall EndScript(void* self) { CHECK(self == g_self); LogF("script"); }
%(given)s
'''
CTOR=r'''extern "C" void* __fastcall Function(void* self, void*, void* data, void* game);
#pragma comment(linker, "/alternatename:@Function@16=%(sym)s")
int main()
{
    static const int fills[3] = { 0x5A, 0xFF, 0x00 }; int data, game;
    for (int k = 0; k < 6; ++k) {
        void *d = k < 3 ? &data : 0, *g = &game; int fill = fills[k %% 3]; Start(fill); g_timers = k; memcpy(g_old, g_self, sizeof g_old); char want[2048] = "script+ "; long timer = k;
        CHECK((FillStack(fill ^ 0x33), Function)(g_self, 0, d, g) == g_self); void** table = At<void**>(g_self, 0); At<void*>(g_old, 0) = table; At<void*>(g_old, 0x40) = g; At<void*>(g_old, 0x44) = d;
        for (int m = 0; m < kCount; ++m) { const SMember& M = kMembers[m]; char* w = want + strlen(want);
            switch (M.Kind) {
            case STRING: for (int i = 0; i < M.Count; ++i) { sprintf(want + strlen(want), "string+%%x ", M.Offset + 4 * i); At<long>(g_old, M.Offset + 4 * i) = 0x5500 + M.Offset + 4 * i; } break;
            case THING: sprintf(w, "base+%%x ", M.Offset); CHECK(At<void*>(g_self, M.Offset) != table); At<long>(g_old, M.Offset) = At<long>(g_self, M.Offset); At<long>(g_old, M.Offset + 4) = At<long>(g_old, M.Offset + 8) = 0; break;
            case TIMER: sprintf(w, "register%%d ", ++timer); At<long>(g_old, M.Offset) = 100 + timer; break;
            default: memset(g_old + M.Offset, 0, 12); } }
        Expect(want, __LINE__); for (int b = 0; b < (int)sizeof g_self; ++b) if (g_self[b] != g_old[b]) { ++g_fails; printf("line %%d: byte +%%x\n", __LINE__, b); break; }   // everything else stays as it was
        // the class table is this class's own: slot 0 destroys the object and gives it back, flag 1 clear
        g_log[0] = 0; CHECK(((void* (__fastcall*)(void*, void*, unsigned int))table[0])(g_self, 0, 0) == g_self); const char* end = strstr(g_log, "script "); CHECK(end && !end[7]); g_log[0] = 0;
    }
    printf(g_fails ? "%(row)s_TEST FAIL\n" : "%(row)s_TEST PASS\n");
    return g_fails ? 1 : 0;
}
'''
DTOR=r'''extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=%(sym)s")
struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Data; };                     // the count block of a counted pointer
static int g_gone; static Block* g_deleted; void __cdecl operator delete(void* memory) { g_deleted = (Block*)memory; ++g_gone; LogF("delete"); }
static void __fastcall DestroyData(void* data) { LogF("destroy%%d", *(int*)data); }
static void __fastcall EndElement(long* self, void*, unsigned int flags) { CHECK(flags == 0); LogF("element%%d", self[1]); }
static void* g_elementTable[1] = { (void*)EndElement };
static int g_frees, g_nulls; static bool g_counting; void __cdecl free(void* memory) { if (!g_counting) return; if (memory) { ++g_frees; LogF("free%%d", ((long*)memory)[-1]); } else ++g_nulls; }   // notes what is given back and keeps it
static int Stride(EKind k) { return k == ROUNDS ? 0x38 : k == THINGS ? 12 : 4; }
int main()
{
    static Block blocks[8]; static int data[8] = { 20, 21, 22, 23, 24, 25, 26, 27 };
    for (int k = 0; k < 108; ++k) {
        int m, i, blocksAt[8], things = 0, vectors = 0, expected = 0, lengths[8]; Start(0x5A); g_gone = g_frees = g_nulls = 0;
        for (m = 0; m < kCount; ++m) { const SMember& M = kMembers[m];
            switch (M.Kind) {
            case STRING: for (i = 0; i < M.Count; ++i) At<long>(g_self, M.Offset + 4 * i) = M.Offset + i; break;
            case TIMER: At<long>(g_self, M.Offset) = 1000 + M.Offset; break;
            case THING: { int users = (k + things) %% 3; Block& b = blocks[things]; b.Count = users; b.Destroy = DestroyData; b.Data = &data[things]; At<void*>(g_self, M.Offset + 4) = &data[things]; At<Block*>(g_self, M.Offset + 8) = users ? &b : 0; blocksAt[things++] = m; break; }
            default: { int n = (vectors == 0 ? k : vectors == 1 ? k / 4 : vectors == 2 ? k / 16 : k / 7 + vectors) %% 4 - 1; lengths[vectors++] = n; int s = Stride(M.Kind); char* p = 0;      // -1: no block
                if (n >= 0) { long* block = (long*)calloc(1, 4 + s * 4); block[0] = M.Offset; p = (char*)(block + 1);
                    for (i = 0; i < n; ++i) { long* e = (long*)(p + s * i); if (M.Kind == ROUNDS || M.Kind == THINGS) { e[0] = (long)g_elementTable; e[1] = 10 * M.Offset + i; } else e[0] = 10 * M.Offset + i; } }
                At<char*>(g_self, M.Offset) = p; At<char*>(g_self, M.Offset + 4) = n > 0 ? p + s * n : p; At<char*>(g_self, M.Offset + 8) = p ? p + s * 3 : 0; } } }
        memcpy(g_old, g_self, sizeof g_old); char want[4096]; want[0] = 0; int t = things, v = vectors, gone = 0, last = -1;
        for (m = kCount - 1; m >= 0; --m) { const SMember& M = kMembers[m];
            switch (M.Kind) {
            case STRING: for (i = M.Count - 1; i >= 0; --i) sprintf(want + strlen(want), "string%%d ", M.Offset + i); break;
            case TIMER: sprintf(want + strlen(want), "timer%%d ", 1000 + M.Offset); break;
            case THING: { --t; int users = (k + t) %% 3; if (users == 1) { sprintf(want + strlen(want), "destroy%%d delete ", data[t]); ++gone; last = t; } sprintf(want + strlen(want), "base%%x ", M.Offset); At<long>(g_old, M.Offset + 4) = At<long>(g_old, M.Offset + 8) = 0; break; }
            default: { int n = lengths[--v]; if (M.Kind != FLOATS) for (i = 0; i < n; ++i) sprintf(want + strlen(want), "%%s%%d ", M.Kind == STRINGS ? "string" : "element", 10 * M.Offset + i); if (n >= 0) { sprintf(want + strlen(want), "free%%d ", M.Offset); ++expected; } } } }
        strcat(want, "script "); g_counting = true; (FillStack(0x33), Function)(g_self); g_counting = false; Expect(want, __LINE__);
        CHECK(g_frees == expected && g_nulls == 0 && g_gone == gone && (last < 0 || g_deleted == &blocks[last]));
        for (i = 0; i < things; ++i) { int users = (k + i) %% 3, o = kMembers[blocksAt[i]].Offset; CHECK(blocks[i].Count == (unsigned long)(users ? users - 1 : 0)); CHECK(At<long>(g_self, o) != 0x5A5A5A5A); At<long>(g_old, o) = At<long>(g_self, o); }   // the table of CScriptThing is set again
        for (i = 0; i < (int)sizeof g_self; ++i) if (g_self[i] != g_old[i]) { ++g_fails; printf("line %%d: byte +%%x\n", __LINE__, i); break; }                          // nothing else is written, no table of the class either
        if (g_fails > 5) break;
    }
    printf(g_fails ? "%(row)s_TEST FAIL\n" : "%(row)s_TEST PASS\n");
    return g_fails ? 1 : 0;
}
'''
def name(a): return glob.glob(W+'rebuild/tests/%s/%s/*_%s_test.cpp'%(a[:2],a[2:4],a))[0][len(W):]
for n,f,c,d,size,M in C:
    U=[u for u in undef(K+'/t1/'+f+'.obj') if u not in LIB]; un=[u for u in U if u not in GIVEN]; un=[u for u in un if not u.startswith('??_E')]
    v=dict(unused='\n'.join('#pragma comment(linker, "/alternatename:%s=_Unused")'%u for u in un),given='\n'.join('#pragma comment(linker, "/alternatename:%s=%s")'%(u,GIVEN[u]) for u in GIVEN),members=', '.join('{ %s, %#x, %d }'%(k.upper(),o,q) for k,o,q in M),size=size)
    for row,T,kind,sym in((c,CTOR,'constructor','??0%s@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'%n),(d,DTOR,'implicit destructor','??1%s@NScript@@UAE@XZ'%n)):
        what='script base, game and data pair, then every member in the order of the class; plain members stay as they were; slot 0 of the class table destroys the object' if T is CTOR else 'every member in the reverse order of the class, then the script base;\n//   things without a count, with a shared and with a last one; vectors without a block, empty, with one and two elements; nothing else is written'
        t='// Behaviour test for 0x%s: the %s of NScript::%s, on the row\'s own object -- %s.\n'%(row.upper(),kind,n,what)+(COMMON+T)%dict(v,sym=sym,row=row); q=K+'/st/'+name(row); os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',newline='\n').write(t)
