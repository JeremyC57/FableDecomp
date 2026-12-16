import re,sys,collections
f,a,b=sys.argv[1],int(sys.argv[2]),int(sys.argv[3])
L=open(f,encoding='latin-1').read().split('\n')[a-1:b]
acc='private'; out=collections.defaultdict(list); depth=0; pp=[]
for i,l in enumerate(L,a):
    s=l.split('//')[0].strip()
    if s.startswith('#'):
        m=re.match(r'#\s*(if\w*|else|elif|endif)\s*(.*)',s)
        if m:
            k=m.group(1)
            if k.startswith('if'): pp.append(m.group(2)[:60])
            elif k=='endif' and pp: pp.pop()
            elif k in('else','elif') and pp: pp[-1]='!'+pp[-1]
        continue
    m=re.match(r'^(public|private|protected)\s*:',s)
    if m: acc=m.group(1); s=s[m.end():].strip()
    if depth==0 or depth==1:
        mm=re.search(r'([~\w]+|operator\s*\S+?)\s*\(',s)
        if mm and not s.startswith(('return','if','while','for','typedef')) and ';' in s or (mm and '{' in s and not s.startswith(('return','if','while','for','else'))):
            if mm: out[mm.group(1)].append((i,acc,depth,' '.join(s.split())[:150],'|'.join(pp)))
    depth+=s.count('{')-s.count('}')
    if depth<0: depth=0
for k in sorted(out):
    for r in out[k]: print(k,'\t',r[0],r[1],'d%d'%r[2],'\t',r[3],'\t[',r[4][:80],']')
