"""selfchk.py KEEPFOLDER : callee lines of HAND.tsv whose new name is not the landed home's own name (self_symbols)"""
import os,sys,re
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s)
SS={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SS[q[0]]=q[1]
for l in open(os.environ['KEEP']+'/'+sys.argv[1]+'/HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]!=q[3] and q[3]<'0122b000' and A(SS.get(q[3],''))!=A(q[2]): print(q[0],q[3],'home:',SS.get(q[3]),'| new:',q[2])
