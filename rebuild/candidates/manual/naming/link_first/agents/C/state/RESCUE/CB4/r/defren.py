import os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
P={}
for f,n in (('egor_pdb_names.tsv','Ego_r'),('fablewin_pdb_names.tsv','FableWin'),('egod_carved_names.tsv','Ego_d')):
    for l in open('ghidra_out/'+f,errors='replace'):
        for x in l.rstrip('\n').split('\t'):
            if x[:1]=='?': P.setdefault(x,set()).add(n)
H={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if l.count('\t')}
in2=set(os.path.splitext(f)[0] for f in os.listdir(L+'in/C_DEFTAB_2F/src'))
out=['home\told_name\tpdb_name\tpdb_sets\tslot\ttable\tkit']; seen={}; n={}
for l in open(L+'r/defslots.tsv'):
    o,c,t,s,a,old,new=l.rstrip('\n').split('\t')
    if a in seen:
        if seen[a]!=new: print('TWO',a,seen[a],new)
        continue
    seen[a]=new
    if old==new: continue
    p=P.get(new)
    if not p and new.startswith('??_G'): p={x+' (??_E)' for x in P.get('??_E'+new[4:],())}
    if P.get(old): print('OLD IN PDB',a,old,P[old],new)
    if not p: print('NOPDB',a,old,new)
    if a in H and H[a]!=old: print('HEAD now',a,H[a],'/',old)
    out.append('\t'.join([a,old,new,', '.join(sorted(p or ['none'])),s,t,'C_DEFTAB_2' if a in in2 else 'later kit of the group']))
    k=(s,a in in2,len(p or ())); n[k]=n.get(k,0)+1
open(L+'r/DEF_RENAMES.tsv','w').write('\n'.join(out)+'\n'); print(len(out)-1,sorted(n.items()))
