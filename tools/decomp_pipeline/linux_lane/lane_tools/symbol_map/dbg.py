import sys,os,csv,gzip,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import match_fuzzy as mf, match_bytes as mb
if __name__=='__main__':
    REPO=os.environ['REPO']; D=mf.img('D'); R=mf.img('R')
    names={}; dfun={}
    for l in open(REPO+'/ghidra_out/egor_obj_functions.tsv',errors='replace'):
        if l.startswith('#'): continue
        p=l.rstrip('\n').split('\t')
        try: va,sz=int(p[2],16),int(p[3])
        except: continue
        if sz>0: dfun[va]=sz
        if len(p)>6 and p[6]: names.setdefault(p[6],va)
    rfun={}
    for l in gzip.open(os.environ['STARTS_GZ'],'rt'):
        p=l.split('\t')
        try: rfun[int(p[0],16)]=int(p[1])
        except: pass
    ctl=[]
    for r in csv.DictReader(open(REPO+'/rebuild/candidates/manual/naming/status/NAMES.tsv'),delimiter='\t'):
        a=int(r['address'],16)
        if r['status']=='agree_pdb' and r['symbol'] in names and a in rfun: ctl.append((a,names[r['symbol']]))
    FD=mf.features('D',[(d,dfun[d]) for _,d in ctl]); FR=mf.features('R',[(a,rfun[a]) for a,_ in ctl])
    c=collections.Counter()
    for a,d in ctl:
        fr=FR.get(a); fd=FD.get(d)
        if not fr or not fd: c['nofeat']+=1; continue
        k='S1' if fr[3]==fd[3] else 'S2' if fr[4]==fd[4] else 'same_n' if fr[2]==fd[2] else 'near_n' if abs(fr[2]-fd[2])<=max(2,fr[2]//10) else 'far'
        c[k]+=1; c['calls_eq' if len(fr[5])==len(fd[5]) else 'calls_ne']+=1
        if fr[2]>=8: c['n>=8 '+k]+=1
    print(len(ctl),dict(c))
