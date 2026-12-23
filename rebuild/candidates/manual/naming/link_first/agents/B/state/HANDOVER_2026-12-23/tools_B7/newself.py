# newself.py KDIR... : new selves of the kit (HAND.tsv) that landed objects outside the kit also define (orphan cache), with the kit's own selection
import os,sys,subprocess
B='LANEROOT/p9_b7/'; S='LANEROOT/'; N={}
for k in sys.argv[1:]:
    H=[l.split('\t') for l in open(B+k+'/HAND.tsv').read().split('\n')[1:] if l]; own={h[0] for h in H}
    for h in H:
        if h[0]==h[3]:
            o=B+k+'/no/%s.obj'%h[0]; sel='?'
            t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout
            # section of the symbol, then the aux Selection of that section
            secs={}; cur=None; num=None; symsec=None
            for l in t.split('\n'):
                l=l.strip()
                if l.startswith('Name: '): cur=l[6:]
                elif l.startswith('Section: '): num=l.split('(')[-1].rstrip(')'); 
                elif l.startswith('Selection: '): secs[num]=l[11:]
                if cur==h[2] and l.startswith('Section: '): symsec=num
            sel=secs.get(symsec,'strong(no comdat)'); N.setdefault(h[2],[]).append((k,h[0],sel,own))
newest={}
for e in os.scandir(S+'orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in newest or m>newest[a][0]: newest[a]=(m,e.path)
R={}
for a,(m,p) in newest.items():
    for l in open(p,encoding='utf-8',errors='replace'):
        k,_,s=l.rstrip('\n').partition('\t')
        if k!='U' and s in N:
            for q in N[s]:
                if a!=q[1]: R.setdefault((q[0],q[1],q[2],s[:70]),[]).append(a+('*' if a in q[3] else ''))
for r in sorted(R): print('STRONG!' if 'Any' not in r[2] else '       ',*r,sorted(R[r])[:12],("+%d MORE"%(len(R[r])-12) if len(R[r])>12 else ""))
