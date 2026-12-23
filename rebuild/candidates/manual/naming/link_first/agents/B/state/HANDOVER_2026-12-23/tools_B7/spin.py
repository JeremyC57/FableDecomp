# spin.py KDIR ADDR.. : selection of the own symbol (HAND/Leaf) in KDIR/no
import sys,subprocess,re
K=sys.argv[1].rstrip('/')+'/'
S={}
for l in open(K+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: S[q[0]]=q[2]
for a in sys.argv[2:]:
    t=subprocess.run(['llvm-readobj','--symbols',K+'no/%s.obj'%a],capture_output=True,text=True).stdout; n=S.get(a) or re.search(r'^// Leaf: (\S+)',open(K+'p/%s.cpp'%a).read(),re.M)[1]; cur=num=None;D={};X={}
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): cur=l[6:]
        elif l.startswith('Section: '): num=l.split('(')[-1][:-1]
        elif l.startswith('Selection: '): X[num]=l[11:]
        elif l.startswith('StorageClass: External'): D[cur]=num
    print(a,n[:80],X.get(D.get(n)))
