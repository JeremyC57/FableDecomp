# fill.py: ne1/{src,tests,hdr} -> in/C_NENGINE_1 with rows, BASE, MODEL, HAND start, flags
import os,shutil,hashlib,glob,re
S='SCRATCH';L=S+'/lanes/CB3/';X=L+'ne1/';I=L+'in/C_NENGINE_1/';H=S+'/wt_cb3_t/'
rows=open(X+'rows0.txt').read().split()
for d in('src','tests','hdr'):
    shutil.rmtree(I+d,1);os.makedirs(I+d)
h=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest()
B=[]
for f in sorted(os.listdir(X+'hdr')):
    shutil.copy(X+'hdr/'+f,I+'hdr/'+f);p=H+'rebuild/include/engine/'+f
    if os.path.exists(p):B.append('/rebuild/include/engine/%s\t%s'%(f,h(p)))
new=[f for f in os.listdir(X+'hdr') if not os.path.exists(H+'rebuild/include/engine/'+f)]
open(I+'NEW','w').write(''.join('rebuild/include/engine/%s\n'%f for f in new))
I0=0;gone=[]
for r in rows:
    s=glob.glob(H+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))[0];B.append('%s\t%s'%(r,h(s)))
    if h(X+'src/%s.cpp'%r)!=h(s):shutil.copy(X+'src/%s.cpp'%r,I+'src/')
    else:shutil.copy(X+'src/%s.cpp'%r,I+'src/');gone.append(r)
    shutil.copy(X+'tests/%s.cpp'%r if os.path.exists(X+'tests/%s.cpp'%r) else X+'headt/%s.cpp'%r,I+'tests/%s.cpp'%r)
open(I+'BASE.tsv','w').write('\n'.join(B)+'\n');open(I+'rows.txt','w').write('\n'.join(rows)+'\n');open(I+'MODEL.tsv','w').write('row\n'+'\n'.join(rows)+'\n')
shutil.copy(X+'ce.tsv',I+'CATALOG_EDITS.tsv')
for f,t in {'KIT.tsv':'address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n','EDITS.tsv':'row\tedit\tfile\n','PK_DEBT.tsv':'address\tsymbol\temitter\n','VT_GONE.tsv':'address\thead_table\temitter\temitter_table\n','nh.tsv':'symbol\tshape\tsource\tnote\n'}.items():
    if not os.path.exists(I+f):open(I+f,'w').write(t)
if not os.path.exists(I+'HAND.tsv'):open(I+'HAND.tsv','w').write('owner\told\tnew\ttarget\n')
print(len(rows),'rows; same source as HEAD:',gone,'; new headers',new)
