# unwindself.py [--at=COMMIT] KITDIR.. : every unwind row whose parent takes another name in the kit needs a line in the kit's SELF_SYMBOLS.tsv with the parent's new name.
# (A, 2026-12-30: C_ONE_04 left 14 of them with the old name.) Reads only the kit folder and git. Stop lines begin with "MISSING"; last line "UNWINDSELF KIT missing N".
import sys,re,subprocess,os
R='/home/user/FableDecomp'; at='origin/FullDecomp'; K=[]
for a in sys.argv[1:]:
    if a.startswith('--at='): at=a[5:]
    else: K.append(a)
def git(*a): return subprocess.run(['git','-C',R,*a],capture_output=True,check=True).stdout.decode('latin-1')
par={}
for l in git('grep','-h','-i','-E',r'0x[0-9a-f]+ .*parent @ 0x[0-9a-f]+',at,'--','rebuild/src/compiled').splitlines():
    m=re.search(r'@ 0x([0-9a-f]+)\b.*?parent @ 0x([0-9a-f]+)',l,re.I)
    if m: par.setdefault(m[2].lower().zfill(8),set()).add(m[1].lower().zfill(8))
head={}
for l in git('show',at+':rebuild/oracles/self_symbols.tsv').splitlines():
    q=l.split('\t')
    if len(q)>1: head.setdefault(q[0].lower(),q[1])
rc=0
for k in K:
    k=k.rstrip('/'); p=k+'/SELF_SYMBOLS.tsv'; new={}
    if not os.path.exists(p): print('UNWINDSELF',os.path.basename(k),'NO SELF_SYMBOLS.tsv'); rc=1; continue
    for l in open(p,encoding='latin-1'):
        q=l.rstrip('\r\n').split('\t')
        if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0].lower()): new[q[0].lower()]=q[1]
    miss=other=n=0
    for a,s in sorted(new.items()):
        for u in sorted(par.get(a,())):
            n+=1
            if new.get(u,head.get(u))==s: continue
            if u not in new and u not in head: other+=1; print('no self line',u,'parent',a); continue
            miss+=1; print('MISSING',u,'parent',a,'has',new.get(u,head.get(u))[:90],'| new',s[:110])
    print('UNWINDSELF',os.path.basename(k),'names',len(new),'unwind rows of them',n,'without any line',other,'missing',miss); rc|=miss>0
sys.exit(rc)
