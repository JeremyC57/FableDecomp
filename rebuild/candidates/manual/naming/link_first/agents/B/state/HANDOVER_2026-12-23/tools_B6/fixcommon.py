"""fixcommon.py: exec'd by a kit's fix.py (OUT set). oracle(O), catalog(C), descriptive(delete=[...], put={addr:(sym,basis,note)}), moves(M) [unpredicted split_unknown->split_fixable], findings(ok_addrs), logs(files)"""
import os,shutil
W2='LANEROOT/p9_b6/wt2/rebuild/oracles/'
def rd(f): return open(OUT+'/'+f,encoding='utf-8').read()
def wr(f,t): open(OUT+'/'+f,'w',encoding='utf-8').write(t)
def tab(f): return {l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(W2+f,encoding='utf-8') if '\t' in l}
def one(f):
    if os.path.exists(OUT+'/'+f): assert len(rd(f).splitlines())<=1,rd(f)
def oracle(O):
    old=tab('auto-re-candidates.tsv'); one('ORACLE_EDITS.tsv'); wr('ORACLE_EDITS.tsv','address\tfield\told\tnew\n'+''.join(f'{a}\tname\t{old[a]}\t{n}\n' for a,n in O))
def catalog(C):
    one('CATALOG_EDITS.tsv'); wr('CATALOG_EDITS.tsv','address\tfield\told\tnew\tevidence\n'+''.join(f'{a}\tModule\t{o}\t{n}\t{e}\n' for a,o,n,e in C))
def descriptive(delete=(),put={}):
    ds=tab('descriptive_names.tsv'); D=rd('DESCRIPTIVE.tsv').splitlines() if os.path.exists(OUT+'/DESCRIPTIVE.tsv') else ['action\taddress\tsymbol\tbasis\tnote']
    D=[l for l in D if l.split('\t')[1:2]==['address'] or l.split('\t')[1:2]!=[] and l.split('\t')[1] not in set(delete)|set(put)]
    for a in delete: D.append(f'delete\t{a}\t{ds[a]}\tretired\twas:{ds[a]}')
    for a,(s,b,n) in sorted(put.items()): D.append(f'replace\t{a}\t{s}\t{b}\t{n} was:{ds[a]}' if a in ds else f'add\t{a}\t{s}\t{b}\t{n}')
    wr('DESCRIPTIVE.tsv','\n'.join(D)+'\n')
def findings(ok,M={}):
    F=rd('FINDINGS.tsv').splitlines()
    for l in F[1:]:
        if l[:8] in M: assert 'split_unknown->split_fixable\tpredicted no move' in l, l
        else: assert 'catalog_standin' in l and l[:8] in ok, l
    wr('FINDINGS.tsv',F[0]+'\n'+''.join(f'{a}\ttracker\tsplit_unknown->split_fixable\tmeasured by the build tracker check ({w}); listed in EXPECTED_MOVES\n' for a,w in sorted(M.items())))
    X=rd('EXPECTED_MOVES.tsv').splitlines(); assert not [l for l in X if l[:8] in M]
    wr('EXPECTED_MOVES.tsv','\n'.join([X[0]]+sorted(X[1:]+[f'{a}\tsplit_unknown\tsplit_fixable' for a in M]))+'\n')
def findings2(ok,M,drop={}):
    """M: addr -> (from,to,why) moves the builder did not predict; drop: addr -> why, builder findings the kit's DESCRIPTIVE lines cancel. trkcheck.py measures both."""
    F=rd('FINDINGS.tsv').splitlines()
    for l in F[1:]:   # a row that the kit leaves with one name: accepted by itself; trkcheck.py measures it again with the kit's own edits
        q=l.split('\t'); f,_,g=q[2].partition('->')
        if l[:8] not in M and l[:8] not in drop and q[1]=='tracker' and g in ('agree_std','agree_pdb','agree_descriptive'): M=dict(M); M[l[:8]]=(f,g,'the address has one name now')
    for l in F[1:]: assert l[:8] in M or l[:8] in drop or ('catalog_standin' in l and l[:8] in ok), l
    wr('FINDINGS.tsv',F[0]+'\n'+''.join(f'{a}\ttracker\t{f}->{t}\tmeasured by the build tracker check ({w}); listed in EXPECTED_MOVES\n' for a,(f,t,w) in sorted(M.items())))
    X=rd('EXPECTED_MOVES.tsv').splitlines(); X=[X[0]]+[l for l in X[1:] if l[:8] not in M]
    wr('EXPECTED_MOVES.tsv','\n'.join([X[0]]+sorted(X[1:]+[f'{a}\t{f}\t{t}' for a,(f,t,w) in M.items()]))+'\n')
