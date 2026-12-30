"""leaf.py [fix]: Leaf line of each source against self_symbols.tsv / the objects"""
import re,sys,os
S='SCRATCH/';N=S+'lanes/CB3/nc6/';I=S+'lanes/CB3/in/C_NCURE_6/src/'
self={}
for l in open(S+'wt_cb3_t/rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t');self[q[0].lower()]=q[1]
for l in open(N+'rows.txt'):
    r=l.split()[0];t=open(I+r+'.cpp').read();m=re.search(r'^// Leaf: *(\S+)',t,re.M);a=m[1] if m else None;b=self.get(r)
    if a!=b:
        print(r,a,'|',b)
        if 'fix' in sys.argv and b and (a is None or b.startswith(a)):
            t=re.sub(r'^// Leaf: *\S+',lambda _:'// Leaf: '+b,t,count=1,flags=re.M) if a else None
            if t is None:
                t=open(I+r+'.cpp').read();q=t.split('\n');k=next((i for i,x in enumerate(q) if x.startswith('//')),0);q.insert(k+1 if q[k].startswith('//') else k,'// Leaf: '+b);t='\n'.join(q)
            open(I+r+'.cpp','w').write(t)
