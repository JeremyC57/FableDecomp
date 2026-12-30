"""tg.py record|write|run ROW..: own-object tests of C_NCURE_6. Every outside call of the row's object goes to a stand-in (frame.inc) that writes name and arguments into a log.
record: runs the cases on obj/n (or OBJD) and keeps the logs in rec/ROW.txt; write: tests/ROW.cpp with those logs as the expected text; the logs are read against the source before use."""
import sys,re,os,subprocess
from pathlib import Path
sys.path.insert(0,'SCRATCH/lanes/CB3/nc6/tstH');from ext import *
FR=open(N+'frame.inc').read();OD=os.environ.get('OBJD',N+'obj/n/')
def code(p):
    p=re.sub(r'\b(class|struct|enum) ','',p).strip();q=p.replace(' ','').replace('NUISystem::','');c=q.replace('const','')
    if c in('CCharString&','CWideString&'):return 's'
    if c in('CCharString','CWideString'):return 't'
    if c=='char*':return 'z'
    if c=='CRegion&':return 'R'
    if c=='unsignedshort*':return 'u'
    if c.startswith('CCountedPointer<'):return 'G' if c.endswith('>') else 'g'
    if re.fullmatch(r'(long|unsignedlong|int|(\w+::)*E[A-Z]\w+)&',c) and 'const' in q:return 'r'
    if c=='std::pair<long,long>&':return 'P'
    if re.fullmatch(r'std::vector<(?!std::pair<(?!long,long>)).*>&',c) and 'CArmour' not in c:return 'V'
    if re.fullmatch(r'std::list<.*>&',c):return 'L'
    if re.fullmatch(r'CIntelligentPointer<.*>&',c):return 'I'
    if c=='C2DBoxI&':return 'B'
    if c.startswith('CDefPointer<') and c.endswith('>'):return 'e'
    if c=='CDeletion':return 'd'
    return {'float':'f','bool':'b','CRGBColour':'h','C2DVector&':'2','C3DVector&':'3','C2DVector':'v','C3DVector':'w','C2DBoxF&':'4','C2DBoxF':'q','C3DAngles&':'3'}.get(c,'p' if q[-1] in '*&' or q.endswith('*const') else 'i')
def back(t):
    q=re.sub(r'\b(class|struct|enum|virtual|const)\b','',t).replace(' ','').replace('NUISystem::','')
    if q[-1:] in '*&':return 'p'
    if q.startswith(('CDefPointer<','CIVCountedPointer<')):return 'D'
    return {'void':'v','bool':'b','float':'f','CCharString':'S','CWideString':'S','C2DVector':'2','C3DVector':'3','CScriptThing':'X'}.get(q,'O' if q.startswith(('std::list','std::pair','std::vector','std::map','CCountedPointer<','CRightHandedSet','CEngineGraphic','C2DBoxI','C2DExtentsI','CDefString')) else 'i')
def split(s):
    o=[];d=0;c=''
    for ch in s:
        if ch==',' and not d:o.append(c.strip());c='';continue
        d+=(ch in '<(')-(ch in '>)');c+=ch
    if c.strip() and c.strip()!='void':o.append(c.strip())
    return o
