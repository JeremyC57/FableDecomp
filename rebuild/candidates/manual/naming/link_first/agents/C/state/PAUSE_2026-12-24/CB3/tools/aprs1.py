# aprs1.py KIT: applies the edits of in/KIT/EDITS.tsv to the worktree; a row whose edits do not all fit is restored and listed
import sys,os,csv,subprocess,collections,shutil,re
sys.path.insert(0,os.environ['N']); import census_pairs as CP
ent=CP.catalog('.'); D=os.environ['L']+'/in/'+sys.argv[1]; E=collections.OrderedDict()
for r in csv.DictReader(open(D+'/EDITS.tsv'),delimiter='\t'): E.setdefault(r['row'],[]).append((r['edit'],r['file']))
bad=[];n=0
for a,l in E.items():
    sp='rebuild/src/compiled/'+ent[a]['Source']; why=''; note=''
    co=lambda: subprocess.run(['git','checkout','-q','--',sp])
    def seq(l,opt):
        for k,(g,q) in enumerate(l):
            if g=='COMBINED': shutil.copyfile(q,sp); continue
            if g=='NOSWITCH':   # the one line `#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE` of RS1's edit goes: the row is byte-equal without it, and its copies of the predicate class then equal their homes
                b=open(sp,'rb').read(); d=b'#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE'; e=b'\r\n' if d+b'\r\n' in b else b'\n'; 
                if b.count(d+e)!=1: co(); return g+': the line is not there once'
                open(sp,'wb').write(b.replace(d+e,b'')); continue
            r=subprocess.run(['git','apply']+(opt if k else [])+[q],capture_output=True,text=True)
            if r.returncode: co(); return g+': '+r.stderr.strip().splitlines()[-1][:160]
        return ''
    why=seq(l,[])
    if why:
        for l2,o,nt in ((l,['-C1'],'C1 first, one line of context'),(l[::-1],[],'RS1 first'),(l[::-1],['-C1'],'RS1 first, one line of context'),([x for x in l if x[0]!='RS1'],[],'WITHOUT the RS1 patch') if any(x[0].startswith('W_') for x in l) else (l,['-C1'],'')):
            if not seq(l2,o): why='';note=nt; break
    if why: bad.append((a,why)); print(a,'NOT APPLIED',why)
    else:
        n+=1
        if note: print(a,note,[x[0] for x in l])
open(D+'/NOTAPPLIED.tsv','w').write(''.join('\t'.join(b)+'\n' for b in bad)); print(n,'rows edited',len(bad),'not')
