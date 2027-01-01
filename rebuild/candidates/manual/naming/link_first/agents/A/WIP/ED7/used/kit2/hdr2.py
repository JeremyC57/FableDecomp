"""hdr2.py STAGE : header additions of C_USED_2 behind switches that are off by default"""
import os,sys
W=os.environ['W'].rstrip('/')+'/'; st=sys.argv[1].rstrip('/')
p='rebuild/include/stlport/fable_containers.h'; t=open(W+p).read(); i=t.index('const forward_iterator_tag&) {\n#endif\n        if(first!=last) {'); j=t.index('#ifdef FABLE_RETAIL_STLP_VECTOR\n',i); b=t[i:j]
SW='FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_COPY_CALL'
C='''#if defined(%s)
                    // Nested opt-in (row 0x009B7B10 CArray<pair<unsigned long, unsigned long> >::DeallocateUnusedMemory, home 0x009B54E0): copy() is called
                    // out of line (0x009B3A10, with FABLE_RETAIL_STLP_BACK_INSERTER: declared as __fastcall). No layout change.
'''%SW
a1="#if defined(FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE) && defined(FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_COPY_PTRS)\n"
assert b.count(a1)==2
k=b.index(a1); b=b[:k]+C+'                    copy(first,last,position);\n#el'+b[k+1:]
k=b.index(a1[1:],b.index('copy(first,last,position);')+80) if 0 else b.rindex(a1); b=b[:k]+'#if defined(%s)\n                    copy(first,mid,position);\n#el'%SW+b[k+1:]
def one(b,x,y): assert b.count(x)==1,x; return b.replace(x,y)
n1='                    __uninitialized_copy(mid,last,this->_M_finish,_IsPODType());\n'; n2='                newFinish=__uninitialized_copy(first,last,newFinish,_IsPODType());\n'
for n in(n1,n2): b=one(b,n,'#ifdef %s\n'%SW+n.replace('(mid,last,','(const_cast<iterator>(mid),const_cast<iterator>(last),').replace('(first,last,','(const_cast<iterator>(first),const_cast<iterator>(last),')+'#else\n'+n+'#endif\n')
b=one(b,'No layout change.','The two copies into new storage\n                    // take the range as iterator: 0x009B2620 is the instance over pair<unsigned long, unsigned long>*. No layout change.')
o=st+'/'+p; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write(t[:i]+b+t[j:])
