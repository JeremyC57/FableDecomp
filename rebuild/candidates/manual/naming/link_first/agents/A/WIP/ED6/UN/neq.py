"""neq.py KIT.. : every function of a kit's units that has an address and is not equal to Fable.exe there"""
import os,sys; KS=sys.argv[1:]; os.environ['LIB']='1'; sys.argv=['x','w/UN/ctl']; exec(open('w/J/unitgen.py').read())
for k in KS:
    c=collections.Counter()
    for l in open('w/UN/%s.pick.tsv'%k):
        u=l.split('\t')[0]; o=Ob('w/UN/o%s/%s.obj'%(k[-1],u))
        for f in o.fn:
            ad=sorted(addresses(f)); r=[compare(o,f,a) for a in ad]
            if ad and not any(x[0]=='equal' for x in r): print(k,u,f[:90],ad[:3],[(x[0],str(x[1])[:80]) for x in r][:2]); c['neq']+=1
            else: c['equal' if ad else 'no address']+=1
    print(k,dict(c))
