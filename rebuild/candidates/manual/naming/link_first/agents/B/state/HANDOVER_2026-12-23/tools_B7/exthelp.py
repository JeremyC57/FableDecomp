# exthelp.py KDIR.. : scaffolding helpers with external linkage that a kit's sources gain: strong external text symbols of no/ADDR.obj that are neither the row's leaf nor in the HEAD object hh/ADDR.obj
import subprocess,sys,re
B='LANEROOT/p9_b7/'
def S(o):
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; cur=num=None; sel={}; D={}
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): cur=l[6:]
        elif l.startswith('Section: '): num=l.split('(')[-1].rstrip(')')
        elif l.startswith('StorageClass: External') and num not in('0','-1','-2'): D[cur]=num
        elif l.startswith('Selection: '): sel[num]=l[11:].split()[0]
    return {s for s,n in D.items() if sel.get(n,'NoDup')!='Any'}
for k in sys.argv[1:]:
    own={q[0]:q[2] for q in (l.split('\t') for l in open(B+k+'/HAND.tsv').read().split('\n')[1:]) if len(q)>3 and q[0]==q[3]}; n=0
    for a in open(B+k+'/A.txt').read().split():
        m=re.search(r'^// Leaf: (\S+)',open(B+k+'/p/%s.cpp'%a).read(),re.M); lf={own.get(a),m and m[1]}
        N=S(B+k+'/no/%s.obj'%a); H=S(B+k+'/hh/%s.obj'%a)
        for s in sorted(N-H-lf):
            if not re.match(r'\?A0x|.*@\?A0x',s): print(k,a,s[:130]); n+=1
    print('exthelp',k,n)
