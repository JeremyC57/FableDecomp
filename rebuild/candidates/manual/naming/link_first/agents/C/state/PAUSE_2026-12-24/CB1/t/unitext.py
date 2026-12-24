# unitext.py ADDR 'LINE' ... : compile the unit with extra lines after its last #include
import os,sys
A=sys.argv[:]; sys.argv=A[:2]; exec(open(os.environ['L']+'/t/unitopt.py').read())
i=t.rindex('\n#include'); i=t.index('\n',i+1)+1
for n,q in enumerate(A[2:]):
    x=t[:i]+q+'\n'+t[i:]; p=D+'/%s_x%d.cpp'%(a,n); o=p[:-3]+'obj'; open(p,'w').write(x)
    if os.path.exists(o): os.unlink(o)
    r=cc(os.path.relpath(p,W),o,flags(a))
    if not os.path.exists(o): print('CC',r); continue
    v=subprocess.run(['python3','-I','-B',pk,o,a,'--leaf='+lf,'--tsv'],capture_output=True,text=True).stdout.split('\n')
    print('##',q[:60],'|',v[0][-60:].strip(),'| EQ',sum(l.startswith('EQ') for l in v),'NEQ',[(l.split('\t')[2],l.split('\t')[5],l.split('\t')[6]) for l in v if l.startswith('NEQ')])
