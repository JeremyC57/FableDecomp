"""mktests.py [ROW..] : writes the tests of C_USED_2 from rows.d/ROW.h into st/rebuild/tests.
rows.d/ROW.h: first line '//T title'; '//P part ..' = parts/*.h in front; '//A address function bytes' binds every name that the row's object leaves open at that address to the fastcall stand-in @function@bytes ('_name' = cdecl, '=name' = a raw symbol);
'//N decorated-name function bytes' the same by name; '//X address function bytes' binds @function@bytes to the copy of that address in the row's object; '//OWN bytes' binds @Function@bytes to the row's own function. Stand-ins of the parts (//A lines there) are bound only if the object needs them. --head: into hd/, bound for the objects of the head."""
import sys,os,glob; S0=os.environ['S']; A=sys.argv[1:]; HD='--head' in A; A=[x for x in A if x!='--head']; sys.argv=sys.argv[:1]; sys.path.insert(0,S0+'/keep/ED6/U3/tests'); from scan import *
K=L7; RUN=S0+'/lanes/ED2/n1/w/U3T/'; rdf=lambda f: open(K+f).read()
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; OV=RUN+'st/rebuild/include'; sys.path.insert(0,W+'tools/decomp_pipeline'); from pathlib import Path
def odobj(a,hd,extra):
    d=RUN+('hd' if hd else 'st')+'/od/'; os.makedirs(d,exist_ok=True); os.environ.pop('FABLE_HDR_OVERLAY',None)
    if not hd: os.environ['FABLE_HDR_OVERLAY']=OV
    import verify_and_land as V; V.use_toolset(C()[a].get('Compiler','')); c=Path(d+a+'.cpp'); c.write_text('#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n#include "../src/compiled/%s"\n%s\n'%(C()[a]['Source'].replace('\\','/'),extra)); b=Path(d+a+'.obj'); b.unlink(missing_ok=True)
    p=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%b,str(c)],V.env()); assert b.exists(),(p.stdout or '')[-1500:]; return Ob(str(b))
def sym(f,n): return '_'+f[1:] if f[0]=='_' else f[1:] if f[0]=='=' else '@%s@%s'%(f,n)
def wrap(x,src,ic):
    L=x.split('\n'); inc=[l for l in L if l.startswith('#include')]; op=[l for l in L if re.match(r'void\*? ?__cdecl operator (new|delete)',l)]; assert inc[:3]==['#include <stdio.h>','#include <stdlib.h>','#include <string.h>']
    L=[l for l in L if l not in inc+op]; i=next(k for k,l in enumerate(L) if l.startswith('int main()')); L[i]=L[i].replace('int main()','int Run()')
    return '\n'.join(inc+['#include "../src/compiled/%s"'%src.replace('\\','/')]+op+([ic] if ic else [])+['namespace BehaviourTest {']+L)