W={'d':2,'v':2,'G':2,'w':3,'q':4}
BUILT={'___security_cookie','@__security_check_cookie@4','___security_error_handler','_puts','_abort','_free','_malloc','??2@YAPAXI@Z','??3@YAXPAX@Z','__fltused','__purecall','??_7type_info@@6B@','_strlen','_memcpy','__ftol2','__ftol','_memmove','__except_list','_sqrt','_fabs','_memset','___CxxFrameHandler'}
STR={'??0%s@@QAE@PBDJ@Z':('MakeText',2),'??0%s@@QAE@ABV0@@Z':('CopyText',1),'??1%s@@QAE@XZ':('DropText',0),'??4%s@@QAEABV0@ABV0@@Z':('AssignText',1),'??9%s@@QBE_NPBD@Z':('Differs',1),'??8%s@@QBE_NPBD@Z':('Equals',1),'??8%s@@QBE_NABV0@@Z':('EqualTexts',1)}
HAND={k%c:v for c in('CCharString','CWideString') for k,v in STR.items()}
HAND.update({'?test@?$bitset@$0BBC@@std@@QBE_NI@Z':('BitTest',1),'?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ':('Item',0),'??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ':('DropList',0)})
SIGS={}
def standin(u,t,seen,L,name=None):
    """(name of the stand-in, bytes) of an outside function"""
    m=re.match(r'(?:(public|protected|private): )?(?:virtual )?(static )?(.*?)\s*__(\w+) (.+?)\((.*)\)(?: ?const)?\s*$',t)
    if not m:raise SystemExit('cannot read %s %s'%(u,t))
    args=''.join(code(p) for p in split(m[6]));bk=back(m[3]);q=re.sub(r'<.*?>+','',m[5]).split('::');nm=q[-1]
    nm=re.sub(r'\W','',nm.replace('~','End').replace('operator[]','At').replace('operator','op')) or 'op'
    if len(q)>1 and q[-1]==q[-2]:nm='Make'+nm
    if len(q)>1 and q[-1]==q[-2]:bk='T'
    big=bk in 'SXDO23';fast=m[4]=='fastcall'
    if m[4]=='cdecl':raise SystemExit('cdecl '+u+' '+t)
    if fast:
        regs=min(2,sum(c not in 'fvwGqht4d' for c in args)+big);n=sum(W.get(c,1) for c in args)+big-regs
    else:n=sum(W.get(c,1) for c in args)+big
    cl=re.sub(r'\b(class|struct|const)\b|[*&\s]','',m[3]).split('::')[-1] if bk=='p' else ''
    i=(name or nm);k=2
    while i in seen:i='%s_%d'%(name or nm,k);k+=1
    seen.add(i);f='F' if bk=='f' else '';sg='SIG("%s", %s, "%s", \'%s\', "%s")'%(nm,'false' if fast else 'true',args,bk,cl)
    L.append(f'{f}CALL0({i}, {sg})' if not n else f'{f}CALL({n}, {i}, {sg})');return i,8+4*n
TABS={}
TABS['CWorldMap']=['']*20;TABS['CWorldMap'][16]='?GetMapNumberAt@CWorldMap@@UBEJABVC3DVector@@@Z'
def tabs():
    import vtab as vt
    for f in Path(N+'pr').glob('*.obj'):
        for n,v in vt.tables(str(f)).items():
            m=re.match(r'\?\?_7(?:F(\w+)@(?:\?A0x\w+@|NUISystem@)|(\w+)@(?:\w+@)*)@6B(?:CUIInterface@(?:NUISystem@@|1@)|CBaseClassNonCopyable@@|CTCInventoryBase@NInventory@@)?@',n)
            if m and m[1]:
                h=TABS.get(m[1]);TABS[m[1]]=v if h is None else [ (h[i] if i<len(h) and h[i] else v[i] if i<len(v) else '') for i in range(max(len(h),len(v)))]
