S=SCRATCH; L=$S/lanes/CD2; cd $L/x24
python3 - <<'P' > j/list.txt
import re,os
L='SCRATCH/lanes/CD2/'; W=L+'tree/rebuild/'
b=open(W+'build_candidates.ps1',encoding='utf-8-sig').read()
for m in re.finditer(r"Address = '(\w+)'.*?\n    \}",b,re.S):
    s=re.search(r"\n        Source = '([^']*)'",m[0]); 
    if not s: continue
    p=W+'src/compiled/'+s[1]
    try: t=open(p,encoding='latin-1').read()
    except OSError: continue
    if 'push_back' in t and re.search(r'unsigned short|WORD|\bushort',t) and re.search(r'(vector|CArray)\s*<\s*(unsigned short|WORD|ushort)',t):
        f=re.search(r"CompilerFlags = '([^']*)'",m[0]); print(m[1],p,f[1] if f else '/O2 /Oy',sep='\t')
P
wc -l j/list.txt
while IFS=$'\t' read r p f; do bash cc.sh $p $L/x24/j/o/$r.obj $f </dev/null; done < j/list.txt
