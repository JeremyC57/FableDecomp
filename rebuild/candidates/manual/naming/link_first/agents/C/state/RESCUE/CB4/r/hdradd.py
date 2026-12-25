"""hdradd: add(header, anchor, text): copy of the shared header with text put before the anchor; every FABLE_STATIC_ASSERT below keeps its old line number (_AT)"""
import re
def add(src,dst,anchor,text):
    t=open(src).read().replace('\r\n','\n'); assert t.count(anchor)==1,(src,t.count(anchor)); i=t.index(anchor); n=t[:i].count('\n')+1; o=[]
    for k,l in enumerate(t[i:].split('\n')): o.append(re.sub(r'^(\s*)FABLE_STATIC_ASSERT\(',lambda m:f'{m[1]}FABLE_STATIC_ASSERT_AT({n+k}, ',l))
    open(dst,'w').write(t[:i]+text+'\n'.join(o))
