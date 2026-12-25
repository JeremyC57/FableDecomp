"""anontab.py KITDIR...: anonymous-namespace names (?A0x<hash>, per file) in the binding table. respell_batch looks for the old table line with the kit's own hash and
does not see a line of the same name under the hash of an earlier build; the census (step 3b) compares without the hash. For each old name of RENAMED.tsv whose line stands
under another hash: adds the delete line, if no landed row outside the kit binds the name at that address (census pairs)."""
import sys,re,glob,os,pickle
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
P=pickle.load(open(sorted(glob.glob(L+'r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))
tab=[l.split('\t') for l in open(S+'/wt_cb4_t/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
for d in sys.argv[1:]:
    T=d+'/TABLE_CHANGES.tsv'; t=open(T).read(); rows=set(open(d+'/rows.txt').read().split()); kid=os.path.basename(d.rstrip('/')); n=0
    for l in open(d+'/RENAMED.tsv').read().splitlines()[1:]:
        if '?A0x' not in l: continue
        o,a=l.split('\t')[:2]
        for q in tab:
            if len(q)>2 and q[1].lower()==a and NA(q[0])==NA(o) and '\n%s'%'\t'.join(['delete',q[0],a]) not in t:
                assert q[2] in rows,('witness outside the kit',q)
                if not t.endswith('\n'): t+='\n'
                t+='\t'.join(['delete',q[0],a,q[2],'%s: the same anonymous-namespace name under the ?A0x hash of an earlier build; its binder %s is respelt'%(kid,q[2])])+'\n'; n+=1
    open(T,'w').write(t); print(kid,'anonymous table lines deleted',n)
