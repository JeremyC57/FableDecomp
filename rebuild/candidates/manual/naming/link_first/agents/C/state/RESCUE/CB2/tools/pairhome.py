"""pairhome.py KIT : pairs of the kit that take a call AWAY from the landed name of its target (home name = old name, target not renamed by the kit): the new text calls another function (C_IPTR_1 0095e260, 2026-12-25: const LowerBound lost)."""
import sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; R=S+'lanes/CB2/r/%s/'%K; H={}
for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t')
    if len(q)>1: H[q[0]]=q[1]
PD=[set(open(S+'research/pdbnames/%s.txt'%x,errors='replace').read().split()) for x in ('Ego_r','FableWin')]
N={l.split('=',1)[0].strip() for l in open(R+'ren.txt') if '=' in l}; n=0
for l in open(R+'pairs.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[1]!=q[2] and H.get(q[3])==q[1] and q[3] not in N:
        if all(q[2] in z for z in PD) and not any(q[1] in z for z in PD): print('HOME NAME OLD, call by the name of both PDBs',q[0],q[3],q[2][:160]); continue   # C_SIG_4 renames the home 0x00857F30 later
        n+=1; print('AWAY',q[0],q[3],q[1][:120],'->',q[2][:160])
print('PAIRHOME %s pairs away from a right name: %d'%(K,n))
