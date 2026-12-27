# bcmp.py: per address, the name my kits bind (names.txt) against the names in B's hand-over HAND.tsv files (target col); lists the differing ones
import glob,collections
S='/tmp/claude-0/s/912842151751/scratchpad/';L=S+'lanes/CB4/';B=S+'wt_coord/rebuild/candidates/manual/naming/link_first/agents/B/state/HANDOVER_2026-12-23/'
h={l.split('\t')[0]:l.split('\t')[1] for l in open(L+'r/head_self.tsv') if '\t' in l}
b=collections.defaultdict(lambda:collections.defaultdict(set))
for f in glob.glob(B+'*/HAND.tsv'):
    for l in open(f):
        r=l.rstrip('\n').split('\t')
        if len(r)>3 and len(r[3].strip())==8: b[r[3].strip()][r[2]].add(f.split('/')[-2])
for f in sorted(glob.glob(L+'in/*/names.txt')):
    k=f.split('/')[-2]; n=eq=0; D=[]
    if k in('C_R3PLAIN_2','C_FOREACH_1','C_MAPX','C_MAPY'): continue
    for l in open(f):
        if '=' not in l: continue
        a,x=l.strip().split('=',1)
        if a in b:
            n+=1
            if x in b[a]: eq+=1
            else: D.append((a,x,b[a]))
    print('##',k,'shared addresses',n,'equal',eq,'differ',len(D))
    for a,x,z in D:
        print('  ',a,'\n     me',x[:300],'(HEAD)' if h.get(a)==x else '')
        for y,w in z.items(): print('     B ',y[:300],','.join(sorted(w)),'(HEAD)' if h.get(a)==y else '')
