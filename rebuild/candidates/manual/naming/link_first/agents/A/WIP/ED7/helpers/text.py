"""text.py : helper functions read from the head's own files: a global function with a body at depth 0, not inline / static / template / extern "C", that nothing in the file uses, whose name neither the row's table name nor any table or PDB line has.
-> text.tsv: row, helper, definition; prints the comparison with sorted.tsv (from the symbol cache)"""
import os,re,pickle,collections; W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/helpers/'; D,cat,S1=pickle.load(open(O+'d.pkl','rb'))
base=lambda s:(re.match(r'\?(\w+)@@Y',s) or re.match(r'\?\?\$(\w+)@',s) or re.match(r'[@_]?(\w+?)(?:@\d+)?$',s) or [0,''])[1]
T={base(v) for v in S1.values()}|{base(l.split('\t')[0]) for l in open(W+'rebuild/oracles/reloc_bindings.tsv')}
for f in ('fablewin_obj_functions.tsv','egor_obj_functions.tsv'):
    for l in open(W+'ghidra_out/'+f,encoding='latin1'):
        q=l.rstrip('\r\n').split('\t')
        if len(q)>6: T.add(base(q[6]))
out=[]; nol=0
for a,s in sorted(cat.items()):
    p=W+'rebuild/src/compiled/'+s
    if not s or not os.path.exists(p): continue
    x=open(p,errors='replace').read(); leaf=re.search(r'// Leaf: (\S+)',x); x=re.sub(r'//[^\n]*|/\*.*?\*/','',x,flags=re.S); x=re.sub(r'"(\\.|[^"\\\n])*"','""',x); y=re.sub(r'^[ \t]*#(?:[^\n]*\\\n)*[^\n]*','',x,flags=re.M)
    depth=0; start=0
    for m in re.finditer(r'[{};]',y):
        c=m[0]
        if c=='{':
            if depth==0:
                h=' '.join(y[start:m.start()].split()); f=re.match(r'^(?!.*\b(?:class|struct|namespace|union|enum)\s+\w+\s*(?::[^:].*)?$)(.*?[\s*&])(~?\w+)\s*\(.*\)$',h)
                if f and not re.search(r'(?<!:):(?!:)|::\s*~?\w+\s*\(',h) and f[1].split() and f[1].split()[-1] not in ('return','else') and not re.search(r'\binline\b|FORCEINLINE|\bstatic\b|\btemplate\b|extern "|operator|=',f[1]): 
                    n=f[2]
                    if n not in T and len(re.findall(r'\b%s\b'%re.escape(n),x))==1:
                        if leaf and n in leaf[1]: nol+=1
                        else: out.append((a,n,h[:150]))
            depth+=1
        elif c=='}': depth-=1; 
        if depth==0: start=m.end()
open(O+'text.tsv','w').write(''.join('\t'.join(q)+'\n' for q in out)); A={q[:2] for q in out}; B={tuple(l.split('\t')[:2]) for l in open(O+'sorted.tsv') if '\tplain, used by nothing\t' in l}
print('from the text',len(A),'in rows',len({a for a,_ in A}),'| from the cache',len(B),'| both',len(A&B),'| only text',len(A-B),sorted(A-B)[:12],'| only cache',len(B-A),sorted(B-A)[:12],'| own leaf',nol)
