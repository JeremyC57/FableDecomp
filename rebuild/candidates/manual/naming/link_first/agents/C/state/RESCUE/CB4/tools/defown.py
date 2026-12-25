"""defown.py KIT...: new own names (names.txt) that a landed object outside the kit already DEFINES (gate step 6b, S2_CST-2). Orphan cache index of orph.py; rows of the kit are marked."""
import os,sys,pickle
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'
D,have=pickle.load(open(L+'r/orph_index.pkl','rb')); H={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t'); H.setdefault(c[0],c[1])
for k in sys.argv[1:]:
    rows=set(open(L+f'in/{k}/rows.txt').read().split()); n=0
    for l in open(L+f'in/{k}/names.txt'):
        if '=' not in l: continue
        a,s=l.strip().split('=',1)
        if H.get(a)==s: continue
        for r,x in sorted({(r,x) for r,x in D.get(s,()) if x.upper()!='U' and r!=a}): n+=1; print(k,a,'defined in',r,x,'IN KIT' if r in rows else '',s[:90],'| self',H.get(r,'-')[:70])
    print('==',k,n)
