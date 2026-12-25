# held.py KIT|ROWFILE...: files (and rows) shared with kits that are gated and wait for A
import os,sys,subprocess
G=os.environ['L']+'/../../wt_cb4'; TR=[x for x in subprocess.run(['git','-C',G,'ls-tree','-r','--name-only','origin/FullDecomp-C','rebuild/candidates/manual/pending','rebuild/candidates/manual/naming/link_first/agents'],capture_output=True,text=True).stdout.split('\n') if x.endswith('/FILES.tsv')]
KD=os.environ['KITS']; L=os.environ['L']; H='C_RES_1 E1_CALLS_2 C_MOVIEDTOR_1 E2_GETSUBDEF_2 C_LHNET_2 C_CHUNKEDFILE_2 C_GUILDWILL_1 E2_STHINGBODY_1 E1_CALLS_3 C_SPAWNEDHDR_1'.split()+open(L+'/held_more.txt').read().split() if os.path.exists(L+'/held_more.txt') else 'C_RES_1 E1_CALLS_2 C_MOVIEDTOR_1 E2_GETSUBDEF_2 C_LHNET_2 C_CHUNKEDFILE_2 C_GUILDWILL_1 E2_STHINGBODY_1 E1_CALLS_3 C_SPAWNEDHDR_1'.split()
def files(k):
    p=f'{KD}/{k}/FILES.tsv'; 
    if os.path.exists(p): s=open(p).read()
    else:
        q=[x for x in TR if f'/{k}/' in x]
        if not q: return None
        s=subprocess.run(['git','-C',G,'show','origin/FullDecomp-C:'+q[0]],capture_output=True,text=True).stdout
    return {l.split('\t')[0] for l in s.splitlines()[1:]}
F={k:files(k) for k in H}; print('no folder:',[k for k in H if F[k] is None])
for a in sys.argv[1:]:
    if os.path.isfile(a): R=set(open(a).read().split()); hit={k:sorted(r for r in R if any('_'+r+'.cpp' in f for f in (F[k] or ()))) for k in H}
    else: X=files(a); hit={k:sorted(X&(F[k] or set())) for k in H if k!=a}
    print(a,{k:v for k,v in hit.items() if v} or 'nothing shared')