SPEC={};SPECDERIVE={}
for f in sorted(Path(N).glob('spec_*.py')):exec(open(f).read())
def build(r,rec=None,ends=None,lack=None):
    if "CComponent" not in TABS:tabs()
    for d_,b_ in SPECDERIVE.items():
        for i_,s_ in enumerate(TABS[b_]):
            if i_<len(TABS[d_]) and not TABS[d_][i_]:TABS[d_][i_]=s_
    sp=SPEC[r];ext,disp,un,own=info(r)
    if sp.get('inc'):un=[u for u in odundef(r)];ext=[u for u in un if '?A0x' not in u and u in set(ext)]
    u_=und(ext);L=[];P=[];T=[];seen=set(sp.get('names',()))
    hand=dict(HAND);hand.update(sp.get('hand',{}));data=[]
    for u in dict.fromkeys(ext):
        if u in BUILT or hand.get(u,0) is None:continue
        if u.startswith('??$'):
            if not sp.get('templates'):print('TEMPLATE needs a definition in C++:',u)
            continue                                                                                   # /alternatename does not reach a name that begins with ??$
        if u in hand and isinstance(hand[u],str):P.append((u,hand[u]));continue
        if u in hand:P.append((u,'@%s@%d'%(hand[u][0],8+4*hand[u][1])));continue
        t=u_[u]
        if '(' not in re.sub(r"`.*?'",'',t):                                                       # a variable
            k='g_'+re.search(r'(\w+)\W*$',t)[1];k=sp.get('vars',{}).get(u,k);data.append((u,k,sp.get('data',{}).get(k)));continue
        i,b=standin(u,t,seen,L);P.append((u,'@%s@%d'%(i,b)))
    tn=[];I=[]
    for c in sp.get('tables',()):
        v=TABS[c];T.append(f'static void* t_{c}[{len(v)}];');tn.append((c,len(v)))
    done={}
    q=[(c,s) for c,_ in tn for s in disp if 0<=s<len(TABS[c]) and TABS[c][s] and not TABS[c][s].startswith(('??_','__pure'))];uu=und(list(dict.fromkeys(TABS[c][s] for c,s in q)))
    for c,s in q:
        u=TABS[c][s]
        if u not in done:done[u]=standin(u,uu[u],seen,L)
        I.append(f'    t_{c}[{s}] = (void*){done[u][0]};')
    for c,_ in tn:
        for i,x in enumerate(TABS[c]):
            if sp.get('ends') and x.startswith(('??_E','??_G')):I.append(f'    t_{c}[{i}] = (void*){sp["ends"]};')
    tb='static void* t_Def[24];\n'+'\n'.join(T)+('\n'+LIKEF if sp.get('like') else '')+'\nstatic void** Table(const char* cls, const char* name) { (void)cls; (void)name; '+' '.join('if (!strcmp(name, "%s")) return t_%s;'%(a,b) for a,b in sp.get('kinds',{}).items())+' '+' '.join('if (%s) return t_%s;'%(a,b) for a,b in sp.get('like',()))+' '+' '.join('if (!strcmp(cls, "%s")) return t_%s;'%(a,b) for a,b in sp.get('types',{}).items())+' return 0; }\n#define DEFTABLE t_Def\nstatic void Special(const Sig& s, D self, D hidden, D* a);'
    fr=FR.replace('@@TABLES','struct Sig;' and tb)
    if rec is None:
        b='if (g_inside && ++g_new == g_lack) return 0;';assert b in fr;fr=fr.replace(b,'if (g_inside && ++g_new == g_lack) { g_from = (D)_ReturnAddress(); return 0; }').replace('static int g_new, g_lack;','static D g_from; extern "C" void* _ReturnAddress(void);\n#pragma intrinsic(_ReturnAddress)\nstatic int g_new, g_lack;')
    if sp.get('holds'):                                                                               # what a counted pointer holds is written by the test's own function
        a='D* v = (D*)a[i]; Value(v[0], 7);';assert a in fr
        fr=fr.replace(a,'D* v = (D*)a[i]; %s;'%sp['holds']).replace('static float g_float;','static void Action(D* a);\nstatic void Held(D v);\nstatic float g_float;')
    if sp.get('globals'):                                                                             # texts of the source that live from before main to after it
        a='static void EndText(D s) {';assert a in fr;fr=fr.replace(a,a+' if (!g_inside && Lives((void*)s) < 0) return;')
    if sp.get('rec'):                                                                                 # the row reads the text object itself: { text, length }
        a='static D Word(const char* text) { return (D)Keep(text); }';b='const char* t = *(const char**)s; return t ? t : "";';assert a in fr and b in fr
        fr=fr.replace(a,'static D Word(const char* text) { static D recs[1500][2]; const char* k = Keep(text); int i = 0; for (; recs[i][0]; ++i) if (recs[i][0] == (D)k) return (D)recs[i]; CHECK(i < 1499); recs[i][0] = (D)k; recs[i][1] = strlen(k); return (D)recs[i]; }').replace(b,'const char** t = *(const char***)s; return t ? *t : "";').replace('holds the address of a plain text of the test','holds the address of a record { text, length } of the test')
    if sp.get('own'):fr=fr.replace('#include <stdio.h>','#define OWN_NAMES\n#include <stdio.h>',1).replace('static void Fill(','static void Whose(const char* name, D self, bool known); static float g_shift; static bool Quiet(const char* name);                              // whose call it is, when the object is none of the test\nstatic void Fill(',1)
    o=[('// Behaviour test of 0x%s, which includes the source of the row (it works with an unnamed namespace, whose symbols change with the path): %s' if sp.get('inc') else '// Behaviour test of 0x%s, run on the object of the row: %s')%(r.upper(),sp['say']),'// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every','// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.','#define ROW "%s"'%r]+(['#include "%s.cpp"'%r] if sp.get('inc') else [])+[fr]
    o+=L
    if sp.get('pre'):o.append(sp['pre'])
    o.append('static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a; %s printf("no answer for %%s\\n", s.name); exit(4); }'%sp.get('special',''))
    o.append('static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; %s }'%sp.get('fill',''))
    if sp.get('own'):o.append('static void Whose(const char* name, D self, bool known) { (void)name; (void)self; (void)known; %s }\nstatic bool Quiet(const char* name) { return strstr("%s", name) != 0; }'%(sp.get('whose',''),sp.get('quiet',' ')))
    o.append('static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; %s }'%sp.get('side',''))
    for u,k,v in data:o.append(v if v else 'extern "C" D %s[16]; D %s[16];'%(k,k));P.append((u,'_'+k))
    na=sp['args'];o.append('extern "C" %s __fastcall Subject(D self, D edx%s)%s'%(sp.get('ret','D'),', A%d a'%na if na else '',sp.get('body',';')))
    if not sp.get('body'):o.append(f'#pragma comment(linker, "/alternatename:@Subject@{8+4*na}={own_name(N+"obj/n/"+r+".obj",r)}")')
    o+=[f'#pragma comment(linker, "/alternatename:{a}={b}")' for a,b in P]
    o+=['#pragma comment(linker, "/alternatename:%s=%s")'%(u,'@%s@%d'%(hand[u][0],8+4*hand[u][1]) if u in hand and not isinstance(hand[u],str) else '_Unused') for u in dict.fromkeys(un) if u not in ext and u not in BUILT and not u.startswith('??$')]
    esc=lambda s:s.replace('\\','\\\\').replace('"','\\"')
    def lit(s):
        q=[];s=esc(s)
        while len(s)>170:
            k=s.rfind(' ',0,170)+1 or 170;q.append(s[:k]);s=s[k:]
        q.append(s);return '\n     '.join('"%s"'%x for x in q)
    o.append('struct Case { const char* answers; int set; const char* log; const char* ends[2]; };\nstatic const Case g_cases[] = {')
    for k,c in enumerate(sp['cases']):
        a,s=c[:2];o.append('    { "%s", %d, %s, { %s } },%s'%(a,s,lit(rec[k]) if rec else '""',', '.join(lit(e) for e in ends[k]) if rec else '"", ""',' // '+c[2] if len(c)>2 else ''))
    o.append('};')
    if rec and lack:
        o.append('// The same cases when one call of new finds no memory: { case, number of the call, characters that stay at the start and at the end of the log, what stands between them }.\nstruct Lack { int at, call, head, tail; const char* log; };\nstatic const Lack g_lacks[] = {')
        for k,n,l in lack:
            b=rec[k];h=0
            while h<min(len(b),len(l)) and b[h]==l[h]:h+=1
            e=0
            while e<min(len(b),len(l))-h and b[-1-e]==l[-1-e]:e+=1
            o.append('    { %d, %d, %d, %d, %s },'%(k,n,h,e,lit(l[h:len(l)-e])))
        o.append('};')
    o.append('''static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); g_new = 0; g_ends[0] = 0; int set = c.set; (void)set;
    D self = (D)Make("this", %s)->at; (void)self; %s
%s
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); %s g_inside = false; Look(); %s
    CHECK(g_lives == 0); for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%%s: %%u bytes are left over after %%s\\n", ROW, g_pieces[i].size, g_log); break; }
    for (int i = 0; i < g_count; ++i) if (g_objects[i].counted && *(long*)(g_objects[i].at + 4) != g_others) { ++g_fails; printf("%%s: count of %%s is %%ld after %%s\\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
int main()
{
    int i; for (i = 0; i < 24; ++i) t_Def[i] = (void*)Trap; t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef;
'''%(sp.get('size','0x400'),'','\n'.join('    '+x for x in sp.get('init','').strip().split('\n')),sp['call'],sp.get('after','')) +''.join('    for (i = 0; i < %d; ++i) t_%s[i] = (void*)Trap;\n'%(n,c) for c,n in tn)+'\n'.join(I)+'''
'''+(REC if rec is None else CMP+(LCK if lack else ''))+'''    if (g_fails) { printf("%s FAIL\\n"); return 1; }
    printf("%s\\n");
    return 0;
}'''%(r,pat(r).replace('%','%%'))+'\n')
    x='\n'.join(o).replace('(D*)operator new(12)','(D*)Take(12)').replace('D* p = (D*)n[2]; ','D* p = (D*)n[2]; if (!p) { Put(" none"); continue; } ');ns=sorted({int(n) for n in re.findall(r'CALL\((\d+), \w',x)}|{int(n) for n in re.findall(r'\bA(\d+)\b(?! \{)',x)});return x.replace('@@STRUCTS',' '.join('struct A%d { D v[%d]; };'%(n,n) for n in ns if n))
