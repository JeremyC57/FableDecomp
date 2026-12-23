#!/usr/bin/env python3
"""edit.py : (tree root, after NE3_ITEM_LISTS_1) the source edits of NE3_BANK_LISTS_1"""
import glob,os,re,subprocess,sys
H=os.path.dirname(os.path.abspath(__file__)); K='kit NE3_BANK_LISTS_1, 2026-12-23'
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def inc(a): return '#include "../%s"\n'%row(a)[len('rebuild/'):]
def rd(a): return open(row(a),newline='').read().replace('\r\n','\n')
def wr(a,t): open(row(a),'w',newline='').write(t)
def oldleaf(a):
    m=re.search(r'^// Leaf: (\S+)',rd(a),re.M); return m[1] if m else 'a function without a // Leaf: line'
LEAF={}
def head(a,line,leaf,ident,was='',flags='',extra=''):
    LEAF[a]=leaf; o=oldleaf(a); s=was or 'the self was %s.'%o
    return '// %s\n// Leaf: %s\n%s// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n// Identity: descriptive, libpk has no PDB or RTTI. %s\n// Naming (%s): %s\n%s'%(line,leaf,flags and '// Flags: %s\n'%flags,a.upper(),LEN[a],ident,K,s,extra)
BI='#define FABLE_RETAIL_BANK_LISTS\n#include "libpk/CStreamSoundBank.h"\n\n'
TP='template <class T, class V, const V& (T::*Getter)() const>\n'
#   class, template, item, key type, getter, mangled middle class, table, middle table, noun, comparators IsEqual IsLess IsKeyEqual IsKeyLess TransferAllFrom FindByKey, ctor dtor ??_G, middle dtor ??_G, ctor argument
L=[('CBufferedSampleList','PKCTRKeyedList','CBufferedSample','unsigned long','GetPosition','?$PKCTRKeyedList@UCBufferedSample@@K$1?GetPosition@1@QBEABKXZ@@','012B2560','012B2440','position','buffered sample','00c0fc90 00c0fcb0 00c0fcd0 00c0fcf0 00c0fc00 00c0fc70','00c0fdf0 00c0fe40 00c0ff80','00c0f4d0 00c0fd10','long mode','+0x38'),
   ('CDriverList','PKCTRMultiKeyedList','CDriver','CSample*','GetSample','?$PKCTRMultiKeyedList@UCDriver@@PAUCSample@@$1?GetSample@1@QBEABQAU2@XZ@@','012B2350','012B2488','sample','driver','00c0f660 00c0f680 00c0f6a0 00c0f6c0 00c0f5d0 00c0f640','00c0fe90 00c0f580 00c0fb80','00c0f040 00c0fd50','long mode','+0x50'),
   ('CDeferredTriggerList','PKCTRKeyedList','CDeferredTrigger','unsigned long','GetKey','?$PKCTRKeyedList@UCDeferredTrigger@@K$1?GetKey@1@QBEABKXZ@@','012B23A0','012B24D0','key','deferred trigger','00c0f860 00c0f880 00c0f8a0 00c0f8c0 00c0f7d0 00c0f840','00c0fee0 00c0f780 00c0fba0','00c0f050 00c0fd90','long mode','+0x60'),
   ('CDriverGroupList','PKCTRKeyedList','CDriverGroup','unsigned long','GetNumber','?$PKCTRKeyedList@UCDriverGroup@@K$1?GetNumber@1@QBEABKXZ@@','012B23F0','012B2518','number','driver group','00c0fa60 00c0fa80 00c0faa0 00c0fac0 00c0f9d0 00c0fa40','00c0ff30 00c0f980 00c0fbc0','00c0f060 00c0fdd0','PKCTRAllocator* allocator','+0x74')]
