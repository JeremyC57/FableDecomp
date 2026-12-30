# lay.py: the three staged parts -> one set: src/ROW.cpp tests/ROW.cpp hdr/, head/ROW.cpp; later part wins; prints shared files whose texts differ
import os,re,hashlib,shutil
S='SCRATCH';L=S+'/lanes/CB3/';X=L+'ne1/';H=S+'/wt_cb3_t/'
for d in('st/src','st/tests','st/hdr','head','headt'):shutil.rmtree(X+d,1);os.makedirs(X+d)
seen={}
for k in '123':
    D=L+'ord/C_NENGINE_%s/'%k
    for r,_,F in os.walk(D+'rebuild'):
        for f in F:
            p=os.path.relpath(r+'/'+f,D);seen.setdefault(p,[]).append((k,open(r+'/'+f,errors='surrogateescape').read()))
o=open(X+'files.tsv','w')
for p,v in sorted(seen.items()):
    h=open(H+p,errors='surrogateescape').read() if os.path.exists(H+p) else None
    t=v[-1][1]
    st='same as HEAD' if t==h else 'changed'
    dd=' '.join('%s:%s'%(k,'=H' if x==h else '=last' if x==t else 'OTHER') for k,x in v)
    m=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',p)
    if m:
        a=m[1];q='tests' if m[2] else 'src'
        open(X+'st/%s/%s.cpp'%(q,a),'w',errors='surrogateescape').write(t)
        if h is not None:open(X+('headt' if m[2] else 'head')+'/%s.cpp'%a,'w',errors='surrogateescape').write(h)
        o.write('%s\t%s\t%s\t%s\t%s\n'%(a,q,st,dd,p))
    else:
        if p.endswith('.h'):open(X+'st/hdr/'+os.path.basename(p),'w').write(t)
        o.write('-\toth\t%s\t%s\t%s\n'%(st,dd,p))
    if len(v)>1 or t==h:print(m[1] if m else p,'test' if '_test' in p else '',st,dd)
