# mkt.py OBJDIR [rows]: hn/mkt.py with the bodies of nx1/tests1..4.py; writes in/C_NTEXT_1/tests
import sys,re,struct,os
sys.dont_write_bytecode=True; S='SCRATCH'; L=S+'/lanes/CB3/'; sys.path.insert(0,L+'in/C_NEWROWS_1/control'); import fill_bytes as F
K='C_NTEXT_1'; T={}; NOSHIP={'00667d30'} if K=='C_GETSUBDEF_1' else set()   # its object calls a function of an anonymous namespace, whose name changes with the path of the source: the test links in one tree only
K='C_NTEXT_1'; OD=sys.argv[1]; ONLY=set(sys.argv[2:])
for f in ('tests1','tests2','tests3','tests4','tests5','tests6','tests7'):
    if os.path.exists(L+'nx1/%s.py'%f): exec(open(L+'nx1/%s.py'%f).read())
T={r:v for r,v in T.items() if not ONLY or r in ONLY}
CRT={'_sprintf','_floor','__stricmp','??_7type_info@@6B@','__CxxThrowException@8','__fltused','__ftol2','__aulldiv','_malloc','_free','_abort','_puts','_memmove','__purecall','_rand','??2@YAPAXI@Z','??3@YAXPAX@Z','_strlen'}
PAT={a:p for a,p in re.findall(r"Address = '(\w{8})'.*?PassPattern = '([^']*)'",open(S+'/wt_cb3_t/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(),re.S)}   # what the catalog asks the test to print
def FILL(b):                                                                             # rule of 07:02: the stack is filled before every call of the row's function (not in the loops of a million calls)
    m=list(re.finditer(r'\bC?Function\(',b)); p=[]
    for q in m[1:]:
        s=q.start(); l=b[b.rfind('\n',0,s)+1:s]
        if 'Dirty(); ' in b[max(0,s-30):s] or '1000000' in l: continue
        k=q.end(); d=1
        while d: d+={'(':1,')':-1}.get(b[k],0); k+=1
        p.append((s,k))
    for s,k in reversed(p): b=b[:s]+'(Dirty(), '+b[s:k]+')'+b[k:]
    return b
for r,(what,n,body) in T.items():
    lf=re.search(r'^// Leaf: *(\S+)',open(L+f'in/{K}/src/{r}.cpp').read(),re.M)[1]; o=OD+f'/{r}.obj'; d,sec,sy=F.read(o); lf=[x[0] for x in sy.values() if x[0].startswith('?CreateWeaponHitTargetEffect_Use@')][0]  if r=='006637d0' else lf; ps=struct.unpack_from('<I',d,8)[0]
    un=[x[0] for i,x in sorted(sy.items()) if x[2]==0 and d[ps+18*i+16]==2]; used=set(); out=[]
    for l in body.strip('\n').split('\n'):
        m=re.match(r'\s*ALT([SD]?) (\S+) = (\w+)(?:/(\d+))?$',l)
        if not m: out.append(l); continue
        c=[u for u in un if u==m[2]] or [u for u in un if m[2] in u]; assert len(c)==1,(r,m[2],c); used.add(c[0])
        out.append('#pragma comment(linker, "/alternatename:%s=%s")'%(c[0],{'':'@%s@%s','S':'_%s@%s','D':'_%s%.0s'}[m[1]]%(m[3],m[4] or '')))
    known={x[0] for x in sy.values() if x[2]>0}; rest=sorted(u for u in un if u not in known and '?A0x' not in u and not (u.startswith(('??$__adjust_heap@','??$__push_heap@','??$__make_heap@','??$__pop_heap@','??$sort_heap@')) and 'namespace std {' in body) and not (u.startswith('??$IS_THING') and 'IS_THING_ALIVE(' in body) and not (u.startswith('??$find_if@') and 'find_if(' in body) and u not in used and u not in CRT and not (u.startswith('??$GetSubDef') and 'template<> bool CDefClassBase' in body) and not (u.startswith('__imp__') and 'static void Import(' in body))
    b=FILL('\n'.join(out)); head=['// Behaviour test for 0x%s: %s'%(r.upper(),what[0]),'// '+what[1],'#include <stdio.h>','#include <stdlib.h>','#include <string.h>']
    if '#include' in b: head+=re.findall(r'^#include.*$',b,re.M); b=re.sub(r'^#include.*\n','',b,flags=re.M)
    head+=['static int g_fails;','#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\\n", __LINE__, #c); } } while (0)']
    if 'EXPECT(' in b or 'Log(' in b: head+=['static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }','#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\\n   expected %s\\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)']
    if 'At<' in b: head+=['template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }']
    if 'Dirty()' in b: head+=['static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0']
    if 'Litter(' in b: head+=['static void Litter(unsigned int size) { void* block[16]; int i; for (i = 0; i < 16; ++i) memset(block[i] = malloc(size), 0xA5, size); for (i = 0; i < 16; ++i) free(block[i]); }      // so that a new block is not all zero by chance']
    head+=['static char* Here() { char here; return &here; }                                                                                     // the height of the stack']
    fn='#pragma comment(linker, "/alternatename:@Function@%d=%s")'%(n,lf) if 'CFunction(' not in b else '#pragma comment(linker, "/alternatename:_CFunction=%s")'%lf; i=b.index('Function('); j=b.index('\n',i); b=b[:j+1]+fn+'\n'+b[j+1:]
    if rest: head+=['extern "C" void __cdecl Unused() { printf("unexpected call\\n"); exit(1); }                                  // what only other functions of the file use']+['#pragma comment(linker, "/alternatename:%s=_Unused")'%u for u in rest]
    assert '\nint main()\n{\n' in b; b=b.replace('\nint main()\n{\n','\nint main()\n{\n    char* const level = Here();\n'); k=b.rindex('}'); b=b[:k]+'    CHECK(Here() == level);\n    printf(g_fails ? "%s_TEST FAIL\\n" : "%s\\n");\n    return g_fails ? 1 : 0;\n}\n'%(r,PAT[r])
    open((L+f'gs/{r}.test_not_shipped.cpp') if r in NOSHIP else L+f'in/{K}/tests/{r}.cpp','w').write('\n'.join(head)+'\n'+b)
print(len(T),'tests')
