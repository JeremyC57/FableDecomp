"""mkt.py [address...] : the object tests of C_USED_4. The members, their order, places and kinds come from the code of Fable.exe (members.py)."""
import os,re,sys,subprocess; A=sys.argv[1:]; sys.argv=['x']; import members; K=os.environ['L']+'/kit_C_USED_4/'; W=os.environ['W'].rstrip('/')+'/'
CAT=subprocess.check_output(['git','-C',W,'show','HEAD:rebuild/build_candidates.ps1'],text=True)
def info(a): i=CAT.index("Address = '%s'"%a); e=CAT[i:CAT.index('\n    }',i)]; return re.search(r"TestSource = '([^']*)'",e)[1],re.search(r"PassPattern = '([^']*)'",e)[1]
ALT=lambda a,b:'#pragma comment(linker, "/alternatename:%s=%s")\n'%(a,b)
VT='@@YIXAAVC%s@@AAV?$vector@JV?$allocator@J@std@@@std@@@Z'
STUB={'B':('WriteBool','?WriteEBOOL@CDataOutputStream@@QAEX_N@Z','extern "C" void __fastcall WriteBool(void* out, D, bool v) { CHECK(out == &g_out); Say("B", v); }\n',12),
'L':('WriteLong','?WriteSLONG@CDataOutputStream@@QAEXJ@Z','extern "C" void __fastcall WriteLong(void* out, D, long v) { CHECK(out == &g_out); Say("L", (D)v); }\n',12),
'F':('WriteFloat','?WriteFloat@CDataOutputStream@@QAEXM@Z','extern "C" void __fastcall WriteFloat(void* out, D, float v) { CHECK(out == &g_out); Say("F", Bits(&v)); }\n',12),
'D':('ReadString','?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z','extern "C" void __fastcall ReadString(void* self, D, char* s) { CHECK(s == g_stream); Take((char*)self, 4); }\n',12),
'V':('ReadVector','??$GFSerialiseVectorBinaryIn@J'+VT%'MemoryDataInputStream','template<class T> void __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream&, std::vector<T, std::allocator<T> >&);\ntemplate<> void __fastcall GFSerialiseVectorBinaryIn<long>(CMemoryDataInputStream& s, std::vector<long>& v) { CHECK((char*)&s == g_stream); Say("R", Place(&v)); }\n',8),
'W':('WriteVector','??$GFSerialiseVectorBinaryOut@J'+VT%'DataOutputStream','template<class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream&, std::vector<T, std::allocator<T> >&);\ntemplate<> void __fastcall GFSerialiseVectorBinaryOut<long>(CDataOutputStream& out, std::vector<long>& v) { CHECK((void*)&out == (At<long>(g_context, 0x18) == 3 ? (void*)&g_out : 0)); Say("W", Place(&v)); }\n',8)}
ONE={'B':('bool','??$Transfer@_N@CPersistContext@@QAEXAA_N@Z'),'L':('long','??$Transfer@J@CPersistContext@@QAEXAAJ@Z'),'F':('float','??$Transfer@M@CPersistContext@@QAEXAAM@Z'),'D':('string','??$Transfer@VCDefString@@@CPersistContext@@QAEXAAVCDefString@@@Z'),
'E':('category','??$Transfer@W4ETutorialCategory@@@CPersistContext@@QAEXAAW4ETutorialCategory@@@Z'),'V':('vector','??$TransferVector@J@CPersistContext@@QAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z')}
NAME={'006773f0':('CActionUseDef','?Transfer@CActionUseDef@@UAEXAAVCPersistContext@@@Z'),'006bc290':('CRegion','?TransferGameState@CRegion@@QAEXAAVCPersistContext@@@Z')}
for a,c in {'0074c5f0':'CCreatureGeneratorDef','0077ce00':'CHighlightItemDef','007b1f10':'CFishingDef','007b5740':'CActivateQuestDef','007b7d20':'COverheadDisplayDef','007d0070':'CShoveHaPennyRegionDef','007d0a40':'CTavernGameShoveHaPennyDef','007e81b0':'CReadableDef'}.items(): NAME[a]=(c,'?Transfer@%s@@UAEXAAVCPersistContext@@@Z'%c)
WHAT={'B':'bool','L':'long','F':'float','D':'definition string','E':'enum','V':'vector of longs'}
HEAD={False:'#include "stlport/fable_containers.h"\nclass CMemoryDataInputStream; class CDataOutputStream;\n',True:'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CPERSISTCONTEXT\n#include "stlport/fable_containers.h"\n#include "fable_string.h"\n#include "engine/CPersistContext.h"\nclass CShoveHaPennyRegionDef;\n'}
def test(a):
    M=[(o or 0x25,k) for o,k in members.table(a)]; c,fn=NAME[a]; kinds=sorted({k for _,k in M}); ta=a=='007d0a40'
    use=[k for k in 'BLFD' if k in kinds or k=='L' and set('DE')&set(kinds)]+(['V','W'] if 'V' in kinds else []); size=max(o for o,_ in M)+12
    t='''// Behaviour test of 0x%s, %s::%s, run on the row's own object.
// Expected from the code of Fable.exe: %severy member in turn: the check with an empty key, then mode 3 writes it, mode 2 reads it out of a stream whose chunks end anywhere, the modes 0, 1, 4 and 5
// leave it alone%s. No other byte of the object changes. The object's copies of Transfer(value), which the function has expanded, do the same one by one.
#include <malloc.h>
#include <stdio.h>
#include <string.h>
%stypedef unsigned long D;
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %%d: %%s\\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) %% (unsigned int)n); }
struct Member { int Offset; char Kind; };   // %s
static const Member g_members[%d] = { %s };
static char g_def[0x%x], g_context[0x30], g_log[1024], g_want[1024]; static int g_out;
static D Bits(const void* p) { D v; memcpy(&v, p, 4); return v; }
static void Say(const char* kind, D bits) { sprintf(g_log + strlen(g_log), "%%s%%lX ", kind, bits); }
static void Want(const char* kind, D bits) { sprintf(g_want + strlen(g_want), "%%s%%lX ", kind, bits); }
static D Place(void* p) { return (D)((char*)p - g_def); }
// the stream: position +4, current pointer +0xC, size +0x10, bytes left of the chunk +0x14
static char g_bytes[256], g_stream[0x1C]; static int g_chunk, g_refills;
static void Take(char* to, int n) { long& position = At<long>(g_stream, 4); memcpy(to, g_bytes + position, n); position += n; At<char*>(g_stream, 0xC) = g_bytes + position; long& left = At<long>(g_stream, 0x14); left -= n; if (left <= 0) left = g_chunk; }
extern "C" void __fastcall Overflow(char* s, D, char* to, long n) { CHECK(s == g_stream && n >= At<long>(s, 0x14)); ++g_refills; Take(to, n); }
extern "C" void __fastcall Check(void* c, D, const char* name) { CHECK(c == g_context && name[0] == 0); Say("K", 0); }
'''%(a.upper(),c,'TransferGameState' if a=='006bc290' else 'Transfer','the base class and the list of regions, then ' if ta else '',"; the vector is read in mode 2 and handed to the writer in every other mode" if 'V' in kinds else '',HEAD[ta]if ta or 'V' in kinds else '',', '.join('%s %s'%(k,WHAT[k]) for k in kinds),len(M),', '.join("{ 0x%x, '%s' }"%m for m in M),size+3&~3)
    t+=''.join(STUB[k][2] for k in use)
    if ta: t+='''extern "C" void __fastcall Base(void* self, D, void* context) { CHECK(context == g_context); Say("T", Place(self)); }
template<> void CPersistContext::TransferVectorOfSubComponents<CShoveHaPennyRegionDef>(std::vector<CShoveHaPennyRegionDef>& regions) { CHECK((char*)this == g_context); Say("S", Place(&regions)); }
'''
    t+=ALT('?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z','@Overflow@16')+ALT('?CheckCRC@CPersistContext@@IAEXPBD@Z','@Check@12')+''.join(ALT(STUB[k][1],'@%s@%d'%(STUB[k][0],STUB[k][3])) for k in use if k not in 'VW')
    if ta: t+=ALT('?Transfer@CTavernGameDef@@UAEXAAVCPersistContext@@@Z','@Base@12')
    t+='extern "C" void __fastcall Function(char* self, D, void* context);\n'+ALT('@Function@12',fn)
    t+=''.join('extern "C" void __fastcall One_%s(char* context, D, void* value);\n'%ONE[k][0]+ALT('@One_%s@12'%ONE[k][0],ONE[k][1]) for k in kinds)
    t+='''static void (__fastcall* One(char kind))(char*, D, void*) { switch (kind) { %s } return 0; }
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
    for (i = 0; i < %d; ++i) { char kind = g_members[i].Kind; if (kind == 'B') g_def[g_members[i].Offset] &= 1;%s }
    memcpy(g_result, g_def, sizeof g_def);
}
// what one member has to do: the calls and the new value
static void Expect(const Member& m, int mode)
{
    char* now = g_result + m.Offset; Want("K", 0);%s
    if (mode == 3) { if (m.Kind == 'B') Want("B", (unsigned char)*now); else Want(m.Kind == 'F' ? "F" : "L", Bits(now)); }
    if (mode != 2) return;
    if (m.Kind == 'B') *now = g_bytes[g_taken++] != 0; else {%s memcpy(now, g_bytes + g_taken, 4); g_taken += 4; }
}
static void Compare() { CHECK(!strcmp(g_log, g_want)); CHECK(!memcmp(g_def, g_result, sizeof g_def)); CHECK(At<long>(g_stream, 4) == g_taken); }
int main()
{
    int refills = 0;
    for (int round = 0; round < 40; ++round) for (int mode = 0; mode < 6; ++mode) for (int chunk = 0; chunk < 60; chunk += chunk < 9 ? 1 : 17) {
        int i; Start(mode, chunk); %sfor (i = 0; i < %d; ++i) Expect(g_members[i], mode); Run(Function, g_def, g_context); Compare(); refills += g_refills;
        for (i = 0; i < %d; ++i) { Start(mode, chunk); Expect(g_members[i], mode); Run(One(g_members[i].Kind), g_context, g_def + g_members[i].Offset); Compare(); }
    }
    CHECK(refills > 0); printf(g_fails ? "FAIL\\n" : "@PASS@\\n"); return g_fails ? 1 : 0;
}
'''%(' '.join("case '%s': return One_%s;"%(k,ONE[k][0]) for k in kinds),len(M)," if (kind == 'F') At<float>(g_def, g_members[i].Offset) = (Random(2000) - 1000) / 8.0f;" if 'F' in kinds else '',
     '\n    if (m.Kind == \'V\') { Want(mode == 2 ? "R" : "W", m.Offset); return; }' if 'V' in kinds else '',
     " if (m.Kind == 'F') { float f = (Random(2000) - 1000) / 8.0f; memcpy(g_bytes + g_taken, &f, 4); }" if 'F' in kinds else '', 'Want("T", 0); Want("S", 0x1a4); ' if ta else '',len(M),len(M))
    return t
