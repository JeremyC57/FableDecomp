"""prove.py GROUP... : for each edits/<GROUP>.jsonl applies the edits to copies (tmp/out/<GROUP>), compiles landed and edited text of every row in it, and checks
 1 pairing: every section of the landed object has a partner in the new one with equal bytes, relocation offsets/types and selection, under one map old name -> new name
   (sections are matched in order; when the order moved, by name: verdict PROVEN-ORDER);
 2 retail: the row's own function equals Fable.exe outside relocations, and each changed name of it that is an input entry stands at the retail call target of that entry;
 3 closure: for each input entry of the row the used name is gone and the standing name is there (self entries: the row now defines the standing name).
Result lines go to tmp/prove.tsv (group row verdict closed note). Entry decisions come from tmp/decide.json {index: standing name}; groups/<GROUP>.txt is not needed."""
import json,struct,subprocess,shutil
from common import *
import trial as TR
def coff(p):
    b=open(p,'rb').read();ns,_,ps,n=struct.unpack_from('<HIII',b,2);st=ps+18*n
    nm=lambda x:b[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0] if x[:4]==b'\0\0\0\0' else x.rstrip(b'\0')
    sy={};i=0;sel={}
    while i<n:
        o=ps+18*i;v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8);sy[i]=dict(name=nm(b[o:o+8]).decode('latin1'),sec=s,val=v,cls=c)
        if c==3 and a and v==0 and s>0:sel.setdefault(s,b[o+18+14])
        i+=1+a
    F=[]
    for j in range(ns):
        h=20+40*j;sz,po,rl,_,nr=struct.unpack_from('<IIIIH',b,h+16);fl=struct.unpack_from('<I',b,h+36)[0];N=b[h:h+8].rstrip(b'\0').decode('latin1')
        if N.startswith(('.debug','.drectve')):continue
        rel=[struct.unpack_from('<IIH',b,rl+10*k) for k in range(nr)]
        ext=[(q['val'],q['name']) for q in sy.values() if q['sec']==j+1 and q['cls']==2]
        F.append(dict(name=N,data=b[po:po+sz] if po else b'\0'*0,size=sz,rel=[(o,t,sy[x]['name'],sy[x]['cls'],sy[x]['val']) for o,x,t in rel],sel=sel.get(j+1) if fl&0x1000 else None,ext=ext))
    return F,{q['name'] for q in sy.values() if q['cls']==2}
def same(f,g,M,own=False):
    if own:g=dict(g,sel=f['sel'])
    if (f['name'],f['size'],f['sel'],len(f['rel']),len(f['ext']))!=(g['name'],g['size'],g['sel'],len(g['rel']),len(g['ext'])):return 'size/sel/count of %s (%s): %d %d'%(f['name'],f['ext'][:1],f['size'],g['size'])
    if f['data']!=g['data']:return 'bytes of %s'%(f['ext'][:1] or f['name'])
    P=[(a[1],b[1],a[0]==b[0]) for a,b in zip(f['ext'],g['ext'])]+[(a[2],b[2],a[:2]==b[:2]) for a,b in zip(f['rel'],g['rel'])]
    for o,n,k in P:
        if not k:return 'relocation shape in %s'%(f['ext'][:1])
        if o.startswith('$') and n.startswith('$') or o[:1]=='.' or o==n and o.startswith('__'):
            continue
        if o!=n and (o.startswith(('__real@','??_C@')) or n.startswith(('__real@','??_C@'))):return 'constant %s became %s'%(o[:60],n[:60])
        if M.setdefault(o,n)!=n:return 'name %s stands for %s and %s'%(o[:70],M[o][:70],n[:70])
    return ''
def pair(A,B,hint,ow=None):
    M={}
    if len(A)==len(B):
        e=next((x for x in (same(f,g,M) for f,g in zip(A,B)) if x),'')
        if not e:return M,'PROVEN',''
    else:e='%d sections against %d'%(len(A),len(B))
    M={};D={}
    for g in B:D.setdefault(g['ext'][0][1] if g['ext'] else (g['name'],g['data'],g['size']),[]).append(g)
    lone=[];dif=[]
    for f in A:
        k=f['ext'][0][1] if f['ext'] else (f['name'],f['data'],f['size']);k=hint.get(k,k) if f['ext'] else k
        if not D.get(k):lone.append((str(k)[:90],f));continue
        g=D[k].pop(0);m=dict(M);x=same(f,g,m,bool(ow) and any(n==ow for _,n in f['ext']))
        if x:dif.append((x,f,g))
        else:M.update(m)
    left=[g for v in D.values() for g in v]
    if not(lone or left or dif):return M,'PROVEN-ORDER',e[:120]
    return M,'COPIES',(lone,dif,left)