G='(static_cast<const T*>(%s)->*Getter)()'
def lists():
    for C,TM,T,V,g,M,t,tm,key,noun,cmp_,con,mid,arg,off in L:
        I='%s<%s, %s, &%s::%s>'%(TM,T,V,T,g); A=dict(zip('IsEqual IsLess IsKeyEqual IsKeyLess TransferAllFrom FindByKey'.split(),cmp_.split())); mk=TM=='PKCTRMultiKeyedList'
        ident='of the tables 0x%s (%s) and 0x%s, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.'%(t,C,tm)
        B={'IsEqual':('(const void* a, const void* b) const','    return %s;\n'%('a == b' if mk else G%'a'+' == '+G%'b'),'whether the two are one object: two drivers may have the same sample' if mk else 'whether two %ss have the same %s'%(noun,key)),
           'IsLess':('(const void* a, const void* b) const',('''    const T* x = static_cast<const T*>(a);
    const T* y = static_cast<const T*>(b);
    if ((x->*Getter)() == (y->*Getter)())
        return x < y;
    return (x->*Getter)() < (y->*Getter)();
''' if mk else '    return %s < %s;\n'%(G%'a',G%'b')),'the order of two drivers: by sample, then by their own addresses' if mk else 'whether the first %s\'s %s is below the second\'s (unsigned)'%(noun,key)),
           'IsKeyEqual':('(const void* key, const void* item) const','    return *static_cast<const V*>(key) == %s;\n'%(G%'item'),'whether the %s has the %s given as the key'%(noun,key)),
           'IsKeyLess':('(const void* key, const void* item) const','    return *static_cast<const V*>(key) < %s;\n'%(G%'item'),'whether the key is below the %s\'s %s (unsigned)'%(noun,key))}
        for i,n in enumerate(B):
            ar,body,say=B[n]; a=A[n]
            wr(a,head(a,'%s::%s -- %s'%(I,n,say),'?%s@%sUBEHPBX0@Z'%(n,M),'Slot %d '%i+ident)+BI+TP+'int %s<T, V, Getter>::%s%s\n{\n%s}\n\ntemplate int %s::%s%s;\n'%(TM,n,ar,body,I,n,ar))
        a=A['TransferAllFrom']; tag='V' if T.startswith('V') else 'U'
        wr(a,head(a,I+'::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here','?TransferAllFrom@%sUAEXPAV?$PKCTRList@U%s@@@@@Z'%(M,T),'Slot 16 '+ident)+BI+TP+'''void %s<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void %s::TransferAllFrom(PKCTRList<%s>* source);
'''%(TM,I,T))
        a=A['FindByKey']; fk={'unsigned long':'ABK','CSample*':'ABQAUCSample@@'}[V]
        wr(a,head(a,I+'::FindByKey -- asks the container (+4, its slot 8) for the first %s with this %s'%(noun,key),'?FindByKey@%sUAEPAU%s@@%s@Z'%(M,T,fk),'Slot 17 '+ident)+BI+TP+'''T* %s<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template %s* %s::FindByKey(%s);
'''%(TM,T,I,'CSample* const& key' if V=='CSample*' else 'const unsigned long& key'))
        p,d,x=con.split(); md,mx=mid.split(); at='J' if arg=='long mode' else 'PAUPKCTRAllocator@@'; how='builds it with the mode' if at=='J' else 'builds the tree with the allocator'
        wr(p,head(p,'%s::%s(%s) -- the list of a sound bank\'s %ss by their %s: hands the base the address of the container at +8, then %s'%(C,C,arg,noun,key,how),'??0%s@@QAE@%s@Z'%(C,at),'Stores the table 0x%s. The bank\'s constructor 0x00C0EDF0 has the same code inline for its member at %s.'%(t,off),'','/EHsc',
          '// The unit also emits the destructor 0x%s, the deleting destructor 0x%s and, of the keyed list below it (table 0x%s), the destructor 0x%s and the deleting destructor 0x%s: they are Option S thin rows of it.\n'%(d.upper(),x.upper(),tm,md.upper(),mx.upper()))
          +BI+'''namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void Emit%s()
{
    %s list(%s);
}
}
'''%(C,C,'1' if at=='J' else '0'))
        def thin(a,line,leaf,ident): wr(a,head(a,line,leaf,ident,'','/EHsc','// Option S thin row: the unit of 0x%s emits this function.\n'%p.upper())+inc(p))
        thin(d,'%s::~%s() -- destroys the container at +8; the store of the root table 0x012B1AB0 is what is left of the base destructors'%(C,C),'??1%s@@UAE@XZ'%C,'Called by the deleting destructor 0x%s in slot 4 of the table 0x%s and by the unwind funclets of the bank\'s constructor and destructor; inline in the bank\'s destructor 0x00C0ECE0.'%(x.upper(),t))
        thin(x,"%s::`scalar deleting destructor'(unsigned int) -- runs the destructor 0x%s and frees the object when bit 0 of the flags is set"%(C,d.upper()),'??_G%s@@UAEPAXI@Z'%C,'Slot 4 of the table 0x%s.'%t)
        thin(md,I+'::~%s() -- nothing to release: the store of the root table 0x012B1AB0 is all that is left'%TM,'??1%sUAE@XZ'%M,'Called by the deleting destructor 0x%s in slot 4 of the table 0x%s and by the unwind funclets of the functions that build or destroy a %s.'%(mx.upper(),tm,C))
        thin(mx,I+"::`scalar deleting destructor'(unsigned int) -- runs the destructor 0x%s and frees the object when bit 0 of the flags is set"%md.upper(),'??_G%sUAEPAXI@Z'%M,'Slot 4 of the table 0x%s, the only slot in which it differs from the table 0x%s.'%(tm,t))