AD='''// Behaviour test of 0x00676AD0, CPersistTraits<CThingComponentSet>::~CPersistTraits, run on the object of 0x00676BE0, which writes it.
// Expected from the code of Fable.exe: the traits hold one component set; its entries are given back with delete[], the pointer and the size byte become 0. No other byte changes.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPersistContext.h"
static int g_frees; static void* g_freed; static char g_object[16];
void __cdecl operator delete[](void* p) { ++g_frees; g_freed = p; if (*(void**)(g_object + 4) != p || g_object[8] == 0) g_frees = 100; }   // both are cleared only afterwards
extern "C" void __cdecl Outside() { printf("a function outside the test was called\\n"); g_frees = 100; }   // what only other functions of the object call
template<> void CPersistContext::Transfer<bool>(const char*, bool&, const bool&) { Outside(); }
%sextern "C" void __fastcall Function(void* self);
%sint main()
{
    int fails = 0; static char entries[8];
    for (int run = 0; run < 2; ++run) {   // delete[] gets a null pointer too
        memset(g_object, 0x5B, sizeof g_object); *(void**)(g_object + 4) = run ? entries : 0; g_frees = 0; Function(g_object + 4);
        if (g_frees != 1 || g_freed != (run ? entries : 0)) { ++fails; printf("run %%d: freed %%d times, %%p\\n", run, g_frees, g_freed); }
        for (int i = 0; i < 16; ++i) if (g_object[i] != (i >= 4 && i < 9 ? 0 : 0x5B)) { ++fails; printf("run %%d: byte %%d is %%d\\n", run, i, g_object[i]); }
    }
    printf(fails ? "FAIL\\n" : "@PASS@\\n"); return fails ? 1 : 0;
}
'''
def adtest(obj):
    U=sorted({l.split()[-1] for l in subprocess.check_output(['objdump','-t',obj],text=True).split('\n') if '(sec  0)' in l and '(scl   2)' in l}); U=[u for u in U if u[0]=='?' and u!='??_V@YAXPAX@Z' and not u.startswith('??$')]
    return AD%(''.join(ALT(u,'_Outside') for u in U),ALT('@Function@4','??1?$CPersistTraits@VCThingComponentSet@@@@QAE@XZ'))