for p in sorted(glob.glob(K+'rows.d/*.h')):
    a=os.path.basename(p)[:-2]
    if A and a not in A: continue
    ic=open(K+'incl/%s.h'%a).read().rstrip('\n'); SUB=[l[4:].split('|||') for l in ic.split('\n') if l.startswith('//S ')]; ic='\n'.join(l for l in ic.split('\n') if not l.startswith('//S ')); o=odobj(a,HD,ic); own=LEAF[a]; assert own in o.fn,(a,own,sorted(o.fn)[:5]); h=o
    und={o.sy[i][0] for s in o.sec.values() if not s[0].startswith('.debug') for _,i,_t in s[2] if o.sy[i][2]==0}
    for u in sorted(und):
        if 'A0x' in u: print('??',a,'unnamed name without a definition',u)
    L=open(p).read().rstrip('\n').split('\n'); assert L[0].startswith('//T '); title=L[0][4:]; parts=['common']; out=[]; used=set()
    def lines(src,strict):
        r=[]
        for l in src:
            if l.startswith('//A ') or l.startswith('//N '):
                k,ad,f,*n=l[2:].split(); n=n[0] if n else ''
                ns=[u for u in und if (ad in T.get(ah(u),()) if k=='A' else u==ad)]
                if strict and not ns and not HD: print('??',a,'not needed by the object:',l)
                for u in sorted(ns):
                    if u not in used: used.add(u); r.append('#pragma comment(linker, "/alternatename:%s=%s")'%(u,sym(f,n)))
            elif l.startswith('//R '): r.append('#pragma comment(linker, "/alternatename:%s=%s")'%tuple(l.split()[1:]))      # names written out
            elif l.startswith('//OWN '): r.append('#pragma comment(linker, "/alternatename:@Function@%s=%s")'%(l.split()[1],own))
            elif l.startswith('//X '):
                _,ad,f,n=l.split(); q=sorted(x for x in o.fn if ad in T.get(x,()))
                if not q and HD: r.append('#pragma comment(linker, "/alternatename:@%s@%s=_NeverCalled")'%(f,n)); continue
                assert q,(a,l); r.append('#pragma comment(linker, "/alternatename:@%s@%s=%s")'%(f,n,next(o.sy[i][0] for i in o.sy if ah(o.sy[i][0])==q[0])))
            else: r.append(l)
        return r
    body=[]
    for l in L[1:]:
        if l.startswith('//P '): parts+=l.split()[1:]
        else: body.append(l)
    b=lines(body,True); pre=[]; parts+=['head'] if HD else []
    for q in parts: pre+=lines(rdf('parts/%s.h'%q).rstrip('\n').split('\n'),False)
    pat=C()[a]['PassPattern']; fail=pat.replace('PASS','FAIL').replace('_OK','_FAIL'); fail=fail if fail!=pat else 'FAILED'
    for l in ('\n'.join(pre+b)).split('\n'):
        if 'alternatename:??$' in l: print('??',a,'link.exe does not take a ??$ name here: define it in the test and add //D name',l[:120])
    if HD:
        hn=set(h.fn); tx='\n'.join(pre+b)
        for l in pre+b:
            if l.startswith('#pragma comment(linker, "/alternatename:@') and not any(l.endswith('=%s")'%x) for x in hn) and '=?' in l: k=(pre if l in pre else b); k[k.index(l)]=l.split('=?')[0]+'=_NeverCalled")'; free0=True
    for x,y in SUB:
        assert sum(x in l for l in pre+b)==1,(a,x[:80]); pre=[l.replace(x,y) for l in pre]; b=[l.replace(x,y) for l in b]
    dd={l.split()[1] for l in L if l.startswith('//D ')}; used|=dd|set(re.findall(r'alternatename:([^=]+)=@EmptyText',ic)); b=[l for l in b if not l.startswith('//D ')]
    free=sorted(u for u in und-used if not u.startswith(('??_E','__')) and not re.search(r'extern "C" [^;\n]*__(fastcall|cdecl) %s\('%re.escape(u.strip('@_').split('@')[0]),'\n'.join(pre+b)) and u not in('_malloc','_free','_exit','__exit','_fflush','_atexit','_printf','_abort','_puts','??2@YAPAXI@Z','??3@YAXPAX@Z','_memmove','_memset'))
    if free or HD: pre=pre+['extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\\n"); exit(2); }       // class table entries and the like: the names only have to exist']+(['#pragma comment(linker, "/alternatename:%s=_NeverCalled")'%u for u in free] if not HD else [z for k,u in enumerate(free) for z in ('extern "C" void __cdecl Never%d() { printf("called: %s\\n"); exit(2); }'%(k,u.replace('%','%%')),'#pragma comment(linker, "/alternatename:%s=_Never%d")'%(u,k))])
    txt='// Behaviour test for 0x%s, %s. Runs the text of the row\'s file: it stands in this file, because it uses names of an unnamed namespace, which no other file can define.\n'%(a.upper(),title)+wrap('\n'.join(pre+b),C()[a]['Source'],ic)+'\n    printf(g_fails ? "%s\\n" : "%s\\n");\n    return g_fails ? 1 : 0;\n}\n}\n%s\n'%(fail,pat,'#include <process.h>\nint main() { int result = BehaviourTest::Run(); fflush(stdout); _exit(result); }       // without the destructors of the constants: they have no text' if 'EmptyText' in ic else 'int main() { return BehaviourTest::Run(); }')
    q=RUN+('hd' if HD else 'st')+'/rebuild/tests/'+C()[a]['TestSource']; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w').write(txt)
    print(a,len(txt),'open names:',[u[:60] for u in free][:6])