def retail(F,own,va):
    """(ok, {symbol: retail target}) of the function own"""
    b=exe()
    for f in F:
        for v,n in f['ext']:
            if n==own and f['name'].startswith('.text'):
                nx=min([x for x,_ in f['ext'] if x>v]+[f['size']]);d=bytearray(f['data'][v:nx]);r=bytearray(b[va-0x400000:va-0x400000+len(d)]);T={}
                for o,t,s,c,sv in f['rel']:
                    if v<=o<nx:
                        ad=struct.unpack_from('<i',d,o-v)[0];x=struct.unpack_from('<i',r,o-v)[0];T.setdefault(s,set()).add(((va+o-v+4+x-ad) if t==0x14 else x-ad)&0xffffffff);d[o-v:o-v+4]=r[o-v:o-v+4]=b'\0\0\0\0'
                while d and d[-1] in(0x90,0xcc):d.pop();r.pop()
                return d==r,T
    return None,{}
_e=[]
HOME={}
REUSE='--reuse' in sys.argv     # take the object of an earlier run when the text differs in its Leaf line alone
STRIP=lambda b:re.sub(rb'^// Leaf:[^\n]*\n?',b'',b,flags=re.M).replace(b'\r',b'')
def exe():
    if not _e:_e.append(open(os.environ['FABLE_EXE'],'rb').read())
    return _e[0]
