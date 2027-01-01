"""mkkitdir.py KIT TEXTDIR FAMILY MODELTEXT ROW... : kit inputs from finished row texts on HEAD (no header, no name change)"""
import os,sys,re,glob,subprocess
K=sys.argv[1]; TX,FM,MT=sys.argv[2:5]; R=sorted(sys.argv[5:]); L=os.environ['L']; os.chdir(os.environ['W']); D=L+'/kit_'+K; os.makedirs(D+'/extra',exist_ok=True); P=L+'/gsd/st_'+K; subprocess.run(['rm','-rf',P])
sh=lambda f:subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout; ss={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t'); ss.setdefault(q[0].lower(),q[1])
def put(n,f,b): p='%s/%s/%s'%(P,n,f); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'wb').write(b)
o=open(D+'/%s.tsv'%K,'w'); m=open(D+'/MODEL.tsv','w'); o.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); m.write('row\tedit\n')
for a in R:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(f)==1,a; f=f[0]; h=sh(f); put('a',f,h); n=open(TX+'/%s.cpp'%a,'rb').read()
    if b'\r\n' in h: n=n.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n')
    put('b',f,n); leaf=re.search(rb'(?m)^// Leaf: (\S+)',h)
    t=ss.get(a) or (leaf and leaf[1].decode()); assert t,a
    o.write('\t'.join([a,FM,'copy','caller','row_edit',t,a,'-'])+'\n'); m.write('%s\t%s\n'%(a,MT))
subprocess.run('cd %s && diff -ruN a b > %s/edits.patch'%(P,D),shell=True); print(len(R),'rows',os.path.getsize(D+'/edits.patch'),'bytes')
