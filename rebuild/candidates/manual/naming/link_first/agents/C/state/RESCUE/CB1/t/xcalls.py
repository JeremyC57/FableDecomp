#!/usr/bin/env python3
# xcalls.py ADDR...: disassembly of a function of Fable.exe (to the first int3 behind it) with the HEAD name of every call/jump target and data address
import sys,os,re,subprocess
L=os.environ['L']; H=[d for d in __import__('glob').glob(L+'/v12/kt/head_*')][0]
SS={}
for l in open(H+'/rebuild/oracles/self_symbols.tsv',encoding='latin-1'):
    q=l.split('\t'); SS.setdefault(q[0],q[1])
B={}
for l in open(H+'/rebuild/oracles/reloc_bindings.tsv',encoding='latin-1'):
    q=l.split('\t')
    if len(q)>1: B.setdefault(q[1].strip(),q[0])
def leaf(a):
    if a in SS: return SS[a]
    import glob
    for f in glob.glob(f'{H}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp'):
        m=re.search(r'^// Leaf: *(\S+)',open(f,encoding='latin-1').read(),re.M)
        if m: return m[1]
        return os.path.basename(f)
    return B.get(a,'')
for a in sys.argv[1:]:
    n=1500; print('==',a,leaf(a)[:150])
    o=subprocess.run(['python3',L+'/t/xdis.py',a,str(n)],capture_output=True,text=True).stdout
    o=o.split(' int3')[0].rsplit('\n',1)[0]; n=int(o.splitlines()[-1].split()[0],16)-int(a,16)+1
    for l in o.splitlines():
        for x in re.findall(r'0x([0-9a-f]{6,8})\b',l):
            x=x.zfill(8)
            if x!=a and not (a<=x<'%08x'%(int(a,16)+n)):
                y=leaf(x)
                if y: l+='   ; '+y[:170]
        print(l)
