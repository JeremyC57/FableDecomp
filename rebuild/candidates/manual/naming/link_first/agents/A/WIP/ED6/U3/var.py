"""var.py ROW SYMPART LEN : variants of a trial row from w/var.txt ('=== name' then 'old ==> new' replacements, each block a variant over w/U3t); compiles and prints the own function's result"""
import os,sys,glob,re,subprocess,shutil
S=os.environ['S']; K=S+'/keep/ED6'; a,sym=sys.argv[1:3]
b=glob.glob('w/U3t/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(b,encoding='latin1').read(); V=re.split(r'^=== (.*)\n',open('w/var.txt').read(),flags=re.M)[1:]
for n,x in zip(V[::2],V[1::2]):
    u=t
    for r in x.strip('\n').split('\n---\n'):
        o,w=r.split(' ==> '); o,w=o.replace('\\n','\n'),w.replace('\\n','\n')
        if u.count(o)<1: print(n,'NOT FOUND',o[:60])
        u=u.replace(o,w)
    d='w/U3var'; shutil.rmtree(d,ignore_errors=True); p=d+'/'+b.split('/',2)[2]; os.makedirs(os.path.dirname(p)); open(p,'w',encoding='latin1',newline='').write(u); open(d+'/rows','w').write(a+'\n')
    subprocess.run(['bash',K+'/L1/tc.sh',d],capture_output=True); q=subprocess.run(['python3',K+'/UI/ownfull.py',d,'-v'],capture_output=True,text=True).stdout.split('\n')
    print(n,'|',' ; '.join(' '.join(l.split()[3:6]) for l in q if sym in l) or 'NO OBJECT')
