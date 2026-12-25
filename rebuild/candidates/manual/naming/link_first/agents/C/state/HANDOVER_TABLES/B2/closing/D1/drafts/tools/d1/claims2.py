"""claims.py KIT: every claim line of each row and header of a kit in COORDINATION_CLAIMS.tsv of wt_cb3: last line first; '!!' when the last line is not account C"""
import sys,re,os
S='SDIR'; I=S+'/lanes/CB3/in/'+sys.argv[1]+'/'; X=[l.split('\t') for l in open(S+'/lanes/CB3/d1/claimsrc/CLAIMS.tsv',errors='replace').read().splitlines()]
for k in open(I+'rows.txt').read().split()+['engine/'+h for h in sorted(os.listdir(I+'hdr'))]:
    v=[(i+1,q[0],q[1],q[4] if len(q)>4 else '',' '.join(q[5:])[:110]) for i,q in enumerate(X) if len(q)>2 and k in q[2]]
    c=v[-1:] ; print('  ' if v and v[-1][2]=='C' else '!!',k,len(v),'|',v[-1] if v else '-','| others:',[(a[0],a[2],a[3]) for a in v[:-1] if a[2]!='C'][-3:])
