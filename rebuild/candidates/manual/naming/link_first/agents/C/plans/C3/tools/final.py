#!/usr/bin/env python3
"""final.py [ROW..|next|blast HEADER.. ]: the whole change at once. Each row: landed text -> scripted edits (tmp/edits.tsv) -> written edits (handrows.py), compiled against
the overlay headers (tmp/hov), compared with the landed object as work.py does.  Results tmp/final.tsv (row, verdict, note), tmp/fuses.tsv (row, entry, dir, state, op).
For a deleting destructor written as an include of its constructor row the comparison is own function against retail + every name at its target."""
import sys,os,re,time,json,collections,shutil
sys.dont_write_bytecode=True; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
import work as K, handrows as HR
from work import *
FX=json.load(open(T+'/tmp/facts3.json')); XN={int(r[0]):(r[4],r[5]) for r in RD('decide.tsv')[1:] if r[1]=='use'}
HDRI={14,16,120,121,122,124}; HAW={(c['a'],e['i']) for e in FX for c in e['callers'] if c['aw']=='hdr'}
def own(a,o1,want):
    f1=funcs(o1); va=int(a,16); me=[(n,)+vs_retail(f,va,X_)[1:] for n,f in f1.items() if not vs_retail(f,va,X_)[0] and len(f[0])>4]
    me=[m for m in me if m[0]==FIN.get(a)] or me
    if not me: return 'no function equals retail',''
    n,tg=me[0]; bad=[]
    for s,t in list(tg.items())+[(n,{va})]:
        h='%08x'%min(t); w=FIN.get(h)
        if w and w!=s: bad.append('%s at %s should be %s'%(s[:70],h,w[:70]))
    return ('worse','; '.join(bad)) if bad else ('PROVEN','own function equals retail, all names stand')
rnd=1
def go(a,E):
    o0,m=head(a); U=[]
    if not o0: return 'HEAD does not compile',m[-150:],[],None
    F,sy=coff(o0); st={}
    for y in sy.values():
        if y['cls']==2: st[y['name']]='defined' if y['sec']>0 or st.get(y['name'])=='defined' else 'external'
    t=t0=text(a); done=[]; hr=HR.R.get(a); hw=set(hr[1]) if hr else set(); mode=''
    for i,d,x,n in E:
        s=st.get(x)
        if i in hw: continue
        if s is None: U.append((i,d,'absent','the object has no such name')); continue
        if d=='use' and i in HDRI and (a,i) in HAW: U.append((i,d,'edited','shared header')); done.append((x,n)); continue
        if d!='self' and s=='defined': U.append((i,d,'own copy','the object defines it (compiler-made or inline pick-any copy)')); continue
        try:
            q=None
            if d=='use' and re.match(r'\?\?1(CCharString|CWideString|CBaseClass)@@',n): q,why=RC.edit(t,x,n)
            if q: t=q; op='realcall'
            else: t,ops=RS.edit(t,x,n,d=='self',PL.D,PL.isns); op=' | '.join(ops)
            U.append((i,d,'edited',op)); done.append((x,n))
        except Exception as e: U.append((i,d,'no script',str(e).replace('\n',' ')[:200]))
    if hr:
        try: t=HR.apply(a,t)
        except AssertionError as e: return 'written edit does not fit',repr(e)[:200],U,None
        mode=hr[2] if len(hr)>2 else ''
        for i in hr[1]:
            dirs=[(d,x,n) for j,d,x,n in E if j==i] or [('use',)+XN[i]]
            for d,x,n in dirs: U.append((i,d,'edited','written')); done.append((x,n))
    if not done: return 'no edit','',U,None
    os.makedirs(T+'/tmp/fin',exist_ok=True); p=T+'/tmp/fin/'+os.path.basename(src(ent,a)); open(p,'w',encoding='latin1',newline='').write(t); o1=T+'/tmp/fin/%s.obj'%a
    if os.path.exists(o1): os.unlink(o1)
    ok,m=cc(p,o1,flags_of(ent[a]),root=HOV,toolset=ent[a].get('Compiler',''))
    if not ok: return 'compile error',' '.join(l for l in m.splitlines() if 'error' in l)[:300] or m[-120:],U,t
    v,n=own(a,o1,done) if mode=='own' else compare(a,o0,o1,done)
    left=[k for k,u in enumerate(U) if u[2]=='no script']
    if v=='PROVEN' and left and mode!='own' and rnd<3:      # names that an edit above has changed already: read them from the new object
        M=PR.objmap(o0,o1)[0] or copies(o0,o1)[0]; EX={(i,d):(x,n2) for i,d,x,n2 in E}; t2=t; dn=list(done); U2=list(U); ch=0; new=[M.get(EX[(U[k][0],U[k][1])][0]) for k in left]
        PL.DEM.update(demangle([z for z in new if z and z not in PL.DEM]))
        for k,x1 in zip(left,new):
            i,d=U[k][:2]; x,n2=EX[(i,d)]
            if not x1: continue
            if x1==n2: U2[k]=(i,d,'edited','follows from another edit of the row'); dn.append((x,n2)); ch+=1; continue
            if x1==x: continue
            try: t2,ops=RS.edit(t2,x1,n2,d=='self',PL.D,PL.isns); U2[k]=(i,d,'edited',' | '.join(ops)); dn.append((x,n2)); ch+=2
            except Exception as e: U2[k]=(i,d,'no script','after the other edits (%s): %s'%(x1[:80],str(e)[:150].replace('\n',' ')))
        if ch:
            if ch==1 and t2==t or t2==t: return v,n,U2,t
            shutil.copy(p,p+'.r%d'%rnd); shutil.copy(o1,o1+'.r%d'%rnd); open(p,'w',encoding='latin1',newline='').write(t2); os.unlink(o1)
            ok,m=cc(p,o1,flags_of(ent[a]),root=HOV,toolset=ent[a].get('Compiler',''))
            v2,nn=compare(a,o0,o1,dn) if ok else ('compile error',' '.join(l for l in m.splitlines() if 'error' in l)[:200])
            if v2=='PROVEN': return v2,nn,U2,t2
            shutil.copy(p+'.r%d'%rnd,p); shutil.copy(o1+'.r%d'%rnd,o1)
            return v,n,[u if u[2]!='edited' or U[k][2]=='edited' else (u[0],u[1],'no script','second round: %s %s'%(v2,nn[:150])) for k,u in enumerate(U2)],t
        return v,n,U2,t
    return v,n,U,t
