import subprocess,os,re,json
K='/opt/fable_lane/p9_b7/k31b/'; C=os.environ['W']+'/'+os.environ['LT']+'/coordinator/kit/comdat_cmp.py'
P=json.load(open('/opt/fable_lane/p9_b7/ktm/out/_work/head_pairs.json')); P=P.get('pairs',P)
U=[('005bf77d',['005bf03c','005bf2c6','005bf482']),('00c196a0',['00c19680']),('00c2e8d0',['00c2ecd0'])]
leaf=lambda a: re.search(r'^// *Leaf: *(\S+)',open(K+'p/%s.cpp'%a).read(),re.M)[1]
obj=lambda a: K+('no/%s.obj'%a if os.path.exists(K+'no/%s.obj'%a) else 'homes/%s.obj'%a)
o=["HEAD home object v the owner's kit object (comdat_cmp; --sym-b = the new spelling)"]
for w,T in U:
    for a in T:
        n=leaf(a)
        if a=='00c5c130': o.append('%s %s file static in the owner: no COMDAT to compare; the row grades RELOCATION_MATCH %s'%(a,w,n)); continue
        r=subprocess.run(['python3',C,P[a+'#self'],K+'hh/%s.obj'%a,obj(w),'--sym-b='+n],capture_output=True,text=True).stdout.strip().split('\n'); o.append('%s %s %s %s'%(a,w,r[-1],n))
        if r[-1]!='IDENTICAL': o+=['    '+l for l in r[:-1]]
open(K+'PA.txt','w').write('\n'.join(o)+'\n')
self={v:k[:8] for k,v in P.items() if k.endswith('#self')}; new={leaf(a):a for a in open(K+'A.txt').read().split() if re.search(r'^// *Leaf: *\S+',open(K+'p/%s.cpp'%a).read(),re.M)}
def fs(p):
    t=subprocess.run(['llvm-readobj','--symbols','--sections',p],capture_output=True,text=True).stdout
    sel={}; 
    for b in t.split('Symbol {')[1:]:
        m=re.search(r'Name: (\.text\S*)',b); s=re.search(r'Selection: (\w+)',b); n=re.search(r'Section: \S+ \((\d+)\)',b)
        if m and s and n: sel[n[1]]=s[1]
    r=[]
    for b in t.split('Symbol {')[1:]:
        n=re.search(r'Name: (\S+)',b)[1]; c=re.search(r'Section: \S+ \((\d+)\)',b); ty=re.search(r'ComplexType: (\w+)',b); st=re.search(r'StorageClass: (\w+)',b)[1]
        if c and ty and ty[1]=='Function' and not n.startswith('.'): r.append((sel.get(c[1],'?')+('' if st=='External' else ' static'),n))
    return r
o=['Strong functions of each owner object (selection 1), at HEAD and in the kit, with the landed row of that spelling']
for w,T in U:
    for lab,p in (('HEAD',K+('hh/%s.obj' if os.path.exists(K+'hh/%s.obj'%w) else 'homes/%s.obj')%w),('KIT',obj(w))):
        F=fs(p); o.append('== %s %s'%(w,lab))
        for s,n in F:
            if not s.startswith('NoDup'): continue
            s=s.replace('NoDuplicates','strong')
            a=(new.get(n) if lab=='KIT' else None) or self.get(n); o.append('   %s %s -> row %s %s'%(s,n,a or '-','(self)' if a==w else '(unit)' if a in T else ''))
open(K+'PARENTS.txt','w').write('\n'.join(o)+'\n')
