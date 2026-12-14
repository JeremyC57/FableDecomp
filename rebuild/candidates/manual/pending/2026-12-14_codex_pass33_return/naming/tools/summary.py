# summary.py : $S/naming/top/SUMMARY.md from the committed group folders (naming/gNN) and NOT_APPLIED.tsv
import os,glob,collections,re
S=os.environ['S']; N='/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/naming/'
rows=0; mv=collections.Counter(); L=['| Group | Rows | Forms | Tests | Status moves | To agree_pdb | To agree_std | To agree_descriptive | Residual binders |','|---|---:|---|---|---:|---:|---:|---:|---:|']
tot=collections.Counter()
for d in sorted(glob.glob(N+'g[0-9][0-9]')):
    g=os.path.basename(d)
    gt=[l.split('\t') for l in open(d+'/GATES.tsv').read().splitlines()[1:]]
    fm=[l.split('\t') for l in open(d+'/FORMS.tsv').read().splitlines()[1:]] if os.path.exists(d+'/FORMS.tsv') else [[x[0],'minimal','landed'] for x in gt]
    m=[l.split('\t') for l in open(d+'/EXPECTED_MOVES.tsv').read().splitlines()[1:]]
    c=collections.Counter(x[2] for x in m); res=sum(1 for l in open(d+'/CENSUS.tsv').read().splitlines()[1:] if l.split('\t')[3]!='-') if os.path.exists(d+'/CENSUS.tsv') else 0
    f=collections.Counter(x[1] for x in fm); t=collections.Counter(x[2] for x in fm)
    L.append(f"| {g} | {len(gt)} | {', '.join(f'{v} {k}' for k,v in f.most_common())} | {', '.join(f'{v} {k}' for k,v in t.most_common())} | {len(m)} | {c['agree_pdb']} | {c['agree_std']} | {c['agree_descriptive']} | {res} |")
    rows+=len(gt); tot['moves']+=len(m); tot.update({k:v for k,v in c.items()}); tot['res']+=res
    for k,v in f.items(): tot['form_'+k]+=v
    for k,v in t.items(): tot['test_'+k]+=v
L.append(f"| **total** | **{rows}** | {tot['form_hybrid']} hybrid, {tot['form_leaf-only']} leaf-only, {tot['form_minimal']} minimal | {tot['test_landed']} landed, {tot['test_codex']} codex | **{tot['moves']}** | **{tot['agree_pdb']}** | **{tot['agree_std']}** | **{tot['agree_descriptive']}** | {tot['res']} |")
na=[l.split('\t') for l in open(S+'/naming/top/NOT_APPLIED.tsv').read().splitlines()[1:]]
def cls(r):
    r=re.sub(r'^g\d\d: ','',r); return re.split(r'[: ]',r,1)[0]
nc=collections.Counter(cls(x[2]) for x in na)
out=['# Codex pass 33 naming: closing summary','',f'{rows} landed rows staged and gated in {len(L)-3} groups; {len(na)} units not applied (`NOT_APPLIED.tsv`).','']+L+['','## Not applied, by reason','','| Reason | Units |','|---|---:|']+[f'| {k} | {v} |' for k,v in nc.most_common()]
open(S+'/naming/top/SUMMARY.md','w').write('\n'.join(out)+'\n'); print('\n'.join(out))
