"""kitcopies.py KIT : landed copies in each kit object, at HEAD and now (HEAD and new objects of the kit's own build): right / wrong, and which were cured, lost or stay wrong. Reads only."""
import os,sys,glob
k=sys.argv[1]; sys.argv[1:]=[]; sys.path.insert(0,os.environ['KEEP']); import lostcopies as LC
D=next(d for d in (os.environ['KITS']+'/%s/_work/obj'%k,os.environ['L']+'/work_%s/obj'%k) if os.path.isdir(d))
R=sorted(os.path.basename(f)[:8] for f in glob.glob(D+'/*.new.obj')); print('| Row | Right copies before | Right copies now | Wrong before | Wrong now | Wrong ones that stay |\n|---|---|---|---|---|---|'); T=[0]*4; worse=[]
for r in R:
    h,n=LC.allc(D+'/%s.head.obj'%r),LC.allc(D+'/%s.new.obj'%r); ok=lambda A:{s for s,v in A.items() if v[1]=='SAME'}; bad=lambda A:{s for s,v in A.items() if v[1]!='SAME'}
    c=[len(ok(h)),len(ok(n)),len(bad(h)),len(bad(n))]; T=[a+b for a,b in zip(T,c)]; worse+=[(r,'%08x'%n[s][0]) for s in bad(n) if s not in bad(h)]
    print('| 0x%s | %d | %d | %d | %d | %s |'%(r.upper(),*c,' '.join(sorted('%08x'%n[s][0] for s in bad(n)))))
print('| all | %d | %d | %d | %d | |'%tuple(T)); print('wrong now, not wrong at HEAD:',worse)
