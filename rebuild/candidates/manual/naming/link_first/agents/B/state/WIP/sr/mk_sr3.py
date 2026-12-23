# split of the homes that are in no kit yet among the reading researchers SR15..SR18, by kit group; writes SR<n>/{HOMES.tsv,env.sh}
import csv,re,glob,os,collections
S='/opt/fable_lane/'; kit=collections.defaultdict(set)
for f in glob.glob(S+'codex_review/kits/B_*/EXPECTED_MOVES.tsv')+glob.glob(S+'codex_review/kits/B_*/TABLE_CHANGES.tsv')+glob.glob(S+'p9_b[4-7]/*/KIT.tsv')+glob.glob(S+'p9_b[4-7]/*/ROWS.txt')+glob.glob(S+'p9_b[4-7]/*/rows*.t*')+glob.glob(S+'p9_b4/k10/rows*.txt'):
    for a in re.findall(r'\b0[01][0-9a-f]{6}\b',open(f,errors='replace').read()): kit[a].add(f.replace(S,'')[:60])
P=[r for r in csv.DictReader(open(S+'sr/ASSIGN.tsv'),delimiter='\t') if r['wave'] in('1','2')]
fin={r['home']:(r['final'],r['reason']) for r in csv.DictReader(open(S+'sr/WAVE2_FINAL.tsv'),delimiter='\t')}
U=set(l.split('\t')[0] for l in open('/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/B/STRONG_LIST.tsv').read().split('\n')[1:] if l)
G=[]; tot=0; ink=0
for r in P:
    h=[a for a in r['home_addresses'].split(',') if a in U]; tot+=len(h); left=[a for a in h if a not in kit]; ink+=len(h)-len(left)
    if left: G.append((r,left))
print('homes wave 1+2',tot,'in a kit or being built',ink,'left',tot-ink,'groups',len(G), collections.Counter(r['builder'] for r,l in G for _ in l))
N=[15,16,17,18]; load={n:0 for n in N}; out={n:[] for n in N}
for r,l in sorted(G,key=lambda x:-(len(x[1])+0.4*len(x[0]['caller_addresses'].split(',')))):
    n=min(load,key=load.get); load[n]+=len(l)+0.4*len([c for c in r['caller_addresses'].split(',') if c]); out[n].append((r,l))
for n in N:
    d=f'{S}sr/SR{n}'; os.makedirs(d,exist_ok=True)
    with open(d+'/HOMES.tsv','w') as o:
        o.write('home\tplan_builder\twave\tgroups\tcallers\tscreen\tscreen_reason\tblockers\n')
        for r,l in out[n]:
            for a in l: f=fin.get(a,('-','-')); o.write('\t'.join([a,r['builder'],r['wave'],r['groups'],r['caller_addresses'],f[0],f[1][:300],r['blockers'] or ''])+'\n')
    open(d+'/env.sh','w').write(open(S+'sr/SR8/env.sh').read().replace('SR8',f'SR{n}'))
    print(n,sum(len(l) for _,l in out[n]),'homes',len(out[n]),'groups')
