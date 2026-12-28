import re,subprocess,glob,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_coord/'; f=W+'rebuild/candidates/manual/naming/link_first/agents/C/state/LEAFHOME_COPIES.tsv'
ps=open(W+'rebuild/build_candidates.ps1',encoding='latin-1').read(); cat={}
for m in re.finditer(r"Address = '([0-9a-f]{8})'(.*?)\n    }",ps,re.S):
    s=re.search(r"Source = '([^']*)'",m[2]); c=re.search(r"CompilerFlags = '([^']*)'",m[2]); cat[m[1]]=(s and s[1],c[1] if c else '-')
rows=[l.rstrip('\n').split('\t') for l in open(f) if l.startswith('NODUP\tsame name')]
rows=[r for r in rows if 'GetSubDef' not in r[6] and 'GetDef' not in r[6]]
def text(a):
    s=cat[a][0]; p=W+'rebuild/src/compiled/'+s; t=open(p,encoding='latin-1').read(); inc=[]
    for q in re.findall(r'#include "([^"]*\.cpp)"',t): inc.append(re.search(r'([0-9a-f]{8})\.cpp',q)[1] if re.search(r'([0-9a-f]{8})\.cpp',q) else q)
    return t,inc
for k,n,pl,r,h,sz,sy in sorted(rows,key=lambda r:(r[4],r[3])):
    m=re.match(r'\?\?1(\w+)',sy); nm='~'+m[1] if m else (re.match(r'\?+\$?(\w+)',sy) or ['',''])[1]
    if sy.startswith('??Y'): nm='operator+='
    if sy.startswith('??A'): nm='operator['
    t,inc=text(r); th,inch=text(h)
    lines=[(i+1,x.strip()) for i,x in enumerate(t.split('\n')) if nm in x and not x.strip().startswith('//')]
    d=[f'{i}:{x[:110]}' for i,x in lines if re.search(re.escape(nm)+r'\s*(<[^;]*>)?\(',x) and not x.endswith(';')][:3]
    print(f'{r} <- {h} {sz} {nm} | row flags {cat[r][1]} | home flags {cat[h][1]} | row includes {",".join(inc) or "-"} | home includes {",".join(inch) or "-"}'); 
    for x in d: print('     ',x)
