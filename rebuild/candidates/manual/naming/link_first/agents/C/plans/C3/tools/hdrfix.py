"""hdrfix.py [ROW..]: a PROVEN text that the gate's header policy stops (tmp/hdrwarn.tsv): the local model of the class goes, engine/<C>.h takes its place, with the macros that
guard the members the row declares. Compiled and proven again as in final.py. -> tmp/hdrfix.tsv (row, verdict, note); the better text in tmp/fin2/."""
import sys,os,time,itertools; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
import final as F, ext
from work import *
from respell import blank
I=W+'/rebuild/include/'
def guards(h,names):
    """per name: list of macro sets under which the header declares it"""
    st=[]; G={n:[] for n in names}
    for l in open(HOV+'/rebuild/include/'+h,encoding='latin1'):
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',l)
        if m:
            k,c=m[1],m[2]
            if k in('ifdef','if','ifndef'): st.append((k,set(re.findall(r'FABLE_RETAIL_\w+',c)) if k!='ifndef' and '!' not in c.split('defined')[0] else set()))
            elif k=='endif' and st: st.pop()
            elif st and k=='elif': st[-1]=(k,set(re.findall(r'(?<!!)defined\s*\(?\s*(FABLE_RETAIL_\w+)',c)))
            elif st: st[-1]=('else',set())
            continue
        z=re.sub(r'//.*','',l)
        for n in names:
            if re.search(r'(?<![\w~])%s\s*\('%re.escape(n),z) or n[0]=='~' and n in z: G[n].append(frozenset().union(*[s for _,s in st]) if st else frozenset())
    return G
def fix(a):
    p=T+'/tmp/fin/'+os.path.basename(src(ent,a)); t=open(p,encoding='latin1',newline='').read().replace('\r\n','\n'); warn=dict(RD('hdrwarn.tsv'))[a]; mac=[];inc=[];miss=[]
    for C,h in re.findall(r'SHARED_HEADER_AVAILABLE (\S+) \((\S+)\)',warn):
        t,d=ext.cut(t,C)
        body=' '.join(blank(b) for _,b in d); names=sorted({('~' if m[1] else '')+m[2] for m in re.finditer(r'(~?)\s*(\w+)\s*\([^()]*\)\s*(?:const)?\s*(?:=\s*0\s*)?[;{]',body)}-{C})
        G=guards(h,names)
        for n in names:
            if not G[n]: miss.append(C+'::'+n)
            else: mac+=sorted(min(G[n],key=len))
        inc.append(h)
    if miss: return 'member not in the shared header',', '.join(miss)[:200]
    top='FABLE_RETAIL_'+'X'; L=t.split('\n');k=0
    while k<len(L) and (not L[k].strip() or L[k].lstrip().startswith('//')): k+=1
    base=''.join('#define %s\n'%m for m in dict.fromkeys(mac) if not re.search(r'define %s\b'%m,t))+''.join('#include "%s"\n'%h for h in inc if '"%s"'%h not in t)
    t='\n'.join(L[:k]+[base.rstrip('\n')]+L[k:]) if base else t
    os.makedirs(T+'/tmp/fin2',exist_ok=True); q=T+'/tmp/fin2/'+os.path.basename(p); o1=T+'/tmp/fin2/%s.obj'%a; open(q,'w',encoding='latin1',newline='').write(t)
    if os.path.exists(o1): os.unlink(o1)
    ok,m=cc(q,o1,flags_of(ent[a]),root=HOV,toolset=ent[a].get('Compiler',''))
    if not ok: return 'compile error',' '.join(l for l in m.splitlines() if 'error' in l)[:300]
    XN2={(r[1],r[2]):(r[3],r[4]) for r in RD('edits.tsv')[1:] if r[0]==a}; done=[XN2[(u[1],u[2])] for u in RD('fuses.tsv') if u[0]==a and u[3]=='edited' and (u[1],u[2]) in XN2]
    if a in F.HR.R and len(F.HR.R[a])>2: return F.own(a,o1,done)
    return compare(a,head(a)[0],o1,done)
if __name__=='__main__':
    fn=T+'/tmp/hdrfix.tsv'; rows=sys.argv[1:] or [r[0] for r in RD('hdrwarn.tsv') if r[1]!='-']; fin=set() if sys.argv[1:] or not os.path.exists(fn) else {r[0] for r in RD('hdrfix.tsv')}; t0=time.time(); k=0
    todo=[a for a in rows if a not in fin]
    for a in todo:
        if time.time()-t0>40: break
        try: v,n=fix(a)
        except Exception as e: v,n='tool error',repr(e)
        k+=1; l='\t'.join([a,v,n.replace('\t',' ').replace('\n',' ')])
        if sys.argv[1:]: print(l[:400])
        else: open(fn,'a').write(l+'\n')
    print('left',len(todo)-k)
