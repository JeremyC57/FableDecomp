"""pk6.py KITDIR OUT ROW... : gate step 5 on objects already built (run in a tree that has the kit's tables): NEQ copies gained or changed, no-home copies gained or changed that the leaf reaches"""
import sys,os,subprocess,csv
from concurrent.futures import ThreadPoolExecutor
K,O,*rows=sys.argv[1:]; LT=os.environ['LT']
rd=lambda f: [l.rstrip('\r\n').split('\t') for l in open(K+'/'+f)] if os.path.exists(K+'/'+f) else []
new={r[0]:r[1] for f in('OWNERS.tsv','SELF_SYMBOLS.tsv') for r in rd(f) if len(r)>1}
old={}
for r in rd('RENAMED.tsv'):
    if len(r)>1: old.setdefault(r[1],r[0])
for r in rd('HEAD_LEAF.tsv'):
    if len(r)>1: old[r[0]]=r[1]
ch={}
if os.path.exists(K+'/TABLE_CHANGES.tsv'):
    for r in csv.DictReader(open(K+'/TABLE_CHANGES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
        if r['action']=='replace': o,n=r['symbol'].split(' -> '); ch[o]=n
debt={(r[0],r[1]) for r in rd('PK_DEBT.tsv') if len(r)>2}
obj=lambda a: '%s/lv/%s/%s/%s/%s.obj'%(O,a[:2],a[2:4],a,a)
def pk(o,a,leaf):
    r=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,a,'--leaf='+leaf,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True)
    if '# leaf' not in r.stdout: return None
    return [l.split('\t') for l in r.stdout.split('\n') if l and l[0]!='#' and '\t' in l]
def one(a):
    q=pk(obj(a),a,new[a]); h=None; ho='%s/own_head/%s.obj'%(O,a)
    if q is None: return ['NOT READ '+a]
    if os.path.exists(ho): h=pk(ho,a,old.get(a,new[a]))
    hn={ch.get(x[-1],x[-1]) for x in h or []}; w=[]
    for x in q:
        y=x[-1]; neq=x[0].startswith('NEQ'); nh=(x[0]=='NOADDR' or x[0].startswith('NOHOME_')) and x[4]=='pickany' and x[0]!='NOHOME_EQ' and 'y' in x[7:9]
        if neq and (a,y) in debt: w.append('  debt %s %s'%(a,y[:120])); continue
        if neq or nh: w.append([neq,y,x[2],y not in hn])
    s=[z[1] for z in w if isinstance(z,list) and not z[3]]
    if s:
        r=subprocess.run(['python3',LT+'/coordinator/kit/debt_changed.py',K,a,obj(a),ho,O+'/pk6'],input='\n'.join(s)+'\n',capture_output=True,text=True); c=set(r.stdout.split('\n'))
        if r.returncode: c=set(s)
        w=[z for z in w if not isinstance(z,list) or z[3] or z[1] in c]
    return [z if isinstance(z,str) else '%s %s %s %s %s'%('NEQ' if z[0] else 'REACHED, no home','gained' if z[3] else 'changed',a,z[2],z[1][:150]) for z in w]
os.makedirs(O+'/pk6',exist_ok=True); b=0
with ThreadPoolExecutor(int(os.environ.get('GATE_JOBS','2'))) as E:
    for r in E.map(one,rows):
        for l in r: print(l); b+=l[:2]!='  '
print('step 5 ahead: rows %d, stops %d'%(len(rows),b)); sys.exit(1 if b else 0)
