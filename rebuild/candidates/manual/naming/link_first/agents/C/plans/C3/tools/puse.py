"""puse.py: further landed rows whose active text declares a landed name P that will change (they spell the address P today). Appends dir=puse lines."""
import sys,os,re,json,collections
sys.dont_write_bytecode=True; sys.path.insert(0,'tools'); import active as A, locate as L, ov, calls
R=[l.rstrip('\n').split('\t') for l in open('tmp/decide.tsv')][1:]; S=[r for r in R if r[1]=='self']
I=calls.index(); n=0; o=open('tmp/puse.tsv','w')
for i,_,h,P,X,N in S:
    for c in sorted(I[h]):
        if c not in ov.ent: continue
        s='rebuild/src/compiled/'+ov.ent[c]['Source']
        t=L.text(L.W+'/'+s) or ''
        hit,_m=A.find(s,P)
        if hit: o.write('\t'.join([i,'puse',h,P,P,N,c,hit[0][0],str(hit[0][1])])+'\n'); n+=1
print(n)
