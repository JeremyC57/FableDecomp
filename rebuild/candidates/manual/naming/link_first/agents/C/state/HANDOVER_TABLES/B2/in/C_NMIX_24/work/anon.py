"""anon.py OBJDIR : own/anon.json: the ?A0x numbers of the rows whose own name stands in an unnamed namespace: old = HEAD's census name, new = the object in OBJDIR (for the build: the BUILT objects); then run edit.py"""
import os,sys,re,json,pickle; X=os.environ['X']+'/'; O=os.path.abspath(sys.argv[1]); sys.path.insert(0,X+'k'); os.chdir(X+'k'); from prove import read
P=pickle.load(open(X+'ahead/P.pkl','rb'))[0]; J=dict(old={},new={}); N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
for a in '0085afd0 0085b0d0 008686e0 008687a0 00868a80'.split():
    m=re.search(r'\?A0x([0-9a-f]{8})',P.get(a+'#self','')); m and J['old'].__setitem__(a,m[1]); lf=re.search(r'^// Leaf: (\S+)',open(X+'in_accepted/src/%s.cpp'%a).read(),re.M)[1]
    c={x[0] for s in read(O+'/%s.obj'%a) for x in s[3] if N(x[0])==lf}; assert len(c)==1,(a,c); J['new'][a]=re.search(r'\?A0x([0-9a-f]{8})',c.pop())[1]
J['refs']={}
for l in open(X+'in_accepted/HAND.tsv').read().split('\n'):
    q=l.split('\t')
    if len(q)>3 and re.search(r'\?A0x[0-9a-f]{8}',q[2]):
        a=q[0]; c={N(y) :y for s in read(O+'/%s.obj'%a) for x in s[3] for y in [x[0]]}; r={str(z) for s in read(O+'/%s.obj'%a) for z in re.findall(r'\?A0x([0-9a-f]{8})',repr(s))}; assert len(r)==1,(a,q[2],r); J['refs'][a]=r.pop()
json.dump(J,open(X+'own/anon.json','w'),indent=1); print(J)
