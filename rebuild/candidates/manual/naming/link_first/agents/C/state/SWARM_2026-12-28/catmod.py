"""catmod.py [KIT..]: Module lines of CATALOG_EDITS.tsv against the class in the function's own name (kit SELF_SYMBOLS/stage Leaf, else HEAD Leaf). Prints lines whose class is not the one in the name."""
import glob,os,re,sys,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; want=set(sys.argv[1:])
head={f[-12:-4]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()}
def leaf(p):
    m=re.search(r'^// Leaf: *(\S+)',open(p,errors='replace').read(),re.M); return m[1] if m else ''
def scope(sym):
    # template-aware: scope names after the function's own name
    s=sym
    if s.startswith('??$'): s=re.sub(r'^\?\?\$\w+@.*?@@','',s,1) if False else s
    m=re.match(r'\?\?(?:_?[0-9A-Z])(.*)',s) if s.startswith('??') and not s.startswith('??$') else re.match(r'\?[\w$]+@(.*)',s)
    return m[1] if m else ''
fs=glob.glob(S+'/codex_review/kits/*/CATALOG_EDITS.tsv')+glob.glob('rebuild/candidates/manual/naming/link_first/agents/C/kits/*/CATALOG_EDITS.tsv')
seen=set(); n=ok=nole=0
for f in fs:
    d=os.path.dirname(f); k=os.path.basename(d)
    if k in seen or (want and k not in want): continue
    seen.add(k); st={}
    for r,_,x in os.walk(d+'/stage/rebuild/src'):
        for y in x:
            if re.search(r'_[0-9a-f]{8}\.cpp$',y): st[y[-12:-4]]=r+'/'+y
    for l in open(f,errors='replace').read().rstrip('\n').split('\n')[1:]:
        p=l.split('\t')
        if len(p)<4 or p[1]!='Module': continue
        n+=1; a=p[0].lower().replace('0x',''); L=(leaf(st[a]) if a in st else '') or (leaf(head[a]) if a in head else '')
        if not L.startswith('?'): nole+=1; print('NOLEAF',k,a,p[2],'->',p[3],'|',L[:60]); continue
        sc=scope(L); base=re.split(r'[<(]',p[3])[0].split('::')[-1]
        want_=sc.split('@')[0] if not sc.startswith('?$') else sc[2:].split('@')[0]
        free=(L.startswith('??$') or '@?A0x' in L) and (p[3]=='std' or p[3].startswith('std::pair<') or p[3]=="`anonymous namespace'") or (p[3] in ('global','_global') and re.match(r'\?(?:[\w$]+@|\?(?:_?[0-9A-Z]))@Y',L) is not None)
        # member template ??$Name@<args>@Class@@<member access letter>: the class stands behind the arguments; it must be the catalog's
        tm=L.startswith('??$') and re.search(r'@@@'+re.escape(base)+r'@@[A-DI-LQ-T][A-D][EGI]',L) is not None
        if base==want_ or free or tm: ok+=1
        else: print('STOP catalog class is not the one in the name:',k,a,p[2],'->',p[3],'|',L[:150])
print('lines',n,'ok',ok,'no leaf',nole,'kits',len(seen))
