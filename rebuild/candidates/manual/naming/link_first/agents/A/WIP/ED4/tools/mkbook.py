"""mkbook.py KIT KEEPFOLDER LOG : NOHOME_BOOK.tsv from the "STOP unbooked" lines of the run log: a ??_G is booked at slot 0 of the retail table its row stores (tdoc.py), only where the bytes are EQUAL there; the rest is printed"""
import sys,os,re,subprocess
k,kf,log=sys.argv[1:4]; K=os.environ['KEEP']+'/'+kf+'/'; W=[d for d in (os.environ['KITS']+'/%s/_work/obj'%k,os.environ['L']+'/work_%s/obj'%k) if os.path.isdir(d)][0]
P=[l.split('\t')[:2] for l in open(log,errors='replace') if 'STOP unbooked' in l]; self={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')}
f=K+'NOHOME_BOOK.tsv'; old=[l.rstrip('\n') for l in open(f)][1:] if os.path.exists(f) else []; have={l.split('\t')[0] for l in old}; D={}
for a in sorted({a for a,s in P}):
    for l in subprocess.run([sys.executable,os.environ['L']+'/tools/tdoc.py',W,a],capture_output=True,text=True).stdout.split('\n'):
        q=l.split('\t')
        if len(q)>7: D[(a,q[1][4:-4])]=q
B={}
for a,s in P:
    q=next((v for (r,c),v in D.items() if r==a and s.startswith('??_G'+c)),None)
    if s in have: continue
    if not q or q[7]!='EQUAL': print('BY HAND',a,s[:110],q[7] if q else 'no table stored by the leaf'); continue
    B.setdefault((s,q[3]),[]).append(a)
for (s,h),r in sorted(B.items()): old.append('\t'.join((s,'addr:'+h,k,'slot 0 of the class table that %s store(s) (reached by the leaf through the ??_E alias); the row 0x%s is landed%s; gate step 5 grades the copy there'%(', '.join('0x'+x.upper() for x in r),h.upper(),' under a private name (%s)'%self[h] if h in self else ' without a line in self_symbols.tsv' if subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%h],capture_output=True,text=True).stdout else ': NOT LANDED'))))
open(f,'w').write('\n'.join(['symbol\tshape\tsource\tnote']+old)+'\n'); print(len(old),'booked')
