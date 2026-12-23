#!/usr/bin/env python3
"""edit.py : (tree root, after NE3_BANK_CLASS_1) the source edits of NE3_SYSTEM_LIST_1: the list of the banks of the sound system and its constructor and destructor on the shared classes"""
import os,re
H=os.path.dirname(os.path.abspath(__file__)); s=open(H+'/../EVENT_LISTS_1/edit.py').read(); __file__=H+'/edit.py'
exec(s[s.index('import glob'):s.index('def lists():')].replace("exec(open(H+'/spec.py').read())","BASE=[]").replace('NE3_EVENT_LISTS_1','NE3_SYSTEM_LIST_1'))
C='CSoundSystemList'; I='CStreamSoundBank'; M='PKCTRUnkeyedList<%s>'%I; mg='?$PKCTRUnkeyedList@V%s@@@@'%I; t0,tm='012B1C98','012B1DE0'
UH='#define FABLE_RETAIL_PKCTRUNKEYEDLIST\n#include "libpk/PKCTRKeyedList.h"\n\nclass CStreamSoundBank;                 // the item: libpk/CStreamSoundBank.h\n\n'
def lists():
    ident='of the tables 0x%s (%s) and 0x%s, the list class below it. Classes: libpk/CSoundSystemOwner.h, libpk/PKCTRKeyedList.h.'%(t0,C,tm)
    F=[('00c0a220','IsEqual','const void* a, const void* b','    return a == b;\n','whether the two are one bank'),('00c0a240','IsLess','const void* a, const void* b','    return a < b;\n','the order of two banks: by their addresses'),
       ('00c0a250','IsKeyEqual','const void* key, const void* item',MSG%39,'an unkeyed list has no key: reports the error with its file and line, breaks into the debugger and answers 0'),('00c0a300','IsKeyLess','const void* key, const void* item',MSG%44,'an unkeyed list has no key: reports the error with its file and line, breaks into the debugger and answers 0')]
    for i,(a,n,ar,body,say) in enumerate(F):
        err=i>1
        wr(a,head(a,'%s::%s -- %s'%(M,n,say),'?%s@%sUBEHPBX0@Z'%(n,mg),'Slot %d '%i+ident+(' The message names PKCTRList.h, line %d: retail\'s class stands in that header.'%(39 if i==2 else 44) if err else ''),'/EHsc' if err else '')
          +(CS if err else '')+UH+TU+'int PKCTRUnkeyedList<T>::%s(%s) const\n{\n%s}\n\ntemplate int %s::%s(%s) const;\n'%(n,'const void*, const void*' if err else ar,body,M,n,ar))
    wr('00c0a1b0',head('00c0a1b0',M+'::TransferAllFrom -- reserves room for both counts, then takes every bank out of the source and adds it here','?TransferAllFrom@%sUAEXPAV?$PKCTRList@V%s@@@@@Z'%(mg,I),'Slot 16 '+ident)+UH+TU+'''void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void %s::TransferAllFrom(PKCTRList<%s>* source);
'''%(M,I))
    def thin(a,p,line,leaf,idn): wr(a,head(a,line,leaf,idn,'/EHsc','// Option S thin row (no home change): the unit of 0x%s emits this function.\n'%p.upper())+inc(p))
    p,d,x='00c0a660','00c0a160','00c0a470'; md,mx='00c09db0','00c0a530'
    wr(p,head(p,'%s::%s(PKCTRAllocator*) -- the banks of the sound system: hands the base the address of the tree at +8, then builds the tree with the allocator'%(C,C),'??0%s@@QAE@PAUPKCTRAllocator@@@Z'%C,
       'Stores the table 0x%s. The constructor 0x00C094A0 of the sound system has the same code inline for its member at +0x04; nothing calls this copy.'%t0,'/EHsc',
       '// The unit also emits the destructor 0x%s, the deleting destructor 0x%s and, of the list class below it (table 0x%s), the destructor 0x%s and the deleting destructor 0x%s: they are Option S thin rows of it.\n'%(d.upper(),x.upper(),tm,md.upper(),mx.upper()))
       +SO+'''
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void Emit%s()
{
    %s list(0);
}
}
'''%(C,C))
    thin(d,p,'%s::~%s() -- destroys the tree at +8; the store of the root table %s is what is left of the base destructors'%(C,C,X0),'??1%s@@UAE@XZ'%C,'Called by the deleting destructor 0x%s in slot 4 of the table 0x%s and by unwind funclets of the sound system\'s constructor 0x00C094A0 and destructor 0x00C09380; inline in that destructor.'%(x.upper(),t0))
    thin(x,p,C+GSD%d.upper(),'??_G%s@@UAEPAXI@Z'%C,'Slot 4 of the table 0x%s.'%t0)
    thin(md,p,M+'::~PKCTRUnkeyedList() -- nothing to release: the store of the root table %s is all that is left'%X0,'??1%sUAE@XZ'%mg,'Called by the deleting destructor 0x%s in slot 4 of the table 0x%s and by the unwind funclets of the functions that build or destroy a %s.'%(mx.upper(),tm,C))
    thin(mx,p,M+GSD%md.upper(),'??_G%sUAEPAXI@Z'%mg,'Slot 4 of the table 0x%s, the only slot in which it differs from the table 0x%s.'%(tm,t0))
SO='#define FABLE_RETAIL_BANK_CLASS\n#include "libpk/CSoundSystemOwner.h"\n'
SL=dict(MorphToArray=5,MorphToTree=6,Find=7,Add=9,GetFirst=11,GetLast=12,GetItemByIndex=13,Reserve=14,GetCount=15)
BASE=[('00c09e40','00c152b0'),('00c09e50','00c152c0'),('00c09e60','00c152d0'),('00c09ea0','00c15310'),('00c09ec0','00c15330'),('00c09ed0','00c15340'),('00c09ee0','00c15350'),('00c09ef0','00c15360'),('00c09f00','00c15370'),('00c098d0','00c15160'),('00c09f10','00c15380')]
def base():
    for a,s in BASE:
        t=rd(s); body=t[re.search(r'^#',t,re.M).start():]; leaf=re.search(r'^// Leaf: (\S+)',t,re.M)[1].replace('VCSoundAtmos@@','V%s@@'%I); body=re.sub(r'\bCSoundAtmos\b(?!\.h)',I,body); body=re.sub(r'(class %s;) *//.*'%I,r'\1',body)
        tb='the table 0x012B1C00, and of the two over it, 0x012B1DE0 and 0x012B1C98.'; n=re.match(r'\?(\w+)@',leaf)
        if n: line='PKCTRList<%s>::%s -- hands the call to the container (+4)'%(I,n[1]); ident='Slot %d of '%SL[n[1]]+tb
        elif leaf.startswith('??1'): line='PKCTRList<%s>::~PKCTRList() -- nothing to release: the store of the root table %s is all that is left'%(I,X0); ident='Called by the deleting destructor 0x00C09F10, slot 4 of the table 0x012B1C00.'
        else: line='PKCTRList<%s>'%I+GSD%'00C098D0'; ident='Slot 4 of the table 0x012B1C00.'
        wr(a,head(a,line,leaf,ident+' Class: libpk/PKCTRList.h.')+body)
exec(s[s.index('def funclets():'):s.index("if __name__=='__main__':")])
if __name__=='__main__':
    lists(); base()
    if os.path.exists(H+'/system.py'): exec(open(H+'/system.py').read())
    if os.path.exists(H+'/funclets.tsv'): funclets()
    open(H+'/leaf.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(LEAF.items()))); print(len(LEAF),'rows')