REC='''    for (i = 0; i < (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        g_lack = 0; g_others = 5; Run(g_cases[i]); printf("@@log %s\\n", g_log); int news = g_new;
        for (g_others = 0; g_others > -2; --g_others) { Run(g_cases[i]); printf("@@two %s\\n@@ends %s\\n", g_log, g_ends); }
        g_others = 5; int fails = g_fails; for (int n = 1; n <= news; ++n) { g_lack = n; g_from = 0; __try { Run(g_cases[i]); printf("@@lack %d %d %lx %d %s\\n", i, n, g_from, g_fails - fails, g_log); } __except (1) { printf("@@lack %d %d %lx crash\\n", i, n, g_from); g_inside = false; } g_fails = fails; }
        g_lack = 0;
    }
'''.replace('\\\\','\\')
CMP='''    for (i = 0; i < (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        for (int run = 0; run < 3; ++run) {
            g_others = run ? 1 - run : 5;
            Run(g_cases[i]);
            if (strcmp(g_log, g_cases[i].log)) { ++g_fails; printf("case %d ran\\n%s\\nexpected\\n%s\\n", i, g_log, g_cases[i].log); }
            if (strcmp(g_ends, run ? g_cases[i].ends[run - 1] : "")) { ++g_fails; printf("case %d run %d ends %s\\n", i, run, g_ends); }
        }
    }
    g_others = 5;
'''.replace('\\\\','\\')
LCK='''    for (i = 0; i < (int)(sizeof g_lacks / sizeof *g_lacks); ++i) {
        const Lack& l = g_lacks[i]; const char* whole = g_cases[l.at].log; int n = (int)strlen(l.log);
        g_lack = l.call; Run(g_cases[l.at]); g_lack = 0;
        if (g_len != l.head + n + l.tail || memcmp(g_log, whole, l.head) || memcmp(g_log + l.head, l.log, n) || strcmp(g_log + l.head + n, whole + strlen(whole) - l.tail)) { ++g_fails; printf("case %d without memory for call %d ran\\n%s\\n", l.at, l.call, g_log); }
    }
'''.replace('\\\\','\\')
def odundef(r):
    """what the source leaves open when the test includes it (compiled as the tests are)"""
    sys.path.insert(0,'SCRATCH/wt_cb3_t/tools/decomp_pipeline');import verify_and_land as V;T=Path(N+'rt');(T/(r+'.cpp')).write_text(V.vc71(Path(SRC+r+'.cpp').read_text()));o=T/(r+'.s.obj');o.unlink(missing_ok=True)
    c=V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',str(T/(r+'.cpp'))],V.env())
    if not o.exists():raise SystemExit('source '+c.stdout[-1500:])
    return [y[0] for y in syms(str(o)) if y[2]==0 and y[4]==2 and y[1]==0]