if __name__=='__main__':
    P=edits()
    for a in HR.R: P.setdefault(a,[])
    if sys.argv[1]=='blast':
        import incl
        rows=[l.strip() for l in open(sys.argv[2][1:])] if sys.argv[2][0]=='@' else sorted(set().union(*[incl.includers(h) for h in sys.argv[2:]])); fn=T+'/tmp/blast.tsv'; fin={l.split('\t')[0] for l in open(fn)} if os.path.exists(fn) else set(); t0=time.time(); todo=[a for a in rows if a not in fin and a not in HR.R]
        for a in todo:
            if time.time()-t0>34: break
            o0,m=head(a); o1=T+'/tmp/bl.obj'
            if os.path.exists(o1): os.unlink(o1)
            if not o0: v,n='HEAD does not compile',''
            else:
                ok,m=cc(src(ent,a),o1,flags_of(ent[a]),root=HOV,toolset=ent[a].get('Compiler',''))
                if not ok: v,n='compile error',m[-200:].replace('\n',' ')
                else:
                    M,e=PR.objmap(o0,o1); cn=''
                    if e:
                        M,e,cn=copies(o0,o1); eq=lambda o: any(not vs_retail(f,int(a,16),X_)[0] for f in funcs(o).values())
                        if not e and eq(o0) and not eq(o1): e='own function changed its code'
                    ch=['%s -> %s'%z for z in M.items() if z[0]!=z[1]]; v,n=('differs',e) if e else ('names','; '.join(ch)+cn) if ch else ('copies',cn) if cn.strip(' |copies:') else ('same','')
            open(fn,'a').write('\t'.join([a,v,n])+'\n')
        print('left',len([1 for a in rows if a not in HR.R])-len({l.split('\t')[0] for l in open(fn)}&set(rows))); sys.exit()
    fin={l[0] for l in RD('final.tsv')} if os.path.exists(T+'/tmp/final.tsv') else set(); t0=time.time(); nx=sys.argv[1]=='next'
    todo=[a for a in P if a not in fin] if nx else sys.argv[1:]; k=0
    for a in todo:
        if nx and time.time()-t0>34: break
        try: v,n,U,t=go(a,P.get(a,[]))
        except Exception as e: v,n,U='tool error',repr(e),[]
        n=n.replace('\t',' ').replace('\n',' '); k+=1
        if nx: open(T+'/tmp/final.tsv','a').write('\t'.join([a,v,n])+'\n'); open(T+'/tmp/fuses.tsv','a').writelines('\t'.join([a]+[str(z) for z in u])+'\n' for u in U)
        else: print(a,v,'|',n[:400]); [print('    ',*[str(z)[:160] for z in u]) for u in U]
    print('left',len(todo)-k)
