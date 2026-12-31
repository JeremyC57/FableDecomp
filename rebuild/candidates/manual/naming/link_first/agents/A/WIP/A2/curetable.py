"""curetable.py [ROW...] : the cure table for used copies that differ from their home (main, 2026-12-23): tries settings of '#pragma optimize' in the row's text, edits nothing.
Scope: research/used_copies/USED_COPIES.tsv, references_in_object > 0, "not in retail" or "shape only", without ~CSpawnedFuncBase. Order: differs, not decided, same.
A setting is two letters: the state in which the headers are read (inline functions take it where they are defined) and the state at the end of the file (templates take that one):
  k as the row has it, d the command line's, s size, t speed, f size with frame pointer. The row's own code keeps its state.
First the first letter is chosen, then the second. A setting counts only when the own function and every class table (??_7) are byte for byte and name for name the same and no landed copy that was as at its home gets worse.
A pair is cured when the copy has the bytes and relocation names of the home's own landed object (or is gone from the object). Other landed copies are compared with Fable.exe at their home (samebytes.check).
A star behind a home that is not cured: the copy has the home's bytes, only a name in it is another one. Output $L/cure/CURE.tsv (appended row by row, a second start goes on), $L/cure/progress.txt every 100 rows. One compile at a time, objects deleted."""
import os,sys,re,struct,subprocess,json,collections,time
sys.path.insert(0,os.environ['KEEP']); A_=sys.argv[1:]; sys.argv[1:]=[]
import trycure as T, samebytes as SB
HC=SB.HC; L=os.environ['L']; D=L+'/cure'; os.makedirs(D+'/o',exist_ok=True); ent=T.ent
T.ST['f']=T.RESET+'#pragma optimize("y", off)\n#pragma optimize("s", on)\n'
P=collections.defaultdict(list); O_=['differs','not decided','same']
for l in list(open(L+'/used_copies.tsv'))[1:]:
    q=l.rstrip('\n').split('\t')
    if len(q)>6 and q[6].isdigit() and int(q[6])>0 and q[4].startswith(('not in retail','shape only')) and 'CSpawnedFuncBase@' not in q[2]: P[q[1]].append((q[0],q[2],q[3]))
def change(s,v):
    if v[0]!='f': return T.change(s,v)
    t=T.change(s,'s'+v[1]); return t and t.replace('#pragma optimize("s", on)\n','#pragma optimize("y", off)\n#pragma optimize("s", on)\n',1)
nn=lambda x:re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',x)
def read(p):
    """object -> own class tables, pick-any functions: name -> (bytes, relocations by name; for private data its bytes)"""
    o=HC.Obj(p); F={}; V={}
    for nm,v,sc,ty,cl in o.sym.values():
        if sc<=0 or not nm.startswith('?') or v!=0 and not nm.startswith('??_7'): continue
        s=o.sec[sc-1]; vt=nm.startswith('??_7')
        if not vt and not s[9]&0x20: continue
        c=bytearray(o.d[s[4]:s[4]+s[3]]) if s[4] else bytearray(); r=[]
        for k in range(s[7]):
            a,si,t=struct.unpack_from('<IIH',o.d,s[5]+10*k); n2,sv,ss,_,_=o.sym[si]; n=nn(n2)
            if re.match(r'\$|__real|\?\?_C@|_\$',n) and ss>0:
                z=o.sec[ss-1]; n='='+o.d[z[4]+sv:z[4]+z[3]].hex()[:400] if z[4] and not z[9]&0x20 else '$'
            r.append((a,t,n))
        while c and c[-1] in(0xcc,0x90) and not vt: c.pop()
        (V if vt else F)[nn(nm)]=(bytes(c),tuple(r),o.sel.get(sc))
    return F,V
HO={}; BASE=subprocess.run(['git','rev-parse','HEAD'],capture_output=True,text=True).stdout.strip()
def text(kv):      # the landed text, not the tree's: a kit build may stand in the tree
    return subprocess.run(['git','show',BASE+':rebuild/src/compiled/'+kv['Source']],capture_output=True).stdout.decode('utf-8','surrogateescape').replace('\r\n','\n')
def comptext(s,o,kv):
    n=o[:-4]+'.cpp'; open(n,'w',errors='surrogateescape').write(s); return T.comp(n,o,kv)
def home(h):
    if h not in HO:
        kv=ent.get(h); f=D+"/o/h%d.obj"%os.getpid(); r=kv and comptext(text(kv),f,kv); HO[h]=read(f)[0] if r is True else {}
    return HO[h]
AT={n:next(iter(a)) for n,a in SB.AT.items() if len(a)==1}
def own(a,s):
    m=re.search(r"^// Leaf: (\?\S+)",s,re.M); z=T.SELF.get(a) or ""; return z if m and z.startswith(m[1]) else (m and m[1]) or z      # a Leaf line that is only the start of the symbol: the full name
