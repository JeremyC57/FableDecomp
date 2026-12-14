# medit.py helpers for merge edits of landed sources (coordinator rule 2026-12-14: start from the landed file, change only what the rename needs)
import re,os,glob
R='/home/user/FableDecomp'
def landed(a):
    f=glob.glob(f'{R}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp'); assert len(f)==1,(a,f); return open(f[0],encoding='utf-8',newline='').read()
def sub(t,old,new,n=1):
    c=t.count(old); assert c==n,(old[:60],c,n); return t.replace(old,new)
def rsub(t,pat,new,n=None,flags=0):
    t2,c=re.subn(pat,new,t,flags=flags); assert c>0 and (n is None or c==n),(pat,c,n); return t2
def destandin(t,name,suffix='_Retail'):
    """struct <name><suffix> -> class <name> (definition gets `public:`), every other use renamed"""
    s=name+suffix
    t=re.sub(r'\bstruct\s+'+s+r'\b(\s*(?::[^{;]*)?)\{',lambda m:f'class {name}{m.group(1)}{{ public:',t)
    t=re.sub(r'\bstruct\s+'+s+r'\b','class '+name,t)
    return re.sub(r'\b'+s+r'\b',name,t)
def put(G,a,t): os.makedirs(G+'/ovr',exist_ok=True); open(f'{G}/ovr/{a}.cpp','w',encoding='utf-8',newline='').write(t)
def leafline(t,sym):
    """set (or add after the leading comment's first line) the `// Leaf:` line to the full decorated self symbol (strict leaf)"""
    if re.search(r'^//\s*Leaf:.*$',t,re.M): return re.sub(r'^//\s*Leaf:.*$',lambda m:'// Leaf: '+sym,t,count=1,flags=re.M)
    i=t.index('\n')+1; return t[:i]+'// Leaf: '+sym+'\n'+t[i:]
