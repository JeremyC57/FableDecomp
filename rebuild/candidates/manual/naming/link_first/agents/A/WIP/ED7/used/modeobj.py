"""modeobj.py OBJDIR : every named CPersistContext::Transfer<T> copy of the object set: text calls, jump table, home, who refers to it"""
import sys,os,glob; D=sys.argv[1]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
import collections
for p in sorted(glob.glob(D+'/*.obj')):
    b=open(p,'rb').read()
    if b'Transfer@' not in b or b'CPersistContext@@QAEXPBD' not in b: continue
    try: o=Ob(p)
    except Exception as e: print('BAD',p,e); continue
    fs=[f for f in o.fn if f.startswith('??$Transfer@') and '@CPersistContext@@QAEXPBD' in f]
    if not fs: continue
    import lib7
    F=lib7.funcs(p)
    for f in fs:
        if f not in F: continue
        sel,code,rel=F[f]; tx=sum('TransferObjectSaveText' in n for _,_,n in rel),sum('TransferObjectLoadText' in n for _,_,n in rel)
        jt=sum(1 for _,t,n in rel if t==6 and n.startswith('$L'))
        used=sum(1 for g,(s2,c2,r2) in F.items() if g!=f for _,_,n in r2 if n==f)
        c={h:compare(o,f,h)[0] for h in T.get(f,())}
        print(os.path.basename(p)[:-4],f,'sel%s'%sel,len(code),'text%d%d'%tx,'jt%d'%jt,'used%d'%used,c or 'nohome',sep='\t')
