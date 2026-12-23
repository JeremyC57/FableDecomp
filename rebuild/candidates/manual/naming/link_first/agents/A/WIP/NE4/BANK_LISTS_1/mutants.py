"""mutants.py : every wrong body must FAIL the row's test (tree root; FABLE_ROOT). One change in the row's source, in libpk/CStreamSoundBank.h or in libpk/PKCTRKeyedList.h, put into the test text; no tree file is written"""
import os,re
src=open(os.environ['KEEP']+'/CONTAINERS_1/mutants.py').read(); i=src.index("m('00c18a40'"); j=src.index('bad=0; rows='); head,tail=src[:i],src[j:]
UNIT={}; HD={h:open('rebuild/include/libpk/'+h).read().replace('\r\n','\n') for h in('PKCTRKeyedList.h','CStreamSoundBank.h')}
def flat(s): # the row's text with the two headers put in place of their includes
    m=re.search(r'#include "\.\./(src/[^"]+)"[^\n]*\n',s)
    if m: s=s.replace(m[0],open('rebuild/'+m[1]).read())
    s=s.replace('#include "libpk/CStreamSoundBank.h"',HD['CStreamSoundBank.h'],1); return s.replace('#include "libpk/PKCTRKeyedList.h"\n',HD['PKCTRKeyedList.h'],1)
a_="s=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%('00c32bf0' if a=='00c32f10' else a))[0]).read()"; assert a_ in tail; tail=tail.replace(a_,a_.replace('s=open','s=flat(open')+')')
exec(head)
def gen():
    X='(static_cast<const T*>(%s)->*Getter)()'
    for q in('00c0fc90 00c0fcb0 00c0fcd0 00c0fcf0 00c0fc00 00c0fc70','00c0f860 00c0f880 00c0f8a0 00c0f8c0 00c0f7d0 00c0f840','00c0fa60 00c0fa80 00c0faa0 00c0fac0 00c0f9d0 00c0fa40','00c0f660 00c0f680 00c0f6a0 00c0f6c0 00c0f5d0 00c0f640'):
        e,l,ke,kl,tr,fi=q.split(); mk=e=='00c0f660'; P='    return %s'%X; eq=P%'a'+' == '+X%'b'; lt=P%'a'+' < '+X%'b'
        if mk: m(e,('    return a == b','    return a != b'),('    return a == b','    return '+X%'a'+' == '+X%'b')); m(l,('return x < y','return x > y'),('return x < y','return 0'),(' == (y->',' != (y->'),('return (x->*Getter)() < ','return (x->*Getter)() > '),('return (x->*Getter)() < (y->*Getter)()','return (long)(x->*Getter)() < (long)(y->*Getter)()'))
        else: m(e,(eq,eq.replace('==','!=')),(eq,'    return a == b'),(eq,eq.replace('==','<='))); m(l,(lt,lt.replace(' < ',' > ')),(lt,lt.replace(' < ',' <= ')),(lt,lt.replace('return ','return (long)').replace(' < ',' < (long)')))
        kq='return *static_cast<const V*>(key) == '+X%'item'; kk=kq.replace('==','<')
        m(ke,(kq,kq.replace('==','!=')),(kq,kq.replace('==','>='))); m(kl,(kk,kk.replace(' < ',' <= ')),(kk,kk.replace(' < ',' > ')),(kk,kk.replace('return ','return (long)').replace(' < ',' < (long)')))
        m(tr,('source->GetCount() + m_pImpl->GetCount()','source->GetCount()'),('        Add(item);\n',''),('        source->Remove(item);\n        Add(item);','        Add(item);\n        source->Remove(item);\n        Add(item);'))
        m(fi,('FindByKey(this, &key)','FindByKey(m_pImpl, &key)'),('FindByKey(this, &key)','FindByKey(this, (const void*)key)'))
    for c,L in(('CBufferedSampleList','00c0fdf0 00c0fe40 00c0ff80 00c0f4d0 00c0fd10'),('CDriverList','00c0fe90 00c0f580 00c0fb80 00c0f040 00c0fd50'),('CDeferredTriggerList','00c0fee0 00c0f780 00c0fba0 00c0f050 00c0fd90'),('CDriverGroupList','00c0ff30 00c0f980 00c0fbc0 00c0f060 00c0fdd0')):
        p,d,g,md,mg=L.split(); k='allocator' if c=='CDriverGroupList' else 'mode'
        ln=[x for x in HD['CStreamSoundBank.h'].split('\n') if x.startswith('    %s('%c)][0].split(' //')[0].rstrip(); dl='    virtual ~%s() { }'%c
        m(p,(ln,ln.replace('m_container(%s) { }'%k,'m_container(0) { }')),(ln,ln.replace('(&m_container)','(0)')),(ln,ln.replace(' { }',' { *(void**)this = 0; }')))
        m(d,(dl,dl.replace('{ }','{ m_container.~%s(); }'%('PKCTRRedblackTree' if k=='allocator' else 'PKCTRMorphable'))),(dl,dl.replace('{ }','{ operator delete(this); }')))
        m(g,(dl,dl.replace('{ }','{ operator delete(this); }')))
        T='PKCTRMultiKeyedList' if c=='CDriverList' else 'PKCTRKeyedList'; dl='    virtual ~%s() { }'%T
        m(md,(dl,dl.replace('{ }','{ this->m_pImpl = 0; }')),(dl,dl.replace('{ }','{ operator delete(this); }')),(dl,dl.replace('{ }','{ delete this->m_pImpl; }'))); m(mg,(dl,dl.replace('{ }','{ operator delete(this); }')),(dl,dl.replace('{ }','{ this->m_pImpl = 0; }')))
    for a,x,y in(('00c0f2b0','MorphToArray(this)','MorphToTree(this)'),('00c0f2b0','MorphToArray(this)','MorphToArray(m_pImpl)'),('00c0f2c0','MorphToTree(this)','MorphToArray(this)'),('00c0f2d0','Find(this, item)','FindByKey(this, item)'),('00c0f2d0','Find(this, item)','Find(m_pImpl, item)'),('00c0f310','Add(this, item)','Remove(this, item)'),
                 ('00c0f310','Add(this, item)','Add(item, this)'),('00c0f330','GetFirst())','GetLast())'),('00c0f340','GetLast())','GetFirst())'),('00c0f350','(index)','(-index)'),('00c0f360','Reserve(count)','Reserve(0)'),('00c0f370','return m_pImpl->GetCount()','return m_pImpl->GetCount() + 1'),('00c0ef90','PKCTRList()\n{\n','PKCTRList()\n{\n    m_pImpl = 0;\n')): m(a,(x,y))
gen()
exec(tail)
