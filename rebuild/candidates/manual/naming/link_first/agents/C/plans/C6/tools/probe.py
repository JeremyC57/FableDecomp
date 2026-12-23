"""probe.py HOLDER... | --all : find, by trial compiles, the smallest source edit of a holder row that makes each differing copy equal to the landed
function or stops the row from emitting it, while the row's own function and every other function of the object stay as they are.
Result per row: tmp/probe/<addr>.json (edits in order, state of each copy) and patches/<addr>.diff."""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from rig import *
import pp,ident,json,collections,difflib,time
UND={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(ME+'/tmp/und.txt')}
T=ident.table()
SELF={}
for l in open(ROOT+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SELF[q[0].lower()]=q[1]
ADDR=collections.defaultdict(list)
for a,s in SELF.items(): ADDR[s].append(a)
COP=collections.defaultdict(dict)
for l in open(ME+'/tmp/copies.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if q[3] in('BYTES','NAMES'): COP[q[2]][q[0]]=q[1]
CL={}
if os.path.exists(ME+'/tmp/clusters.tsv'):
    for l in open(ME+'/tmp/clusters.tsv').read().splitlines(): q=l.split('\t'); CL[q[1],q[2]]=q[0]
os.makedirs(ME+'/tmp/probe2',exist_ok=True);os.makedirs(ME+'/diffs',exist_ok=True)
@functools.lru_cache(200)
def hf(h): return funcs(opath(h))
def own(a,F):
    s=SELF.get(a,'')
    if s in F: return s
    m=re.search(r'^//\s*Leaf:\s*(\S+)',source(a),re.M)
    if m and m[1] in F: return m[1]
    return None
def homeeq(m,f):
    for h in ADDR.get(m,()):
        if h not in CAT: continue
        if not os.path.exists(opath(h)): build(h)
        if os.path.exists(opath(h)) and m in hf(h): return verdict(f,hf(h)[m])=='EQ'
    return None
class Ev: pass
def evaluate(a,src,base,ownname,diff,overlay=None):
    e=build(a,'try',src=src,overlay=overlay,force=True)
    r=Ev(); r.err=e; r.ok=False
    if e: return r
    N=funcs(opath(a,'try')); r.N=N
    if ownname is None: strong=[m for m,f in base.items() if f.sel=='strong' or f.sel==1]; must=strong or list(base)[:0]
    else: must=[ownname]
    r.own=bool(must) and all(m in N and verdict(N[m],base[m])=='EQ' for m in must)
    r.state={n:('gone' if n not in N else 'eq' if verdict(N[n],hf(h)[n])=='EQ' else 'names' if verdict(N[n],hf(h)[n])=='NAMES' else 'diff') for n,h in diff.items()}
    r.changed=[];r.gone=[];r.added=[]
    for m,f in base.items():
        if m in diff or m in must: continue
        if m not in N: 
            r.gone.append(m)
        elif verdict(N[m],f)!='EQ' and homeeq(m,N[m]) is not True: r.changed.append(m)
    for m,f in N.items():
        if m not in base and homeeq(m,f) is not True: r.added.append(m)
    r.ok=r.own and not r.changed and not r.added and not [m for m in r.gone if base[m].sel in('strong',1)]
    r.left=sum(s in('diff','names') for s in r.state.values())
    return r
# ---- edits on text -------------------------------------------------------------------------------------------------------
def lines(t): return t.split('\n')
def last_inc(L):
    k=-1
    for i,l in enumerate(L):
        if re.match(r'\s*#\s*include\b',l): k=i
    # step out of an #if block
    d=0
    for i,l in enumerate(L[:k+1]):
        if re.match(r'\s*#\s*if',l): d+=1
        elif re.match(r'\s*#\s*endif',l): d-=1
    while d>0 and k+1<len(L):
        k+=1
        if re.match(r'\s*#\s*if',L[k]): d+=1
        elif re.match(r'\s*#\s*endif',L[k]): d-=1
    return k
def first_inc(L):
    for i,l in enumerate(L):
        if re.match(r'\s*#\s*(include|ifdef|if|ifndef|define|pragma)\b',l): return i
    for i,l in enumerate(L):
        if l.strip() and not l.lstrip().startswith(('//','/*','*')): return i
    return 0
def add_defs(t,D):
    L=lines(t); D=[d for d in D if not re.search(r'^\s*#\s*define\s+'+d+r'\b',t,re.M)]
    if not D: return None
    k=next((i for i,l in enumerate(L) if re.match(r'\s*#\s*(include|define)\b',l)),None)
    if k is None: return None
    d=0
    for l in L[:k]:
        if re.match(r'\s*#\s*if',l): d+=1
        elif re.match(r'\s*#\s*endif',l): d-=1
    if d: k=first_inc(L)
    return '\n'.join(L[:k]+['#define '+x for x in D]+L[k:])
OPT=re.compile(r'\s*#\s*pragma\s+optimize\s*\(')
def owndef(a,t,o):
    """line index where the row's own function starts"""
    r=pp.parse(pp.pre(a,src=t)[0]); I=None
    u=undname1(o) if o else None
    if u:
        try: I=ident.ident(u)
        except Exception: I=None
    if I:
        d=[x for x in ident.find(r[0],r[1],o,I) if x['file']=='ROW']
        if d: return d[-1]['line']-1,r
    d=[x for x in r[0] if x['file']=='ROW']
    return (d[-1]['line']-1 if d else None),r
@functools.lru_cache(4000)
def undname1(s):
    o=subprocess.run(['llvm-undname',s],capture_output=True,text=True).stdout.strip().split('\n'); return o[-1]
def move_opt(a,t,o,where):
    L=lines(t); P=[i for i,l in enumerate(L) if OPT.match(l)]
    if not P: return None
    k=last_inc(L) if where=='inc' else (owndef(a,t,o)[0] or 0)-1
    if k<0: return None
    mv=[i for i in P if i<=k]
    if not mv: return None
    # comment lines directly over the pragma stay; empty #ifdef _MSC_VER shells are left (harmless)
    txt=[L[i] for i in mv]; keep=[l for i,l in enumerate(L[:k+1]) if i not in mv]
    out='\n'.join(keep+txt+L[k+1:]); out=re.sub(r'(?m)^#ifdef _MSC_VER\n#endif\n','',out); return out
def spec_decl(n):
    u=UND.get(n) or undname1(n)
    if '`' in u or '<' not in u: return None
    s=re.sub(r'^(public|protected|private): ','',u); s=re.sub(r'^(static|virtual) ','',s)
    s=s.replace('__thiscall ','').replace('(void)','()')
    fw=[]
    for k,x in re.findall(r'\b(class|struct) ([\w:]+)(?![\w:<])',s):
        if '::' not in x: fw.append('%s %s;'%(k,x))
    s=re.sub(r'\b(class|struct|enum) ','',s)
    if '`' in s: return None
    m=re.search(r'::(~?)(\w+)<[^()]*>\(',s)      # ctor / dtor: undname repeats the template arguments
    if m and re.search(r'\b'+m[2]+r'<',s[:m.start()]): s=s[:m.start()]+'::'+m[1]+m[2]+s[m.end()-1:]
    while '>>' in s and 'operator>>' not in s: s=s.replace('>>','> >')
    return ' '.join(dict.fromkeys(fw))+(' ' if fw else '')+'template<> '+s+';'
def class_span(t,name):
    """[start,end) of a class / struct definition of the row text, with its template head"""
    m=re.search(r'(?m)^[ \t]*(template\s*<[^;{]*>\s*)?(class|struct)\s+(__declspec\([^)]*\)\s*)?'+re.escape(name)+r'\b(\s*:[^;{]*)?\s*\{',t)
    if not m: return None
    d=0
    for x in re.finditer(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/|[{}]',t[m.end()-1:],re.S):
        if x[0]=='{':d+=1
        elif x[0]=='}':
            d-=1
            if d==0:
                e=m.end()-1+x.end(); q=re.match(r'\s*;[ \t]*(//[^\n]*)?\n?',t[e:]); return m.start(),e+(q.end() if q else 0)
def swap_header(t,name,hdr,D):
    """the row's own model of a class goes, the shared header with the home's opt-ins comes"""
    r=class_span(t,name)
    if not r or not hdr: return None
    t2=t[:r[0]]+'#include "%s"\n'%hdr+t[r[1]:]
    t2=re.sub(r'(?m)^[ \t]*(class|struct)\s+'+re.escape(name)+r'\s*;[^\n]*\n','',t2)
    return add_defs(t2,D) or t2
def ins(t,k,txt): L=lines(t); return '\n'.join(L[:k]+[txt]+L[k:])
def body_span(t,line):
    """(start,end) char offsets of the function body incl. ctor init list, for a definition that starts at 1-based line"""
    L=lines(t); p=sum(len(x)+1 for x in L[:line-1]); m=re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/|[{}();:]|::',re.S)
    d=0;st=None;colon=None;seen=False
    for x in m.finditer(t,p):
        c=x[0]
        if st is None:
            if c=='(':d+=1;seen=True
            elif c==')':d-=1
            elif c==':' and d==0 and seen and colon is None: colon=x.start()
            elif c==';' and d==0: return None
            elif c=='{' and d==0:
                st=colon if colon is not None else x.start(); b=1;bs=x.start()
        else:
            if c=='{':b+=1
            elif c=='}':
                b-=1
                if b==0: return st,x.end(),bs
    return None
def find_def(t,line,name):
    L=lines(t); p=sum(len(x)+1 for x in L[:line-1]); m=re.compile(r'(?<![\w])'+re.escape(name).replace('operator','operator\\s*')+r'\s*(?=\()').search(t,p)
    if not m or t[p:m.start()].count('\n')>5: return None
    r=body_span(t[m.start():],1)
    if not r: return None
    # closing bracket of the parameter list, then what stands before the body (const, a comment)
    d=0;q=m.end()
    if name=='operator()': q=t.index('(',t.index(')',q)+1) if t[q:q+1]=='(' and False else q
    for x in re.finditer(r'//[^\n]*|/\*.*?\*/|[()]',t[q:],re.S):
        if x[0]=='(':d+=1
        elif x[0]==')':
            d-=1
            if d==0: q+=x.end();break
    return p,m.start(),q,m.start()+r[0],m.start()+r[1],m.start()+r[2]
def undef_local(t,line,name):
    """definition -> declaration, by its start line; a member defined outside its class is removed (the class declares it)"""
    r=find_def(t,line,name)
    if not r: return None
    p,n0,q,s,e,bs=r
    if t[:n0].rstrip().endswith('::'):
        st=p
        while st>0 and re.match(r'\s*template\b[^;{}]*$',t[t.rfind('\n',0,st-1)+1:st-1] or 'x'): st=t.rfind('\n',0,st-1)+1
        return t[:st]+t[e:].lstrip(' \t;')
    cv=' const' if re.match(r'\s*const\b',t[q:s]) else ''
    bol=max(t.rfind(c,0,n0) for c in '\n;{}')+1
    head=re.sub(r'\b(FABLE_FORCEINLINE|__forceinline|inline)\s+|__declspec\(noinline\)\s*','',t[bol:n0])
    return t[:bol]+head+t[n0:q]+cv+';'+t[e:]
def transplant(t,line,name,H):
    """parameters, initialisers and body as the landed row has them"""
    r=find_def(t,line,name)
    if not r: return None
    p,n0,q,s,e,bs=r; o=t.index('(',n0+len(name) if name=='operator()' else n0)
    return t[:o]+H['params']+' '+H['tail']+' '+H['body']+t[e:]
def deep(t,rd,hp,H,D,depth=4):
    """the landed row's text for the function AND for every inline helper it reaches that the holder models itself with another text"""
    J={}; todo=[(H[-1],D[-1])] ; seen=set(); nb=lambda x:re.sub(r'\bthis -> ','',x['body'])
    for lv in range(depth):
        nx=[]
        for hd,cd in todo:
            if cd is not None and cd['file']=='ROW' and nb(hd)!=nb(cd): J[(cd['line'],cd['name'])]=hd
            for nm in set(re.findall(r'~?\w+(?= \()|operator[^\w\s]+',hd['body']))|{hd['name']+'!'}:
                if nm in seen or nm.endswith('!'): continue
                seen.add(nm)
                hs=[x for x in hp['defs'] if x['name']==nm]; cs=[x for x in rd if x['name']==nm and x['file']=='ROW']
                for x in hs:
                    y=[c for c in cs if ident.nparams(c['params'])==ident.nparams(x['params']) and [re.sub(r'<.*','',q) for q in c['scope'][-1:]]==[re.sub(r'<.*','',q) for q in x['scope'][-1:]]]
                    if y: nx.append((x,y[-1]))
                    elif not cs: nx.append((x,None))
        todo=nx
    if len(J)<1 or list(J)==[(D[-1]['line'],D[-1]['name'])]: return None,''
    for (ln,nm),hd in sorted(J.items(),key=lambda q:-q[0][0]):
        t2=transplant(t,ln,nm,hd)
        if t2: t=t2
    return t,' '.join(nm for _,nm in J)
def std_span(t):
    r=[]
    for m in re.finditer(r'(?m)^[ \t]*namespace\s+std\s*\{',t):
        d=0
        for x in re.finditer(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/|[{}]',t[m.end()-1:],re.S):
            if x[0]=='{':d+=1
            elif x[0]=='}':
                d-=1
                if d==0: r.append((m.start(),m.end()-1+x.end())); break
    return r
def shared_std(t,n,D):
    R=std_span(t)
    if not R: return None
    h='stlport/fable_map.h' if '_Rb_tree' in n or '?$map@' in n or '?$set@' in n or '_Rb_tree' in t[R[0][0]:R[-1][1]] else 'stlport/fable_containers.h'
    for i,(s,e) in reversed(list(enumerate(R))): t=t[:s]+('#include "%s"'%h if i==0 and h not in t else '')+t[e:]
    t=re.sub(r'(?m)^[ \t]*(?:#pragma[^\n]*\n)?[ \t]*(?:__forceinline|FABLE_FORCEINLINE|inline)?\s*void\s*\*\s*(?:__cdecl\s+)?operator\s+new\s*\(\s*(?:unsigned int|size_t)[^,()]*,\s*void\s*\*[^)]*\)\s*(?:throw\(\)\s*)?\{[^{}]*\}[^\n]*\n?','',t)
    return add_defs(t,D) or t
HDR={}
def near(f,line,span=45):
    if f not in HDR: HDR[f]=open(f,encoding='utf-8',errors='replace').read().split('\n')
    L=HDR[f]; st=[]
    for l in L[:line]:
        if re.match(r'\s*#\s*if',l): st.append(l)
        elif re.match(r'\s*#\s*endif',l) and st: st.pop()
    t='\n'.join(st+[l for l in L[max(0,line-span):line+span] if re.match(r'\s*#\s*(if|elif)',l)])
    return [m for m in dict.fromkeys(re.findall(r'\bFABLE_\w+',t)) if m!='FABLE_FORCEINLINE' and not m.endswith('_H')]
def defs_of(t): return re.findall(r'^\s*#\s*define\s+(FABLE_\w+)\s*(?://.*)?$',t,re.M)
def gen(kind,note):
    return (kind,note if kind=='macro' else '')
def cands(a,t,n,h,o,r0,learn=(),maxn=12):
    I=T[n]; D=ident.find(r0[0],r0[1],n,I); hp=pp.get(h); H=ident.find(hp['defs'],hp['classes'],n,I); L=[]
    def add(kind,t2,note=''):
        if t2 and t2!=t: L.append((kind,t2,note))
    c=I[0][-1] if I[0] else ''
    hs=source(h); hd=defs_of(hs); hm=[d for d in hd if d not in defs_of(t)]
    nr=[]
    for d in D+H:
        if '/include/' in d['file'] and 'vc71' not in d['file']: nr+=near(d['file'],d['line'],25)
    for k in r0[1]+hp['classes']:
        if k['name']==c and '/include/' in k['file'] and 'vc71' not in k['file'] and not D: nr+=[x for x in near(k['file'],k['line'],60) if 'DTOR' in x or 'INLINE' in x]
    nr=[x for x in dict.fromkeys(nr) if x not in defs_of(t)]
    both=[x for x in hm if x in nr]
    shared=c and any(k['name']==c and k['file']!='ROW' for k in r0[1]) or (D and D[-1]['file']!='ROW')
    if shared or not c:
        for x in both[:3]: add('macro',add_defs(t,[x]),x)
        if len(both)>1: add('macro',add_defs(t,both),' '.join(both))
        if hm and hm!=both: add('macro',add_defs(t,hm),' '.join(hm))
    else:
        hdr=next((k['file'].split('rebuild/include/')[-1] for k in hp['classes'] if k['name']==c and 'rebuild/include/' in k['file']),None)
        if not hdr and os.path.exists(ROOT+'/rebuild/include/engine/%s.h'%c): hdr='engine/%s.h'%c
        if hdr:
            add('shared_header',swap_header(t,c,hdr,hm),hdr+' '+' '.join(hm))
            if hm: add('shared_header',swap_header(t,c,hdr,[]),hdr)
    if any(OPT.match(l) for l in lines(t)):
        if '$' not in n: add('pragma_after_includes',move_opt(a,t,o,'inc')); add('pragma_before_function',move_opt(a,t,o,'own'))
        else: add('row_end_reset',t.rstrip('\n')+'\n#pragma optimize("", on)\n')
    mem=re.sub(r'\W','',I[1]).upper()
    dm=[x for x in nr if x not in both and ('DECL' in x or 'CALLED' in x)]
    dm.sort(key=lambda x:-(mem in x.replace('_','')))
    for x in dm[:2]: add('macro',add_defs(t,[x]),x)
    for d in D:
        if d['file']=='ROW': add('declare_local',undef_local(t,d['line'],d['name']),'%s::%s'%(c,d['name']))
    if n.startswith(('??_G','??1')) and c:
        t2=t
        for d in sorted([x for x in r0[0] if x['file']=='ROW' and x['scope'] and re.sub(r'<.*','',x['scope'][-1])==c and x['name']==c],key=lambda x:-x['line']): t2=undef_local(t2,d['line'],c) or t2
        add('declare_local_ctors',t2,c)
    if n.startswith(('??_G','??1')) and c:
        sp=class_span(t,c)
        if sp:
            cb=t[sp[0]:sp[1]]; hb=[d for d in hp['defs'] if d['name']=='~'+c]; bd=hb[-1]['body'] if hb else '{ }'
            m=re.search(r'(?m)(virtual\s+)?~'+re.escape(c)+r'\s*\(\s*(void)?\s*\)\s*;',cb)
            if m:
                add('dtor_inline',t[:sp[0]+m.start()]+m[0][:-1].rstrip()+' '+bd+t[sp[0]+m.end():],'~%s() %s'%(c,bd[:60]))
                add('dtor_implicit',t[:sp[0]+m.start()]+t[sp[0]+m.end():],'~%s() left to the compiler'%c)
            else:
                m=re.search(r'(virtual\s+)?~'+re.escape(c)+r'\s*\(\s*(void)?\s*\)\s*\{[^{}]*\}',cb)
                if m: add('dtor_implicit',t[:sp[0]+m.start()]+t[sp[0]+m.end():],'~%s() left to the compiler'%c)
    sd=spec_decl(n)
    if sd:
        LL=lines(t); li=last_inc(LL); add('specialization_decl',ins(t,li+1,sd),sd)
        k=next((i for i,l in enumerate(LL) if re.match(r'\s*#\s*include\s*["<](stlport/|engine/CCountedPointer|engine/CDefPointer|engine/CArray|engine/CVectorMap)',l)),None)
        if k is not None and k!=li: add('specialization_decl',ins(t,k+1,sd),sd)
    sm=[x for x in nr if x not in both and x not in dm]
    sm.sort(key=lambda x:-((mem in x.replace('_',''))*2+('SIZE' in x)+('INLINE' in x)))
    for x in sm[:4]: add('macro',add_defs(t,[x]),x)
    for d in D:
        if d['file']=='ROW' and H: add('body_of_home',transplant(t,d['line'],d['name'],H[-1]),'%s::%s'%(c,d['name']))
    if D and D[-1]['file']=='ROW' and H:
        x,nt=deep(t,r0[0],hp,H,D); add('bodies_of_home',x,nt)
        if '@std@@' in n: add('shared_std',shared_std(t,n,hm),' '.join(hm)); 
        if '@std@@' in n and hm: add('shared_std',shared_std(t,n,[]),'')
    if learn:
        L2=[]
        for k,nt in learn:
            if k=='macro':
                x=add_defs(t,nt.split())
                if x: L2.append((k,x,nt))
            else: L2+=[y for y in L if y[0]==k][:2]
        L=L2+[y for y in L if y not in L2]
    return L[:maxn]
def run(a,verbose=False,only=None,learn=None,maxn=12,save=True):
    if not os.path.exists(opath(a)): return
    base=funcs(opath(a)); diff=COP[a] if only is None else {n:COP[a][n] for n in only}; o=own(a,base); t=source(a); st={n:'diff' for n in diff}; edits=[];tries=0;why={}
    if verbose: print(a,'own',o,len(diff))
    left=len(diff)
    for n,h in diff.items():
        if st[n] in('eq','gone'): continue
        seen=set(); r0=pp.parse(pp.pre(a,src=t)[0]); fails=[];fb=None
        for kind,t2,note in cands(a,t,n,h,o,r0,(learn or {}).get(CL.get((n,a)),()),maxn):
            if not t2 or t2==t or t2 in seen: continue
            seen.add(t2); tries+=1
            r=evaluate(a,t2,base,o,diff)
            k=0
            while r.err and kind=='shared_header' and k<6:
                m=re.search(r"error C(?:2011|2953|2952): '([^']+)'",r.err); sp=class_span(t2,m[1].split('::')[-1]) if m else None
                if not sp: break
                t2=t2[:sp[0]]+t2[sp[1]:]; k+=1; note+=' -'+m[1]; tries+=1; r=evaluate(a,t2,base,o,diff)
            if r.err: fails.append((kind,note[:80],'compile: '+re.sub(r'\s+',' ',(re.findall(r'error C\d+:[^\n]*',r.err) or [r.err[-100:]])[0])[:110])); continue
            better=r.left<left and r.state[n] in('eq','gone')
            if verbose: print('  ',n[:40],kind,note[:60],r.own,r.state[n],'chg',r.changed[:2],'add',r.added[:2],'left',r.left)
            if not better or not r.ok:
                fails.append((kind,note[:80],('own changes' if not r.own else 'still '+r.state[n] if r.state[n] not in('eq','gone') else 'others change: '+' '.join((r.changed+['+'+x for x in r.added])[:2])[:120]))); continue
            t=t2;left=r.left;st=r.state; edits.append(dict(kind=kind,note=note,for_=n,state=r.state[n],gone=r.gone)); break
        else: why[n]=fails
    if not save: return edits,st,why
    json.dump(dict(addr=a,own=o,edits=edits,state=st,why=why,tries=tries),open(ME+'/tmp/probe2/%s.json'%a,'w'))
    p='rebuild/src/compiled/'+CAT[a][0]; f=ME+'/diffs/%s.diff'%a
    if edits:
        s=''.join(x if x.endswith('\n') else x+'\n\\ No newline at end of file\n' for x in difflib.unified_diff(source(a).splitlines(True),t.splitlines(True),'a/'+p,'b/'+p)); open(f,'w').write(s)
    elif os.path.exists(f): os.unlink(f)
    return edits,st,why
if __name__=='__main__':
    for a in sys.argv[1:]:
        e,s,w=run(a,True,save=False); print(a,[(x['kind'],x['note'][:80],x['state']) for x in e],collections.Counter(s.values()))
        for n in s:
            if s[n] not in('eq','gone'): print('   LEFT',n[:70],w.get(n,[])[:20])
