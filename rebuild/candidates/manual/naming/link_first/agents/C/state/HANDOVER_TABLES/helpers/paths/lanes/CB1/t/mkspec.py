# mkspec.py KIT ROW...: spec lines (address, module, name, note) for the rows whose self changes in k/KIT/HAND.tsv
from lib import *
k=sys.argv[1]; R=set(sys.argv[2:])
def split(s):
    d=0;out=[];b=''
    i=0
    while i<len(s):
        if s[i]=='<': d+=1
        if s[i]=='>': d-=1
        if s[i:i+2]=='::' and d==0: out.append(b); b=''; i+=2; continue
        b+=s[i]; i+=1
    return out+[b]
for l in open(L+'/k/%s/HAND.tsv'%k).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)<4 or q[0]!=q[3] or q[1]==q[2]: continue
    u=subprocess.run(['llvm-undname',q[2]],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    u=re.sub(r'\b(class|struct|enum) ','',u)
    while 1:
        v=re.sub(r', std::allocator<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>','',u)
        if v==u: break
        u=v
    m=re.search(r'__(?:fastcall|thiscall|cdecl|stdcall) (.*)$',u); s=m[1]; d=0
    for i,c in enumerate(s):
        if c=='<': d+=1
        if c=='>': d-=1
        if c=='(' and d==0: s=s[:i]; break
    p=split(s); print('\t'.join((q[0],'::'.join(p[:-1]) or 'global',re.sub(r'^(\w+)<.*>$',r'\1',p[-1]) if not p[0]=='std' or len(p)>2 else p[-1],'STLport instance of the shared header')))
