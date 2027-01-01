"""mkunw.py : the unwind rows whose text changes: a `// Flags:` line gets /Ob1, 012121e0 the right parent, the test of 012122a4 the new node name"""
import os,glob
K=os.environ['L']+'/kit_C_STRONG_2C/u/'; W=os.environ['W']+'/'; n=0
def put(p,b):
    os.makedirs(os.path.dirname(K+p),exist_ok=True); open(K+p,'wb').write(b.encode('latin1'))
for a in open(os.environ['L']+'/kit_C_STRONG_2C/unwind.txt').read().split():
    p=glob.glob(W+'rebuild/src/compiled/01/21/*_%s.cpp'%a)[0][len(W):]; t=b=open(W+p,'rb').read().decode('latin1')
    t=t.replace('// Flags: /O2 /Oy /W3 /EHsc','// Flags: /O2 /Oy /W3 /EHsc /Ob1')
    if a=='012121e0': x='_unattributed::unattributed_SPair00c1adb0_00c1adb0 (parent'; assert x in t; t=t.replace(x,'PKCMailbox<SFileRequest>::~PKCMailbox (parent')
    if t!=b: put(p,t); n+=1
p='rebuild/tests/01/21/global_Unwind012122a4_012122a4_test.cpp'; put(p,open(W+p,'rb').read().decode('latin1').replace('PKCTRRedblackNode','PKCTRRedblackMapNode')); print(n,'unwind rows')
