import os,re,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_ONEFILE_2/'; kit=set(open(R+'in.txt').read().split())
six={'0099aed0':'??0CWideString@@QAE@XZ','0099b3c0':'?AllocStringData@CWideString@@IAEPAVCWideStringData@@PBGJ@Z','0099b510':'??1CWideString@@QAE@XZ','0099b560':'?MakeOwnCopyOfData@CWideString@@IAEXXZ','0099b7d0':'??4CWideString@@QAEABV0@ABV0@@Z','0099b8d0':'??YCWideString@@QAEABV0@ABV0@@Z'}
new={}
for e in os.scandir(S+'orphan_cache'):
    a=e.name[:8]; m=e.stat().st_mtime
    if a not in new or m>new[a][0]: new[a]=(m,e.path)
D=collections.defaultdict(set); n=0
for a,(m,p) in new.items():
    if a in kit: continue
    n+=1
    for l in open(p,encoding='latin-1'):
        q=l.rstrip('\n').split('\t')
        for h,s in six.items():
            if s in q: D[h,q[0] if q[0]!=s else q[1] if len(q)>1 else ''].add(a)
print('rows read',n)
for k in sorted(D): print(k,len(D[k]),sorted(D[k])[:12])