def queued():   # PKCTRList<CDeferredTrigger>, table 0x012B22C8: the text of the same member of PKCTRList<CDriver>
    for a,s in(('00c0f2b0','00c0f1a0'),('00c0f2c0','00c0f1b0'),('00c0f2d0','00c0f1c0'),('00c0f310','00c0f200'),('00c0f330','00c0f220'),('00c0f340','00c0f230'),('00c0f350','00c0f240'),('00c0f360','00c0f250'),('00c0f370','00c0f260'),('00c0ef90','00c0ef80'),('00c0f380','00c0f270')):
        o=oldleaf(a); t=rd(s); body=t[re.search(r'^#',t,re.M).start():].replace('CDriver','CDeferredTrigger'); body=re.sub(r'(struct CDeferredTrigger;) *//.*',r'\1',body); leaf=oldleaf(s).replace('UCDriver@@','UCDeferredTrigger@@'); LEAF[a]=leaf
        n=re.match(r'\?(\w+)@',leaf); SL=dict(MorphToArray=5,MorphToTree=6,Find=7,Add=9,GetFirst=11,GetLast=12,GetItemByIndex=13,Reserve=14,GetCount=15)
        if n: line='PKCTRList<CDeferredTrigger>::%s -- hands the call to the container (+4)'%n[1]; ident='Slot %d of the table 0x012B22C8, and of the two lists over it, 0x012B24D0 and 0x012B23A0.'%SL[n[1]]
        elif leaf.startswith('??1'): line='PKCTRList<CDeferredTrigger>::~PKCTRList() -- nothing to release: the store of the root table 0x012B1AB0 is all that is left'; ident='Called by the deleting destructor 0x00C0F380.'
        else: line="PKCTRList<CDeferredTrigger>::`scalar deleting destructor'(unsigned int) -- runs the destructor 0x00C0EF90 and frees the object when bit 0 of the flags is set"; ident='Slot 4 of the table 0x012B22C8.'
        wr(a,head(a,line,leaf,ident+' Class: libpk/PKCTRList.h; the item is what the bank\'s member 0x00C0E9E0 adds to the list.')+body)
