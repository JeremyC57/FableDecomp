"""mktests.py [ROW..] : writes the tests of C_USED_2 from rows.d/ROW.h into st/rebuild/tests.
rows.d/ROW.h: first line '//T title'; '//P part ..' = parts/*.h in front; '//A address function bytes' binds every name that the row's object leaves open at that address to the fastcall stand-in @function@bytes ('_name' = cdecl, '=name' = a raw symbol);
'//N decorated-name function bytes' the same by name; '//X address function bytes' binds @function@bytes to the copy of that address in the row's object; '//OWN bytes' binds @Function@bytes to the row's own function. Stand-ins of the parts (//A lines there) are bound only if the object needs them. --head: into hd/, bound for the objects of the head."""
import sys,os,glob; S0=os.environ['S']; A=sys.argv[1:]; HD='--head' in A; A=[x for x in A if x!='--head']; sys.argv=sys.argv[:1]; sys.path.insert(0,S0+'/keep/ED6/U3/tests'); from scan import *
K=L7; RUN=S0+'/lanes/ED2/n1/w/U3T/'; rdf=lambda f: open(K+f).read()
def sym(f,n): return '_'+f[1:] if f[0]=='_' else f[1:] if f[0]=='=' else '@%s@%s'%(f,n)
for p in sorted(glob.glob(K+'rows.d/*.h')):
    a=os.path.basename(p)[:-2]
    if A and a not in A: continue
    o=Ob(RUN+'st/on/%s.obj'%a); own=next((x for x in ([LEAF.get(a)]+list(o.fn)) if x in o.fn and len(o.code(x)[0])>=5 and compare(o,x,a)[0]=='equal'),None); assert own,a
    und={o.sy[i][0] for s in o.sec.values() if not s[0].startswith('.debug') for _,i,_t in s[2] if o.sy[i][2]==0}
    if HD: h=Ob(S0+'/lanes/ED2/n1/w/U3H/on/obj/%s.obj'%a); und={h.sy[i][0] for s in h.sec.values() if not s[0].startswith('.debug') for _,i,_t in s[2] if h.sy[i][2]==0}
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
                _,ad,f,n=l.split(); q=sorted(x for x in o.fn if ad in T.get(x,())); assert q,(a,l); r.append('#pragma comment(linker, "/alternatename:@%s@%s=%s")'%(f,n,next(o.sy[i][0] for i in o.sy if ah(o.sy[i][0])==q[0])))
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
    dd={l.split()[1] for l in L if l.startswith('//D ')}; used|=dd; b=[l for l in b if not l.startswith('//D ')]
    free=sorted(u for u in und-used if not u.startswith(('??_E','__')) and u not in('_malloc','_free','??2@YAPAXI@Z','??3@YAXPAX@Z','_memmove','_memset'))
    if free or HD: pre=pre+['extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\\n"); exit(2); }       // class table entries and the like: the names only have to exist']+(['#pragma comment(linker, "/alternatename:%s=_NeverCalled")'%u for u in free] if not HD else [z for k,u in enumerate(free) for z in ('extern "C" void __cdecl Never%d() { printf("called: %s\\n"); exit(2); }'%(k,u.replace('%','%%')),'#pragma comment(linker, "/alternatename:%s=_Never%d")'%(u,k))])
    txt='// Behaviour test for 0x%s, %s. Runs the row\'s object.\n'%(a.upper(),title)+'\n'.join(pre+b)+'\n    printf(g_fails ? "%s\\n" : "%s\\n");\n    return g_fails ? 1 : 0;\n}\n'%(fail,pat)
    q=RUN+('hd' if HD else 'st')+'/rebuild/tests/'+C()[a]['TestSource']; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w').write(txt)
    print(a,len(txt),'open names:',[u[:60] for u in free][:6])
