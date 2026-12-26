"""speccls.py KIT...: before the build, the catalog class of every spec.tsv line against the class in the row's new own name (HAND.tsv self line). catmod.py says the same only after the build. 0 needed."""
import os,re,sys
L=os.environ['L']
def cls(n):
    m=re.match(r'\?\?(?:_[GE]|[01])(.+?)@@',n) or re.match(r'\?(?!\?)[^@?]+@(?!@)(.+?)@@',n)
    if not m or '?$' in n.split('@@')[0]: return None
    return '::'.join(reversed(m[1].split('@')))
for k in sys.argv[1:]:
    new={}; bad=n=0
    for l in open(L+'/k/%s/HAND.tsv'%k):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[0]==q[3]: new[q[0]]=q[2]
    for l in open(L+'/k/%s.spec.tsv'%k):
        q=l.rstrip('\n').split('\t')
        if len(q)<3 or q[1][:1]=='=' or q[0] not in new: continue
        c=cls(new[q[0]]); n+=1
        if c and c.split('::')[-1]!=q[1].split('::')[-1]: bad+=1; print(k,q[0],'catalog',q[1],'name',new[q[0]][:110])
    print(k,'spec lines read',n,'other class',bad)