def trigger():   # the five functions of PKCTRList<CQueuedEvent> landed before, and one unwind row: the item is a deferred trigger of the bank
    for a in '00c0f2f0 00c0f8e0 00c0f930 00c0f940 00c0f960'.split():
        t=rd(a); assert 'CQueuedEvent' in t,a; m=re.search(r'^// Leaf: (\S+)',t,re.M)[1]; t=t.replace('and GetQueuedEvent 00c0e6b0','and its slot 4 00c0e6b0').replace('CQueuedEvent','CDeferredTrigger')
        t=t.replace('// Leaf: '+m.replace('CQueuedEvent','CDeferredTrigger')+'\n','// Leaf: '+m.replace('CQueuedEvent','CDeferredTrigger')+'\n// Naming (%s): the item class was CQueuedEvent; the record holds key, offset and size, and slot 4 of the bank (LHA::CBank::GetDeferredTriggerParams) looks it up.\n'%K,1); wr(a,t); LEAF[a]=m.replace('CQueuedEvent','CDeferredTrigger')
        import glob; p=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]; s=open(p,newline='').read()
        if 'CQueuedEvent' in s: open(p,'w',newline='').write(s.replace('CQueuedEvent','CDeferredTrigger'))
    p=glob.glob('rebuild/src/compiled/01/21/*_01211200.cpp')[0]; s=open(p,newline='').read(); open(p,'w',newline='').write(s.replace('CQueuedEvent','CDeferredTrigger'))
def callers():   # the bank's destructor and constructor: the four lists were models of each row
    for a in('00c0ece0','00c0edf0'):
        t=rd(a); i=t.index('struct CRootA_%s '%a); j=t.index('struct CCombatAbilityStrafeDef_%s :'%a)
        t=t[:i]+'#include "libpk/CStreamSoundBank.h"  // the four lists at +0x38, +0x50, +0x60 and +0x74 (%s; they were CContainerA_%s to CContainerD_%s, models of this row)\n\n'%(K,a,a)+t[j:]
        for x,c in zip('ABCD',('CBufferedSampleList','CDriverList','CDeferredTriggerList','CDriverGroupList')): assert t.count('    CContainer%s_%s m_'%(x,a))==1; t=t.replace('    CContainer%s_%s m_'%(x,a),'    %s m_'%c)
        k=t.index('#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23\n'); t=t[:k]+'#define FABLE_RETAIL_BANK_LISTS\n'+t[k:]
        t=t.replace('// Binder port (NFB16 pkctr, 2026-12-08): the tree member is the shared libpk/PKCTRRedblackTree.h class (was a local\n//   non-virtual model of the same name); its out-of-line destructor 0x00C19250 is called directly as ??1PKCTRRedblackTree@@UAE@XZ\n//   (was ??1PKCTRRedblackTree@@QAE@XZ).\n#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23\n#include "libpk/PKCTRRedblackTree.h"\n\n','')
        if a=='00c0edf0':
            i=t.index('struct CNode_00c0edf0 {'); j=t.index('};\n',i)+4; t=t[:i]+t[j:]
            t=t.replace('m_38(), m_48(0), m_4c(1), m_50(), m_60(), m_70(-1), m_74()','m_38(1), m_48(0), m_4c(1), m_50(1), m_60(1), m_70(-1), m_74(0)'); assert 'm_74(0)' in t
        assert 'CNode_' not in t.split('\n',8)[8] and 'CRoot' not in t,a; wr(a,t)
if __name__=='__main__':
    LEN={l.split('\t')[0]:int(l.split('\t')[1]) for l in open(H+'/len.tsv')}
    import collections; LEN=collections.defaultdict(int,LEN)
    subprocess.run([sys.executable,H+'/headers.py','.'],check=True); lists(); queued(); trigger(); callers()
    open(H+'/leaf.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(LEAF.items()))); print(len(LEAF),'rows')
    for f in('users.py','tests.py'):
        if os.path.exists(H+'/'+f): subprocess.run([sys.executable,H+'/'+f],check=True)
