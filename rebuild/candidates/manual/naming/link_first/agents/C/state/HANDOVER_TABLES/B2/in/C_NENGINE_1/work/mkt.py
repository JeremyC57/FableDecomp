# mkt.py KIT: writes in/KIT/tests/ROW.cpp. In a body, `ALT key = Name/N` is a stand-in __fastcall Name with N bytes of parameters, `ALTS` the same as __stdcall, `ALTD key = name` data. Every other outside name of the object goes to Unused.
import sys,re,struct
sys.dont_write_bytecode=True; S='SCRATCH'; L=S+'/lanes/CB3/'; sys.path.insert(0,L+'in/C_NEWROWS_1/control'); import fill_bytes as F
K=sys.argv[1]; T={}; NOSHIP={'00667d30'} if K=='C_GETSUBDEF_1' else set()   # its object calls a function of an anonymous namespace, whose name changes with the path of the source: the test links in one tree only
exec(open(L+'ne1/tests.py').read());exec(open(L+'ne1/tests2.py').read());exec(open(L+'ne1/tests3.py').read());exec(open(L+'ne1/tests4.py').read());exec(open(L+'ne1/tests5.py').read());exec(open(L+'ne1/tests6.py').read());exec(open(L+'ne1/tests7.py').read())
CRT={'_wcsstr','_wcscmp','_strncmp','_sprintf','_floor','__stricmp','??_7type_info@@6B@','__CxxThrowException@8','__fltused','__ftol2','__aulldiv','_malloc','_free','_abort','_puts','_memmove','__purecall','_rand','??2@YAPAXI@Z','??3@YAXPAX@Z','_strlen'}
PAT={a:p for a,p in re.findall(r"Address = '(\w{8})'.*?PassPattern = '([^']*)'",open(S+'/wt_cb3_t/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(),re.S)}   # what the catalog asks the test to print
SZ={'Smart':8,'Counted':8,'double':8,'Vec3':12}
def total(body,name):
    m=re.search(r'__(?:fastcall|stdcall) '+name+r'\(((?:[^()]|\([^()]*\))*)\)',body)
    if not m: raise SystemExit('no declaration of '+name)
    n=0
    for q in m[1].split(','):
        q=q.strip()
        if q and q!='void': w=[x for x in q.replace('const ','').split() if x][0]; n+=4 if '*' in q or '&' in q else SZ.get(w,4)
    return n
for r,(what,n,body) in T.items():
    n=total(body,'Function') if 'CFunction(' not in body else 0
    body=re.sub(r'^(\s*ALTS? \S+ = (\w+))/\d+$',lambda m:'%s/%d'%(m[1],total(body,m[2])),body,flags=re.M)
    lf=re.search(r'^// Leaf: *(\S+)',open(L+f'ne1/src/{r}.cpp').read(),re.M)[1]; o=L+f'ne1/obj/n/{r}.obj'; d,sec,sy=F.read(o); ps=struct.unpack_from('<I',d,8)[0]
    un=[x[0] for i,x in sorted(sy.items()) if x[2]==0 and d[ps+18*i+16]==2]; used=set(); out=[]
    for l in body.strip('\n').split('\n'):
        m=re.match(r'\s*DEF (\S+)$',l)       # DEF key: the test defines this outside name itself (a template: /alternatename does not bind those)
        if m: c=[u for u in un if m[1] in u]; assert len(c)==1,(r,m[1],c); used.add(c[0]); continue
        m=re.match(r'\s*ALT([SD]?) (\S+) = (\w+)(?:/(\d+))?$',l)
        if not m: out.append(l); continue
        c=[u for u in un if u==m[2]] or [u for u in un if m[2] in u]; assert len(c)==1,(r,m[2],c); used.add(c[0])
        out.append('#pragma comment(linker, "/alternatename:%s=%s")'%(c[0],{'':'@%s@%s','S':'_%s@%s','D':'_%s%.0s'}[m[1]]%(m[3],m[4] or '')))
    rest=sorted(u for u in un if u!=lf and u not in used and u not in CRT and not (u.startswith('??$GetSubDef') and 'template<> bool CDefClassBase' in body) and not (u.startswith('__imp__') and 'static void Import(' in body))
    b='\n'.join(out); head=['// Behaviour test for 0x%s: %s'%(r.upper(),what[0]),'// '+what[1],'#include <stdio.h>','#include <stdlib.h>','#include <string.h>']
    if '#include' in b: head+=re.findall(r'^#include.*$',b,re.M); b=re.sub(r'^#include.*\n','',b,flags=re.M)
    head+=['static int g_fails;','#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\\n", __LINE__, #c); } } while (0)']
    if 'EXPECT(' in b or 'Log(' in b: head+=['static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }','#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\\n   expected %s\\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)']
    if 'At<' in b: head+=['template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }']
    fn='#pragma comment(linker, "/alternatename:@Function@%d=%s")'%(n,lf) if 'CFunction(' not in b else '#pragma comment(linker, "/alternatename:_CFunction=%s")'%lf; i=b.index('Function('); j=b.index('\n',i); b=b[:j+1]+fn+'\n'+b[j+1:]
    if rest: head+=['extern "C" void __cdecl Unused() { printf("unexpected call\\n"); exit(1); }                                  // what only other functions of the file use']+['#pragma comment(linker, "/alternatename:%s=_Unused")'%u for u in rest]
    b=re.sub(r'\nint main\(\)\n\{\n','\nint main()\n{\n',b); k=b.rindex('}'); b=b[:k]+'    printf(g_fails ? "%s_TEST FAIL\\n" : "%s\\n");\n    return g_fails ? 1 : 0;\n}\n'%(r,PAT[r])
    open((L+f'gs/{r}.test_not_shipped.cpp') if r in NOSHIP else L+f'ne1/tests/{r}.cpp','w').write('\n'.join(head)+'\n'+b)
open(L+'ne1/testrows.txt','w').write('\n'.join(sorted(T)));print(len(T),'tests')