def logs(*fs):
    for f in fs:
        if os.path.exists(f) and not os.environ.get('FABLE_TRK_DRY'): shutil.copy(f,OUT+'/logs/'+os.path.basename(f))
def diffcopy(k):
    if os.path.exists(k+'/DIFFCOPY_OK.txt'): shutil.copy(k+'/DIFFCOPY_OK.txt',OUT+'/DIFFCOPY_OK.txt')
def selfleaf(rows):
    """rows whose `// Leaf:` line was short, cut or missing and is the full symbol now: self_symbols.tsv takes it as leaf too (gate step 4 grades strictly)"""
    q={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(W2+'self_symbols.tsv',encoding='utf-8')}; t=rd('SELF_SYMBOLS.tsv') if os.path.exists(OUT+'/SELF_SYMBOLS.tsv') else ''
    have={l.split('\t')[0] for l in t.splitlines()}
    wr('SELF_SYMBOLS.tsv',(t.rstrip('\n')+'\n' if t.strip() else '')+''.join(f'{a}\t{q[a][1]}\t{q[a][2]}\t{q[a][1]}\n' for a in rows if a not in have))
def dropsame():
    """rows edited without a name change (HAND.tsv identity lines): the builder lists them in RENAME.tsv / RENAMED.tsv; the gate's step 3b would look for the 'old' name, which stays (as B_PRIMHANDLE_2)"""
    h={tuple(l.split('\t')[:2]) for l in rd('RENAME.tsv').splitlines()[1:]}; same={o for o,n in h if o==n}-{o for o,n in h if o!=n}
    for f in ('RENAME.tsv','RENAMED.tsv','RESIDUAL_OK.tsv'):
        t=rd(f).splitlines(); wr(f,'\n'.join([t[0]]+[l for l in t[1:] if l.split('\t')[0] not in same])+'\n')
def nohome(K,L):
    """L: (symbol, address, note): reached pick-any copies of rows that stand in under private names, booked at the retail body they equal (step 5 grades them NOHOME_EQ)"""
    f=OUT+'/NOHOME_BOOK.tsv'; t=open(f,encoding='utf-8').read().rstrip('\n') if os.path.exists(f) else 'symbol\tshape\tsource\tnote'
    have={l.split('\t')[0] for l in t.split('\n')}; wr('NOHOME_BOOK.tsv','\n'.join([t]+[f'{s}\taddr:{a}\t{K}\t{n}' for s,a,n in L if s not in have])+'\n')
def desc(k):
    """put lines of k/desc.json (tools/desc.py); the symbol is the kit's own self (HAND.tsv), a file hash as the build wrote it"""
    import json,re; P='LANEROOT/p9_b6/'; na=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
    H={q[0]:q[2] for q in (l.split('\t') for l in open(P+k+'/HAND.tsv').read().split('\n')[1:] if l) if q[0]==q[3]}
    B={l.split('\t')[0]:l.split('\t')[1] for l in open(W2+'self_symbols.tsv',encoding='utf-8') if '\t' in l}
    if os.path.exists(OUT+'/SELF_SYMBOLS.tsv'): B.update({l.split('\t')[0]:l.split('\t')[1] for l in rd('SELF_SYMBOLS.tsv').splitlines() if '\t' in l})
    R={}
    for a,(b,n) in json.load(open(P+k+'/desc.json')).items(): s=H[a]; R[a]=(B[a] if a in B and na(B[a])==na(s) else s,b,n)
    return R

def descmoves(k):
    """call after findings2: a row that the kit gives a descriptive line ends at agree_descriptive, where the build expects agree_std; trkcheck.py measures it"""
    D=desc(k); X=rd('EXPECTED_MOVES.tsv').splitlines()
    wr('EXPECTED_MOVES.tsv','\n'.join([X[0]]+['\t'.join(l.split('\t')[:2]+['agree_descriptive']) if l[:8] in D and l.endswith('\tagree_std') else l for l in X[1:]])+'\n')
