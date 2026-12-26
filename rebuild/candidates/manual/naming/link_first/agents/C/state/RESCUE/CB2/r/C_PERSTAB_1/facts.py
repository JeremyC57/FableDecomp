import sys,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PERSTAB_1/'
sys.argv=['x']; exec(open(R+'tabs.py').read())
for t in ('0124f2f4','01239378','0125bab0','01268af0'):
    c=dw(int(t,16)-4); td=dw(c+12); print(t,'COL %08x TD %08x'%(c,td),rtti(int(t,16)))
P={}
for f,n in (('egor_pdb_names','Ego_r'),('fablewin_pdb_names','FableWin'),('egod_carved_names','Ego_d')):
    for l in open(W+'ghidra_out/%s.tsv'%f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: P.setdefault(q[1] if n!='Ego_d' else q[0],[]).append(n+(' 0x'+q[0].upper() if n!='Ego_d' else ''))
for l in open(R+'HAND0.tsv'):
    q=l.rstrip('\n').split('\t')
    print(q[0],'|',q[1],'|',q[2],'|',P.get(q[2]))
