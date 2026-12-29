# twicebody.py SRCDIR [TREE]: function bodies (template specialization or function template) that stand in two or more row texts
# of a kit with the same head; 'HEAD' = every one of these rows has the head at HEAD too.  Files: SRCDIR/ADDR.cpp (or *_ADDR.cpp)
import sys,re,os,collections,subprocess
d=sys.argv[1]; tree=sys.argv[2] if len(sys.argv)>2 else None
def heads(t):
    t=re.sub(r'//[^\n]*','',t); t=re.sub(r'/\*.*?\*/','',t,flags=re.S); o=set()
    for m in re.finditer(r'(?:^|(?<=[;{}\n]))\s*(template\s*<[^;{}]*?\))\s*(?:const)?\s*(?::[^;{}]*)?\{',t):
        o.add(re.sub(r'\b(inline|FABLE_\w+|__fastcall|__declspec\(\w+\))\s*','',re.sub(r'\s+',' ',m.group(1))).strip())
    return o
idx={}
if tree:
    for f in subprocess.check_output(['git','-C',tree,'ls-files','rebuild/src'],text=True).split():
        if f.endswith('.cpp'): idx[f[-12:-4]]=f
M=collections.defaultdict(set)
for f in os.listdir(d):
    if f.endswith('.cpp'):
        for h in heads(open(os.path.join(d,f),errors='replace').read()): M[h].add(f[-12:-4])
n=0
for h,r in sorted(M.items(),key=lambda x:sorted(x[1])):
    if len(r)<2: continue
    old=0
    if tree:
        for a in r:
            if a in idx and h in heads(open(os.path.join(tree,idx[a]),errors='replace').read()): old+=1
    n+=1; print('HEAD' if old==len(r) else 'NEW ',len(r),' '.join(sorted(r))[:80],'|',h[:170])
print('TWICE',n)