SRC=os.environ.get('SRCD','SCRATCH/lanes/CB3/in/C_NCURE_6/src/')
PS=None
def pat(r):
    global PS
    if PS is None:PS=open('SCRATCH/wt_cb3_t/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
    b=PS[PS.index("Address = '%s'"%r):];return re.search(r"PassPattern = '([^']*)'",b)[1]
def run(r,src):
    sys.path.insert(0,'SCRATCH/wt_cb3_t/tools/decomp_pipeline');import verify_and_land as V;T=Path(N+'rt');env=V.env();f=T/(r+'.r.cpp');f.write_text(src);o=T/(r+'.r.obj');x=T/(r+'.r.exe');[q.unlink(missing_ok=True) for q in(o,x)]
    if os.environ.get('ECHO'):f.write_text(src.replace('if (g_len + n < (int)sizeof g_log)','printf("%s", b); fflush(stdout); if (g_len + n < (int)sizeof g_log)'))
    c=V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',str(f)],env)
    if not o.exists():return 'TCC '+'\n'.join(re.findall(r'[^\n]*error C\d+[^\n]*',c.stdout+c.stderr)[:8])
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}']+([] if '#include "%s.cpp"'%r in src else [f'{OD}/{r}.obj'])+[str(o)],V.toolset_env(env))
    if not x.exists():return 'LINK '+l.stdout[-1500:]
    try:q=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=env,timeout=60)
    except subprocess.TimeoutExpired:return 'TIMEOUT'
    return q.stdout+('' if q.returncode in(0,1) else '\nrc %d %s'%(q.returncode,q.stderr[-300:]))
if __name__=='__main__':
    md,R=sys.argv[1],sys.argv[2:];os.makedirs(N+'rec',exist_ok=True)
    for r in R or SPEC:
        if md=='record':
            t=run(r,build(r));open(N+f'rec/{r}.txt','w').write(t);print('==',r,'\n'.join(l[:int(os.environ.get('WID','900'))] for l in t.split('\n')),flush=True)
        else:
            rec=[l[6:] for l in open(N+f'rec/{r}.txt').read().split('\n') if l.startswith('@@log ')];assert len(rec)==len(SPEC[r]['cases']),(r,len(rec));s=build(r,rec);open(N+f'tests/{r}.cpp','w').write(s);print(r,'written',len(s),'cases',len(rec),flush=True)
