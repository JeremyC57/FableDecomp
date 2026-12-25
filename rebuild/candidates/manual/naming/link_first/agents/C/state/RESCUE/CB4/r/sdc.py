"""sdc.py ROWSFILE SYMBOL HOMEOBJ: compiles each landed row from wt_coord and compares its copy of SYMBOL with the home's (bytes and relocation names); used = a relocation outside the copy's own section"""
import sys,os,re,subprocess,hashlib
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'; W=S+'wt_coord'; os.chdir(W); LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator',LT+'/coordinator/kit',LT]; from objeq_rename import coff; import census_pairs as CP
ent=CP.catalog('.'); sym=sys.argv[2]; os.makedirs(L+'homeobj',exist_ok=True)
def one(o):
    q,y=coff(o)
    for i,v in y.items():
        if v['name']==sym and v['sec']>0:
            s=q[v['sec']-1]; r=tuple((x[0],y[x[1]]['name']) for x in s['rel']); used=any(y[x[1]]['name']==sym for k,z in enumerate(q) if k!=v['sec']-1 and not str(z['name']).startswith('.debug') for x in z['rel'])
            return s['raw'].rstrip(b'\xcc').hex(),r,used
h=one(sys.argv[3]); print('home',h); n=0
for a in open(sys.argv[1]).read().split():
    o=L+f'homeobj/{a}.obj'
    if not os.path.exists(o):
        fl=[f for f in (ent[a].get('CompilerFlags') or '').split() if f not in('none','(none)','/O2','/Oy','/W3')]
        subprocess.run(['timeout','90','nice','-n','19','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[a]['Source'],o]+fl,capture_output=True)
    if not os.path.exists(o): print('NOOBJ',a); continue
    n+=1; c=one(o)
    if c: print('EQ' if c[:2]==h[:2] else 'DIFF',a,len(c[0])//2,'USED' if c[2] else 'unused',hashlib.sha1(bytes.fromhex(c[0])+repr(c[1]).encode()).hexdigest(),c[0] if c[:2]!=h[:2] else '',flush=True)
print('SDCDONE',n,'objects')