def rate(p,F): return {n:SB.check(p,AT[n],n)=='SAME' for n,x in F.items() if x[2]==2 and n in AT}
def row(a):
    kv=ent.get(a)
    if not kv: return [a,'','no catalog line']
    s=text(kv); f=own(a,s); o=D+'/o/r.obj'
    if comptext(s,o,kv) is not True: return [a,'','HEAD does not compile']
    F0,V0=read(o); R0=rate(o,F0); W=[(h,g,b) for h,g,b in P[a]]
    st=lambda F,g,h: g not in F or F[g][:2]==home(h).get(g,(0,0))[:2]
    pre=[x for x in W if st(F0,x[1],x[0])]; todo=[x for x in W if x not in pre]
    if f not in F0: return [a,'','own function not read']
    if not todo: return [a,'','no used copy differs any more: %d'%len(pre)]
    size='"s"' in ''.join(re.findall(r'^#pragma optimize.*',s,re.M)) or re.search(r'/O[1s]',kv.get('CompilerFlags','')); done={}
    def go(v):
        if v in done: return done[v]
        t=change(s,v); r=None
        if t is not None:
            q=D+'/o/n.obj'
            if comptext(t,q,kv) is True:
                F,V=read(q); R=rate(q,F); cur=[x for x in todo if st(F,x[1],x[0])]; bad=[x for x in todo if x not in cur]
                worse=[n for n in R0 if R0[n] and not R.get(n,True)]+[n for n in R if n not in R0 and not R[n]]; better=[n for n in R0 if not R0[n] and R.get(n,True)]
                lost=[x for x in pre if not st(F,x[1],x[0])]; nohome=[n for n in F if n not in AT and n in F0 and F[n][2]==2 and F[n][:2]!=F0[n][:2]]+[n for n in F if n not in F0 and n not in AT]
                r=dict(v=v,own=F.get(f,(0,))[:2]==F0[f][:2],vt=V==V0,cur=cur,bad=[(x[0]+('*' if x[1] in F and F[x[1]][0]==home(x[0]).get(x[1],(0,))[0] else ''),)+x[1:] for x in bad],worse=worse,better=better,lost=lost,nohome=nohome,same=len(R)-len(worse)-len(better))
        done[v]=r; return r
    ok=lambda r: r and r['own'] and r['vt'] and not r['worse'] and not r['lost']
    key=lambda r:(len(r['cur']),-len(r['nohome']))
    best=None; one='dtsf' if size else 'sftd'
    for h in one:
        r=go(h+'k')
        if ok(r) and r['cur'] and (best is None or key(r)>key(best)): best=r
    base=best['v'][0] if best else 'k'
    for h in dict.fromkeys([base,'k']):
        for e in one:
            if best and not best['bad']: break
            r=go(h+e)
            if ok(r) and r['cur'] and (best is None or key(r)>key(best)): best=r
    if best is None and not any(done.values()): return [a,'','no setting compiles']
    if best is None:
        why=[r for r in done.values() if r and r['cur']]; w='; '.join('%s cures %d but %s'%(r['v'],len(r['cur']),', '.join(x for x,c in (('own function changes',not r['own']),('class table changes',not r['vt']),('worse: %d'%len(r['worse']),r['worse']),('spoils %d pairs'%len(r['lost']),r['lost'])) if c)) for r in why[:4])
        return [a,'','none'+(': '+w if w else ''),'0',str(len(todo)),'','','','',' '.join(x[0]+('*' if F0[x[1]][0]==home(x[0]).get(x[1],(0,))[0] else '') for x in todo)]
    r=best; return [a,r['v'],'cure',str(len(r['cur'])),str(len(r['bad'])),str(len(r['better'])),str(r['same']),'0',str(len(r['nohome'])),' '.join(x[0] for x in r['bad']),' '.join(x[0] for x in r['cur']),' '.join(r['nohome'])]
if __name__=='__main__':
    out=D+'/CURE.tsv'; H='row\tsetting\tresult\tpairs_cured\tpairs_not_cured\tother_landed_better\tother_landed_equal\tother_landed_worse\tunlanded_copies_changed\thomes_not_cured\thomes_cured\tunlanded_names'
    if A_:
        for a in A_: print('\t'.join(row(a))[:600])
        sys.exit()
    if not os.path.exists(out): open(out,'w').write(H+'\n')
    have={l.split('\t')[0] for l in open(out)}; al=sorted(P,key=lambda a:(min(O_.index(x[2]) for x in P[a]),a)); t0=time.time(); n=0
    for a in al:
        if a in have: continue
        try: r=row(a)
        except Exception as e: r=[a,'','ERROR '+repr(e)[:150]]
        open(out,'a').write('\t'.join(r)+'\n'); n+=1
        if n%100==0:
            Q=[l.split('\t') for l in open(out)][1:]; open(D+'/progress.txt','a').write('%s %d of %d rows, %d with a cure, %d pairs cured, %.0f s\n'%(time.strftime('%H:%M'),len(Q),len(al),sum(q[2]=='cure' for q in Q),sum(int(q[3]) for q in Q if q[2]=='cure'),time.time()-t0))
    open(D+'/progress.txt','a').write('END %s\n'%time.strftime('%H:%M'))
