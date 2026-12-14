# mega.py <megadir> [exclude file] : build a mega group from the sweep for the eligible set (no compile): units.tsv, head/new payloads
# (new = hybrid text via grp.py prep), PAIRS_head/new.tsv, OBJCMP.tsv, grade logs concatenated from the sweep chunks.
import os,sys,glob,json,subprocess
S=os.environ['S']; M=sys.argv[1]; P='/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/'
excl=set(open(sys.argv[2]).read().split()) if len(sys.argv)>2 and os.path.exists(sys.argv[2]) else set()
el=[l.split('\t') for l in open(S+'/naming/data/eligible.tsv').read().splitlines()]; el=[(u,a) for u,a in el if a not in excl]
os.makedirs(M+'/head',exist_ok=True); os.makedirs(M+'/new',exist_ok=True)
open(M+'/units.tsv','w').write(''.join(f'{a}\t{P}{u}\n' for u,a in el))
want={a:P+u for u,a in el}
pairs={'head':['row\tsymbol\ttarget'],'new':['row\tsymbol\ttarget']}; oc=['address\tverdict\told_sym\tnew_sym\trenames']; gl={'head':[],'new':[]}
for G in sorted(glob.glob(S+'/naming/sweep/c*')):
    if not os.path.exists(G+'/DONE'): continue
    us=dict(l.split('\t')[:2] for l in open(G+'/units.tsv').read().splitlines() if l.strip())
    mine=set(a for a,u in us.items() if want.get(a)==u)
    for w in ('head','new'):
        pairs[w]+=[l for l in open(f'{G}/PAIRS_{w}.tsv').read().splitlines()[1:] if l.split('\t')[0] in mine]
        gl[w]+=[l for l in open(f'{G}/{w}/grade.log',errors='replace').read().splitlines() if l[:8] in mine]
    oc+=[l for l in open(G+'/OBJCMP.tsv').read().splitlines()[1:] if l.split('\t')[0] in mine]
for w in ('head','new'):
    open(f'{M}/PAIRS_{w}.tsv','w').write('\n'.join(pairs[w])+'\n'); open(f'{M}/{w}/grade.sweep.log','w').write('\n'.join(gl[w])+'\n')
open(M+'/OBJCMP.tsv','w').write('\n'.join(oc)+'\n')
subprocess.run(['python3',S+'/naming/tools/grp.py','prep',M],check=True)
for w in ('head','new'): os.replace(f'{M}/{w}/grade.sweep.log',f'{M}/{w}/grade.log')
print(len(el),'units in mega group')
