"""verify.py pick            : chooses the one text per edited row (del > fn > fix2), writes it to work/src (the tree the thin rows include) and rows/
verify.py run <from> <to>  : cl on every edited row and on every emitter that needs only the header edit, with the final overlay; work/ver/<addr>.pkl
verify.py list             : the rows run takes"""
import os,sys,re,pickle,glob,collections
import clp,ct,ren,rowfix2 as F
R=F.R; OUT=os.environ['S']+'/research/RS2/'
def territory(a):
    n=int(a,16); return 'C' if 0x980000<=n<0xc00000 or 0xcd0000<=n<0xf40000 else 'B' if a in LINES else ''
db,tr,slf,fin,LINES,d,tabs=ren.load()
def pick():
    P={}
    for k in ('fix2','fn','del'):
        for p in glob.glob(R+k+'/*.pkl'):
            z=pickle.load(open(p,'rb')); a=os.path.basename(p)[:8]
            if not z['ok']: continue
            if k!='fix2' and a not in d: continue
            src=open(ct.path(a),encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n')
            if k=='fix2' and z['text'].replace('\r\n','\n')==src: P[a]=('header',None,slf.get(a),z.get('notes'),''); continue
            new=slf.get(a)
            if k!='fix2': new=d[a][1]; new=new.replace('??_G','??_E') if '@@W' in new and new.startswith('??_G') else new
            if k=='fix2' and z.get('new'): new=z['new']
            P[a]=(k,z['text'],new,z.get('notes') or [],z.get('how',''))
    pickle.dump(P,open(R+'pick.pkl','wb'))
    for a,(k,t,new,no,how) in P.items():
        if t is None: continue
        q=R+'src/'+ct.path(a).split('/src/')[1]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='utf-8',errors='surrogateescape').write(t)
    print(collections.Counter(v[0] for v in P.values()))
if __name__=='__main__':
    if sys.argv[1]=='pick': pick(); sys.exit()
    P=pickle.load(open(R+'pick.pkl','rb')); L=sorted(P)
    if sys.argv[1]=='list': print(len(L)); sys.exit()
    os.makedirs(R+'ver',exist_ok=True); k=0
    for a in (sys.argv[2:] if len(sys.argv[2])==8 else L[int(sys.argv[2]):int(sys.argv[3])]):
        kind,t,new,no,how=P[a]
        if t is None: t=open(ct.path(a),encoding='utf-8',errors='surrogateescape',newline='').read()
        rc,msg,o=clp.compile(a,t,'ver')
        if rc: z=dict(rc=rc,own='',tabs={},msg=(re.search(r'.*error [^\n]*',msg) or [msg[-300:]])[0].strip()[-300:])
        else:
            ob=clp.L.Obj(open(o,'rb').read()); old=clp.L.Obj(open(f"{clp.S}/lanes/LK2/lp4/obj/{a}.obj",'rb').read()); tb=clp.tabs(ob)
            z=dict(rc=0,own=clp.own(a,ob,old,new),tabs={**clp.anytab(tb),**clp.tabjudge(a,tb)},msg='')
            if kind=='del' and how.startswith('thin'): z['tabs']={k2:v for k2,v in z['tabs'].items() if v!='not emitted'}
        z['good']=clp.good(z); k+=z['good']; pickle.dump(z,open(R+'ver/'+a+'.pkl','wb'))
        if not z['good']: print(a,kind,z['rc'],z['own'][:200],z['msg'][:200],[x for x in z['tabs'].items() if not x[1].startswith('right')][:2])
    print(sys.argv[2],k,flush=True)
