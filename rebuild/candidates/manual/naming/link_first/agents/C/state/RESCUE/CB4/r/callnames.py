"""callnames.py ADDR... : every call of ADDR in Fable.exe -> landed row that holds it -> the name its census object binds (exact source sha1); run from wt_coord"""
import sys,os,glob,hashlib,re,subprocess,bisect,ast
import os; os.chdir(os.environ.get('TREE_AT_HEAD','/tmp/claude-0/s/912842151751/scratchpad/wt_coord'))   # never the build tree
S='/tmp/claude-0/s/912842151751/scratchpad'; C=S+'/census/cache/'
rows={}
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if m: rows[int(m[1],16)]=f
starts=set(rows)
for l in open('ghidra_out/coverage.tsv',errors='replace'):
    q=l.split('\t')
    if re.fullmatch('[0-9a-f]{8}',q[0]): starts.add(int(q[0],16))
starts=sorted(starts)
for A in sys.argv[1:]:
    t=subprocess.run(['python3',S+'/research/pe/who.py',A],capture_output=True,text=True).stdout
    cs=[int(x,16) for x in ast.literal_eval(re.search(r'calls (\[.*?\])',t)[1])]
    by={}
    for c in cs: by.setdefault(starts[bisect.bisect_right(starts,c)-1],[]).append(c)
    n={}
    for o in sorted(by):
        if o not in rows: k='NOT LANDED'
        else:
            p=C+'%08x.%s.tsv'%(o,hashlib.sha1(open(rows[o],'rb').read()).hexdigest())
            k='NO CENSUS ENTRY' if not os.path.exists(p) else ' | '.join(sorted({l.split('\t')[0][:170] for l in open(p,errors='replace') if l.rstrip('\n').split('\t')[1:2]==['%08x'%int(A,16)]})) or 'NO PAIR'
        n.setdefault(k,[]).append('%08x%s'%(o,'x%d'%len(by[o]) if len(by[o])>1 else ''))
    print(A,'call sites',len(cs),'owners',len(by))
    for k in n: print('   ',k,'<-',len(n[k]),*n[k][:60])