def settest():
    t=AD%('',ALT('@Function@4','??1CThingComponentSet@@QAE@XZ')); i=t.index('#include <stdio.h>'); j=t.index('static int g_frees;'); k=t.index('extern "C" void __cdecl Outside()'); l=t.index('extern "C" void __fastcall Function')
    return '''// Behaviour test of 0x00450BA0, CThingComponentSet::~CThingComponentSet, run on the row's own object.
// Expected from the code of Fable.exe: the entries are given back with delete[], the pointer and the size byte become 0. No other byte changes.
#include <stdio.h>
#include <string.h>
'''+t[j:k]+t[l:]
def hometest():
    t=test('006773f0'); i=t.index('// Behaviour'); j=t.index('#include <malloc.h>'); t='''// Behaviour test of 0x00452045, CPersistContext::Transfer<ETutorialCategory>(ETutorialCategory&), run on the row's own object.
// Expected from the code of Fable.exe: the check with an empty key, then mode 3 writes the value, mode 2 has it read out of the stream by the traits' reader, the modes 0, 1, 4 and 5 leave it alone.
// No other byte changes. The reader 0x0040FEF0 is outside this object; the stand-in also looks at the traits object it gets: its default value is 0.
'''+t[j:]
    def r(a,b):
        nonlocal t; assert t.count(a)==1,(t.count(a),a[:80]); t=t.replace(a,b)
    r('g_context[0x30], ','g_contextBlock[0x34], '); r('static D Bits(const void* p)','static char* const g_context = g_contextBlock + 4;   // the register that VC7.1 pushes for the local is the context: its bits are not all 0\nstatic D Bits(const void* p)'); r('memset(g_context, 0x5B, sizeof g_context)','memset(g_contextBlock, 0x5B, sizeof g_contextBlock)')
    i=t.index('struct Member {'); j=t.index('static char g_def['); t=t[:i]+'struct Member { int Offset; };\nstatic const Member g_members[1] = { { 0x30 } };\n'+t[j:]
    i=t.index('extern "C" void __fastcall Overflow('); j=t.index('extern "C" void __fastcall Check('); t=t[:i]+'extern "C" void __fastcall Reader(long* traits, D, char* s, char* value) { CHECK(*traits == 0 && s == g_stream); ++g_refills; Say("R", Place(value)); Take(value, 4); }\n'+t[j:]
    i=t.index('extern "C" void __fastcall WriteBool('); j=t.index('extern "C" void __fastcall WriteLong('); t=t[:i]+t[j:]
    i=t.index('extern "C" void __fastcall ReadString('); j=t.index('#pragma comment',i); t=t[:i]+t[j:]
    for nm in ('@Overflow@16','@WriteBool@12','@ReadString@12'): i=t.index(nm); a=t.rindex('#pragma',0,i); b=t.index('\n',i)+1; t=t[:a]+t[b:]
    i=t.index('extern "C" void __fastcall Function('); j=t.index('static void Run('); t=t[:i]+ALT('?TransferBinaryIn@?$CPersistTraits@W4ETutorialCategory@@@@QAEXAAVCMemoryDataInputStream@@AAW4ETutorialCategory@@@Z','@Reader@16')+'extern "C" void __fastcall Function(char* context, D, void* value);\n'+ALT('@Function@12',ONE['E'][1])+t[j:]
    i=t.index("    for (i = 0; i < 4; ++i) { char kind"); j=t.index('    memcpy(g_result',i); t=t[:i]+t[j:]
    i=t.index('    if (mode == 3) {'); j=t.index('static void Compare'); t=t[:i]+'''    if (mode == 3) Want("L", Bits(now));
    if (mode == 2) { Want("R", m.Offset); memcpy(now, g_bytes, 4); g_taken = 4; }
}
'''+t[j:]
    i=t.index('        int i; Start(mode, chunk);'); j=t.index('    CHECK(refills > 0)'); t=t[:i]+'        Start(mode, chunk); Expect(g_members[0], mode); Run(Function, g_context, g_def + g_members[0].Offset); Compare(); refills += g_refills;\n    }\n'+t[j:]
    return t
if __name__=='__main__':
    for a in A or [a for a in NAME if a!='006773f0']+['00676ad0','00452045','0040fef0','00450ba0']:
        if a=='0040fef0': print(a,subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',K+'o/0040fef0.obj',K+'st/rebuild/tests/'+info(a)[0],info(a)[1],K+'w_'+a],capture_output=True,text=True).stdout.strip()); continue   # written by hand
        obj=K+'o/%s.obj'%('00676be0' if a=='00676ad0' else a); f,P=info(a); o=K+'st/rebuild/tests/'+f; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write((adtest(obj) if a=='00676ad0' else hometest() if a=='00452045' else settest() if a=='00450ba0' else test(a)).replace('@PASS@',P))
        r=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',obj,o,P,K+'w_'+a],capture_output=True,text=True); print(a,(r.stdout+r.stderr)[:900].strip())