def prove(g,a,new,dec,hint):
    T=ME+'/tmp/p/';os.makedirs(T,exist_ok=True);fl,kv=TR.flags(a);o=T+a+'_o';n=T+a+'_'+g
    c1=os.path.dirname(ME)+'/C1/obj/head/'+a          # C1's object of the same landed text (read only)
    if not os.path.exists(o+'.obj') and os.path.exists(c1+'.obj') and open(c1+'.cpp','rb').read()==open(src_index()[a],'rb').read():shutil.copy(c1+'.obj',o+'.obj')
    if not os.path.exists(o+'.obj'):
        shutil.copy(src_index()[a],o+'.cpp')
        if TR.cc(o+'.cpp',o+'.obj',fl):return 'HEAD-FAILS',[],''
    ru=REUSE and os.path.exists(n+'.obj') and os.path.exists(n+'.cpp') and STRIP(open(n+'.cpp','rb').read())==STRIP(open(new,'rb').read())
    if not ru:shutil.copy(new,n+'.cpp')
    if not ru and os.path.exists(n+'.obj'):os.remove(n+'.obj')
    if not ru and TR.cc(n+'.cpp',n+'.obj',fl,os.environ.get('FABLE_TRIAL_INC')):return 'COMPILE',[],open(n+'.obj.log',errors='replace').read()[-300:].replace('\n',' ')
    A,ra=coff(o+'.obj');B,rb=coff(n+'.obj');M,v,e=pair(A,B,hint,own(a))
    ow=own(a);ok,Tg=retail(A,ow,int(a,16));nw=hint.get(ow) or M.get(ow,ow);ok2,Tn=retail(B,nw,int(a,16))
    notes=[];added=[]
    if v=='COPIES':
        lone,dif,left=e;bad=[]
        for x,f,g in dif:
            nm=f['ext'][0][1] if f['ext'] else f['name'];nn=g['ext'][0][1] if g['ext'] else ''
            if nm==ow or nn==nw:bad.append('OWN FUNCTION: '+x);continue
            h=HOME.get(nn);r1=retail([g],nn,int(h,16))[0] if h else None;r0=retail([f],nm,int(h,16))[0] if h else None
            notes.append('copy %s: %s; retail home %s: landed copy %s, new copy %s'%(nn[:70],x[:60],h,r0,r1))
            if r1 is not True:bad.append('copy '+nn[:80])
        for k,f in lone:
            if any(n==ow for _,n in f['ext']):continue
            notes.append('gone: '+k)
        for g in left:
            nn=g['ext'][0][1] if g['ext'] else g['name']
            if nn==nw:continue
            h=HOME.get(nn);r1=retail([g],nn,int(h,16))[0] if h else None;h and notes.append('added: %s home %s equal %s'%(nn[:90],h,r1)) or added.append(nn)
            if h and r1 is False:bad.append('added copy '+nn[:80])
        if added:notes.append('%d added COMDATs without a landed home'%len([x for x in added if not HOME.get(x)]))
        v='CHECK' if bad else 'PROVEN-COPIES';notes=bad+notes
    elif e:notes.append(e)
    if not ok2:notes.insert(0,'own function %s %s retail (landed %s)'%(nw[:80],'not found against' if ok2 is None else 'differs from',ok));v='RETAIL' if ok else v
    C=[];D=inp()
    for i,d in enumerate(D):
        if i not in dec:continue
        N=dec[i]
        if d['addr']==a:
            if d['landed']!=N:
                if N in rb and N in [x for f in B for _,x in f['ext']]:C.append(i)
                else:notes.append('#%d own name is %s'%(i,nw))
        if a in d['rows'].split() and d['used']!=N and d['used'] in ra:
            if d['used'] in rb and any(x[2]==d['used'] for f in B for x in f['rel']):notes.append('#%d used name still there'%i)
            elif N not in rb:notes.append('#%d standing name not reached: %s'%(i,M.get(d['used'])))
            else:
                t=Tn.get(N)
                if t and t!={int(d['addr'],16)}:notes.append('#%d RETAIL TARGET %s'%(i,t))
                else:C.append(i)
    for s,q in (Tn or {}).items():                      # every name of the own function: one retail address, and its landed home's when it has one
        if s[:1] not in '?_' or s.startswith(('__real@','??_C@')) or s in (Tg or {}):continue
        h=HOME.get(s)
        if len(q)>1:notes.append('RETAIL TARGET of %s: %s'%(s[:80],['%08x'%x for x in q]))
        elif h and q!={int(h,16)}:notes.append('RETAIL TARGET of %s is %08x, home %s'%(s[:80],min(q),h))
    if any('RETAIL TARGET' in x for x in notes):v='WRONG-TARGET'
    return v,C,' | '.join(notes)
if __name__=='__main__':
    dec={int(k):v for k,v in json.load(open(ME+'/tmp/decide.json')).items()};D=inp()
    HOME.update({s:x for x,s in selfs().items()});HOME.update({dec[i]:d['addr'] for i,d in enumerate(D) if i in dec})
    args=[x for x in sys.argv[1:] if x!='--reuse'];only=set()
    if '--only' in args:i=args.index('--only');only=set(args[i+1].split(','));del args[i:i+2]
    for g in args:
        E=[json.loads(l) for l in open(ME+'/edits/%s.jsonl'%g)];out=ME+'/tmp/out/'+g
        if subprocess.run(['python3','tools/apply_edits.py',W,'edits/%s.jsonl'%g,'--out',out],stdout=subprocess.DEVNULL if not only else None).returncode:print(g,'edits refused');continue
        hint={};H2={};[hint.setdefault(D[i][k],v) for i,v in dec.items() for k in('landed','used') if D[i][k]!=v]
        for m in (json.load(open(ME+'/tmp/%s.names.json'%g)) if os.path.exists(ME+'/tmp/%s.names.json'%g) else []):H2.setdefault(m[0],{})[m[1]]=m[2]
        for a in sorted({e['row'] for e in E}):
            if only and a not in only:continue
            v,C,nt=prove(g,a,out+'/'+os.path.basename(src_index()[a]),dec,dict(hint,**H2.get(a,{})));print(g,a,v,'closes',C,nt[:500]);sys.stdout.flush()
            open(ME+("/tmp/selftest.tsv" if g[0] in "ZQ" else "/tmp/prove.tsv"),"a").write('\t'.join([g,a,v,','.join(map(str,C)),nt.replace('\t',' ').replace('\n',' ')])+'\n')
