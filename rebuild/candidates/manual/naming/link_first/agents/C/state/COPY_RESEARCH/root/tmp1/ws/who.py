"""who.py NAMEPART|ADDR ... : own names (leafhomes.tsv) and bound names (reloc_bindings.tsv) that hold the text or stand at the address"""
import sys,os,re
S='/tmp/claude-0/s/912842151751/scratchpad';W=S+'/wt_coord'
H=[l.rstrip('\n').split('\t') for l in open(S+'/tmp1/cps/leafhomes.tsv')];B=[l.rstrip('\n').split('\t') for l in open(W+'/rebuild/oracles/reloc_bindings.tsv')][1:]
for q in sys.argv[1:]:
    a=bool(re.fullmatch('[0-9a-f]{8}',q));n=0
    for x,s in H:
        if x==q or not a and q in s:print(x,'OWN',s);n+=1
        if n>25:break
    for b in B:
        t=b[1].lower().replace('0x','').zfill(8)
        if t==q or not a and q in b[0]:print(t,'used',b[0]);n+=1
        if n>50:print('...');break
