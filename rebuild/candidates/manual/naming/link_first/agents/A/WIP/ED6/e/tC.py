"""tC.py : tests of part 06C on the row's own object. Writes w/06C/rebuild/tests/.."""
import sys,os,struct; sys.path.insert(0,'.')
from base import *
def undefined(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; i=0; u=[]
    while i<ns:
        o=ps+18*i; nm=b[o:o+8]; nm=nm.rstrip(b'\0') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0]
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if s==0 and c==2: u.append(nm.decode('latin1'))
        i+=1+a
    return u
OWN={'?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z':'@SetPredicate@12','?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ':'@IsTerminating@4',
 '??0CBaseObject@@IAE@XZ':'@BaseObjectCtor@4','??1CBaseObject@@MAE@XZ':'@BaseObjectDtor@4','?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ':'@IsValid@4',
 '?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ':'@Release@4','??1CBaseClass@@UAE@XZ':'@BaseClassDtor@4'}
u=undefined('w/06C/on/obj/00d408b0.obj'); assert not set(OWN)-set(u),set(OWN)-set(u)
L=['#pragma comment(linker, "/alternatename:%s=%s")'%(s,OWN.get(s,'@NotCalled@4')) for s in sorted(u) if s!='??3@YAXPAX@Z']
T='''// Behaviour test for 0x00D408B0 NScript::CQ_GuildTrainingScript::CSpeedFriend::Main(): links the row's object. Its callees are defined here and write a log:
//   P SetPredicate (the predicate holds a counted copy of Me), F NewScriptFrame, t / T IsActiveThreadTerminating false / true, C resource constructed, V IsValid, R Release,
//   s / S StartScriptingEntity(Me, resource, 4) false / true, H SetIsPushableByHero(copy of Me, false), D resource destroyed.
// Main runs once for every place where the thread can end; the counted copies are released again each time.
#include <stdio.h>
#include <string.h>
%s
struct Block { long refs; void (__fastcall* destroy)(void*); void* object; };
struct Thing { void* vft; void* imp; Block* info; };
struct Game { void** vft; };
struct Script { void* vft; Game* game; Thing me; };
extern "C" void __fastcall MainRow(Script* self);
#pragma comment(linker, "/alternatename:@MainRow@4=?Main@CSpeedFriend@CQ_GuildTrainingScript@NScript@@EAEXXZ")

static char g_log[256]; static int g_n, g_bad, g_asks, g_endAt, g_tries, g_startAt; static bool g_valid;
static Script g_script; static Block g_block; static void* g_thingTable; static void* g_resource;
static void Note(char c) { if (g_n < 255) { g_log[g_n++] = c; g_log[g_n] = 0; } }
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %%d: %%s\\n", __LINE__, #x); } } while (0)
static bool IsCopy(const Thing& t, long refs) { return t.vft != g_script.me.vft && t.imp == g_script.me.imp && t.info == &g_block && g_block.refs == refs; }
extern "C" {
void __fastcall SetPredicate(Script* self, int, void** predicate)
{ Note('P'); WANT(self == &g_script); const Thing& t = *(Thing*)(predicate + 1); WANT(predicate[0] != 0 && predicate[0] != t.vft); WANT(IsCopy(t, 2)); g_thingTable = t.vft; }
bool __fastcall IsTerminating(Script* self) { WANT(self == &g_script); bool end = ++g_asks >= g_endAt; Note(end ? 'T' : 't'); return end; }
void __fastcall BaseObjectCtor(void* self) { Note('C'); g_resource = self; memset((char*)self + 4, 0xCC, 12); }
void __fastcall BaseObjectDtor(void* self) { Note('D'); WANT(self == g_resource); }
void __fastcall BaseClassDtor(void*) { }
bool __fastcall IsValid(void** self) { Note('V'); WANT(self == g_resource && self[2] == 0 && self[3] == 0); return g_valid; }
void __fastcall Release(void* self) { Note('R'); WANT(self == g_resource); }
void __fastcall NotCalled(void*) { Note('?'); ++g_bad; }
}
static void __fastcall NewFrame(Game* g) { Note('F'); WANT(g == g_script.game); }
static bool __fastcall Start(Game* g, int, Thing* me, void* resource, int priority)
{ bool ok = ++g_tries >= g_startAt; Note(ok ? 'S' : 's'); WANT(g == g_script.game && me == &g_script.me && resource == g_resource && priority == 4); return ok; }
static void __fastcall SetPushable(Game* g, int, Thing copy, int on)
{ Note('H'); WANT(g == g_script.game && (on & 0xff) == 0); WANT(IsCopy(copy, 2) && copy.vft == g_thingTable); --copy.info->refs; }
static void __fastcall NotASlot(void*) { Note('?'); ++g_bad; }
static void __fastcall Never(void*) { Note('!'); ++g_bad; }

static bool Run(bool valid, int startAt, int endAt, const char* want)
{
    static void* table[0xd40 / 4]; for (int i = 0; i < 0xd40 / 4; ++i) table[i] = (void*)NotASlot;
    table[0x1c / 4] = (void*)NewFrame; table[0x20 / 4] = (void*)Start; table[0xd30 / 4] = (void*)SetPushable;
    static Game game; game.vft = table; static int imp;
    g_script.vft = 0; g_script.game = &game; g_script.me.vft = &imp; g_script.me.imp = &imp; g_script.me.info = &g_block;
    g_block.refs = 1; g_block.destroy = Never; g_block.object = &imp;
    g_n = g_asks = g_tries = 0; g_log[0] = 0; g_bad = 0; g_valid = valid; g_startAt = startAt; g_endAt = endAt; g_resource = 0;
    MainRow(&g_script);
    WANT(g_block.refs == 1);
    if (strcmp(g_log, want) == 0 && !g_bad) return true;
    printf("FAIL valid %%d start %%d end %%d: %%s, wanted %%s\\n", valid, startAt, endAt, g_log, want); return false;
}

int main()
{
    bool ok = Run(false, 1, 1, "PFT");
    ok &= Run(false, 1, 2, "PFtCVSTD");
    ok &= Run(true, 1, 2, "PFtCVRSTD");
    ok &= Run(false, 1, 3, "PFtCVStHFTD");
    ok &= Run(false, 1, 5, "PFtCVStHFtFtFTD");
    ok &= Run(false, 2, 2, "PFtCVsFTD");
    ok &= Run(false, 2, 3, "PFtCVsFtSTD");
    ok &= Run(true, 3, 6, "PFtCVRsFtsFtStHFtFTD");
    if (ok) printf("00d408b0_TEST PASS\\n");
    return ok ? 0 : 1;
}
'''
p='rebuild/tests/'+ent['00d408b0']['TestSource']; x=T%'\n'.join(L); assert max(len(l) for l in x.split('\n'))<900
os.makedirs(os.path.dirname('w/06C/'+p),exist_ok=True); open('w/06C/'+p,'w',newline='').write(x); print(ent['00d408b0']['PassPattern'],len(L))
