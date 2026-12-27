"""oddcmt.py KIT : CamelCase or m_ words in the comments of a kit's drafts that stand neither in the new code, nor in its headers, nor in any PDB name or member list: made-up names in comments. Reads only."""
import sys,os,re,glob,runpy,io,contextlib
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; G=S+'wt_cb2_g/ghidra_out/'; K=sys.argv[1]; R=L+'r/%s/'%K
P=set()
for f in glob.glob(G+'*pdb_names*.tsv')+[G+'struct_layouts_egor.tsv',G+'egod_carved_names.tsv']+glob.glob(G+'struct_layouts*.tsv')+glob.glob(L+'tt/act2/vt/ghidra_out/*names.tsv'):
    if os.path.exists(f): P|=set(re.findall(r'[A-Za-z_]\w+',open(f,errors='replace').read()))
sys.argv=['x','C_NONE']; os.makedirs(L+'r/C_NONE',exist_ok=True); open(L+'r/C_NONE/in.txt','w').write('')
g=runpy.run_path(L+'tools/stalecmt.py'); 
g['hdr'].__globals__['R']=R
n=0; W={}
for a in open(R+'in.txt').read().split():
    p=R+'e/%s.cpp'%a
    if not os.path.exists(p): continue
    com,code=g['split'](g['rd'](p)); w=set(re.findall(r'[A-Za-z_]\w+',code))
    for x in re.findall(r'#\s*include\s*"([^"]+)"',code): w|=g['hdr'](x)
    for i,c in com:
        c2=re.sub(r'\?[\w?@$]+|[\w/]+\.(cpp|h|tsv|py|md|exe|pdb|obj)\b','',c)
        for x in set(re.findall(r'\b(?:m_\w+|_?pad\w*|field\w+|unk\w+|[A-Z][a-z0-9]+(?:[A-Z]+[a-z0-9]*)+|P[A-Z][a-z]\w+|C[A-Z][a-z]\w+)\b',c2)):
            if x not in w and x not in P: W.setdefault(x,[]).append('%s:%d'%(a,i))
for x,r in sorted(W.items(),key=lambda z:-len(z[1])): print(x,len(r),' '.join(r[:9]))
