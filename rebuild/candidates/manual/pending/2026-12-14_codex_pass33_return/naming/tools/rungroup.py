# rungroup.py <gNN> [rows comma list] : build $S/naming/<gNN> from data/groups.tsv (or the given rows), run the pipeline, drop rows that
# are not clean or that cause a tracker regression, rerun until stable (max 4 rounds). Dropped rows -> <G>/DROPPED.tsv (address reason).
import os,sys,subprocess,csv,shutil,re,collections
S=os.environ['S']; D=S+'/naming/data/'; T=S+'/naming/tools/'; g=sys.argv[1]; G=f'{S}/naming/{g}'
P='/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/'
if len(sys.argv)>2: rows=sys.argv[2].split(',')
elif os.path.exists(D+f'rows_{g}.txt'): rows=open(D+f'rows_{g}.txt').read().split()
else: rows=next(l.split('\t')[4].split(',') for l in open(D+'groups.tsv').read().splitlines() if l.split('\t')[0]==g)
unit={l.split('\t')[1]:l.split('\t')[0] for l in open(D+'eligible.tsv').read().splitlines()}
sw={r['address']:r for r in csv.DictReader(open(D+'sweep_rows.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if unit.get(r['address'])==r['unit']}
renamed=set(l.split('\t')[0] for l in open(D+'sweep_renames.tsv').read().splitlines()[1:])
if (os.path.exists(G+'/notes') or os.path.exists(f'{S}/naming/{g}.claim')) and not os.environ.get('FORCE'):
    import time
    # another queue owns this group: wait until its notes exist (so the caller's follow-up steps cannot disturb a run), then leave
    while not os.path.exists(G+'/notes'): time.sleep(20)
    time.sleep(30); print(f'{g}: built by another queue'); sys.exit(0)
open(f'{S}/naming/{g}.claim','w').write(str(os.getpid()))
if os.path.exists(G): shutil.rmtree(G)
os.makedirs(G+'/leafonly'); dropped=[]
# follow-up rows without a Codex unit (data/extra_rows.tsv: group, address, old class token, new class token): the landed source and
# test with that token respelt and nothing else (minimal form), so a renamed class keeps one name across every landed row
import glob
extra={}
if os.path.exists(D+'extra_rows.tsv'):
    for l in open(D+'extra_rows.tsv').read().splitlines():
        q=l.split('\t')
        if len(q)>=4 and q[0]==g: extra.setdefault(q[1],[]).append((q[2],q[3]))
os.makedirs(G+'/ovr')
for a,subs in extra.items():
    if a not in rows: rows.append(a)
    unit[a]='-'
    src=glob.glob(f'/home/user/FableDecomp/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]; tst=glob.glob(f'/home/user/FableDecomp/rebuild/tests/{a[:2]}/{a[2:4]}/*_{a}_test.cpp')
    for f,o in [(src,f'{G}/ovr/{a}.cpp')]+[(x,f'{G}/ovr/{a}_test.cpp') for x in tst]:
        t0=open(f,encoding='utf-8',newline='').read(); t1=t0
        for old_,new_ in subs: t1=re.sub(r'(?<![A-Za-z0-9_])'+re.escape(old_)+r'(?![A-Za-z0-9_])',new_,t1)
        if f==src and '// Descriptive:' not in t1 and os.path.exists(D+'desc_manual.tsv'):
            dm=[l.split('\t') for l in open(D+'desc_manual.tsv').read().splitlines() if l.startswith(a+'\t')]
            ml=re.search(r'^//\s*Leaf:.*\n',t1,re.M)
            if dm and ml: t1=t1[:ml.end()]+'// Descriptive: '+dm[0][3]+'\n'+t1[ml.end():]
        if t1!=t0 or f==src: open(o,'w',encoding='utf-8',newline='').write(t1)
for a in rows:
    if a not in renamed and a in sw: open(f'{G}/leafonly/{a}','w').write(sw[a]['new_self'])
for rnd in range(5):
    open(G+'/units.tsv','w').write(''.join(f'{a}\t{P}{unit[a]}\n' for a in rows))
    for a in list(extra):
        if a not in rows: extra.pop(a)
    shutil.rmtree(G+'/stage',ignore_errors=True)
    r=subprocess.run([T+'run.sh',G,g],capture_output=True,text=True); open(f'{G}/run_{rnd}.log','w').write(r.stdout+r.stderr)
    if 'deletes;' not in (open(G+'/census.log').read() if os.path.exists(G+'/census.log') else ''): raise SystemExit('census failed: '+open(f'{G}/run_{rnd}.log').read()[-600:])
    drop={}; releaf=False
    for l in open(G+'/ROWS.tsv').read().splitlines()[1:]:
        q=l.split('\t')
        if q[1]!='SAME': drop[q[0]]=f'NOT_SAME after the merge: objcmp {q[1]}'
        elif 'MATCH' not in q[4]: drop[q[0]]=f'GRADE: {q[4]} (header verdict worse than HEAD, leaf mismatch or not genuine)'
        elif q[5]!='PASS': drop[q[0]]=f'TEST: {q[5]} with the landed test and with the Codex test'
    for l in open(G+'/PK.tsv').read().splitlines():
        q=l.split('\t'); a=q[0]; d=dict(x.split('=',1) for x in q[1:] if '=' in x)
        if int(d.get('NEQ','0') or 0)>int(d.get('head_NEQ','0') or 0): drop.setdefault(a,f"PK: {d.get('NEQ')} NEQ copies (HEAD {d.get('head_NEQ')})")
        elif int(d.get('gained_holds','0') or 0)>0: drop.setdefault(a,f"PK: {d.get('gained_holds')} gained copies not EQ and reachable")
    ren=[l.split('\t') for l in open(G+'/RENAMES.tsv').read().splitlines()[1:]]
    renamers=set(x[0] for x in ren); selfl=set(l.split('\t')[0] for l in open(G+'/SELF_SYMBOLS.tsv').read().splitlines() if l.strip())
    for l in open(G+'/FORMS.tsv').read().splitlines()[1:]:
        q=l.split('\t')
        if q[1]=='hybrid' and q[0] not in renamers:
            # nothing left to rename on current HEAD: no body port. With a self line to add the row becomes leaf-only, else it is dropped
            if q[0] in selfl:
                ns=next((r.split('\t')[7] for r in open(G+'/ROWS.tsv').read().splitlines()[1:] if r.split('\t')[0]==q[0]),'')
                if ns: open(f'{G}/leafonly/{q[0]}','w').write(ns); releaf=True; continue
            drop.setdefault(q[0],'NO_RENAME_LEFT: on current HEAD the unit changes no symbol of the object; replacing the body would be a text port with no naming effect')
    for x in ren:
        for v in ('NO_DESCRIPTIVE','NO_DESCRIPTIVE_MARK','ANON_HASH_UNPROVEN','OLD_PDB_NEW_NOT','NEW_IS_STANDIN'):
            if v in x[-1].split(';'): drop.setdefault(x[0],f'NAME: {v} at {x[1]}: {x[4][:160]}')
    for l in open(G+'/TRACKER_BAD.txt').read().splitlines():
        t=l.split(' ',2)[1]; hit=[x[0] for x in ren if x[1]==t] or ([t] if t in rows else [])
        for a in hit: drop.setdefault(a,'TRACKER: '+l[:300])
    for l in open(G+'/VT.tsv').read().splitlines():
        q=l.split('\t')
        if len(q)>3 and not q[3].endswith(': 0'): drop.setdefault(q[0],f'VFTABLE: vtgate2 has BAD lines HEAD lacks ({q[1]} / {q[2]})')
    at=open(G+'/apply_table_dry.log').read()
    m=re.search(r"multi-target before (\d+) after (\d+) new (\[.*\])",at)
    if m and m.group(1)!=m.group(2):
        for s in re.findall(r"'([^']+)'",m.group(3)):
            for x in ren:
                if s in x[4].split(' | '): drop.setdefault(x[0],f'MULTI_TARGET: {s} would be bound at two addresses')
    if 'misses 0' not in at: print('apply_table misses!',at[-300:])
    lk=open(G+'/LINK.txt').read()
    for l in open(G+'/LINK_NEW_DUPS.tsv').read().splitlines():
        q=l.split('\t')
        if len(q)==3:
            ing=[a for a in q[1:] if a in rows]
            for a in (ing if len(ing)<2 else ing[:1]): drop.setdefault(a,f'LINK: LNK2005 {q[0]} defined in {q[1]}.obj and {q[2]}.obj (HEAD link has no such duplicate)')
    print(f'round {rnd}: {len(rows)} rows, drop {len(drop)}; {lk.strip()[-90:]}')
    if not drop and not releaf: break
    for a,why in drop.items(): dropped.append((a,why)); rows.remove(a)
    # dropping a row can leave its closure partners inconsistent: the next round's tracker run decides
pre=open(D+f'predrop_{g}.tsv').read().splitlines()[1:] if os.path.exists(D+f'predrop_{g}.tsv') else []
open(G+'/DROPPED.tsv','w').write('address\tunit\treason\n'+''.join(l+'\n' for l in pre)+''.join(f'{a}\t{unit[a]}\t{w}\n' for a,w in dropped))
print('final',len(rows),'rows; dropped',len(dropped)); print(open(G+'/moves.log').read()[:300])
