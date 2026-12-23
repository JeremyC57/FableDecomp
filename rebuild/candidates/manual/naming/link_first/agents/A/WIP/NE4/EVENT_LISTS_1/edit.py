#!/usr/bin/env python3
"""edit.py : (tree root, after NE3_ATMOS_1) the source edits of NE3_EVENT_LISTS_1"""
import glob,os,re,subprocess,sys,collections
H=os.path.dirname(os.path.abspath(__file__)); K='kit NE3_EVENT_LISTS_1, 2026-12-23'; exec(open(H+'/spec.py').read())
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def inc(a): return '#include "../%s"\n'%row(a)[len('rebuild/'):]
def rd(a): return open(row(a),newline='').read().replace('\r\n','\n')
def wr(a,t): open(row(a),'w',newline='').write(t)
OLD=dict(l.rstrip('\n').split('\t') for l in open(H+'/oldself.tsv')); LEAF={}; LEN=collections.defaultdict(int)
if os.path.exists(H+'/len.tsv'): LEN.update((l.split('\t')[0],int(l.split('\t')[1])) for l in open(H+'/len.tsv'))
def head(a,line,leaf,ident,flags='',extra=''):
    LEAF[a]=leaf; return '// %s\n// Leaf: %s\n%s// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n// Identity: descriptive, libpk has no PDB or RTTI. %s\n// Naming (%s): the self was %s.\n%s'%(line,leaf,flags and '// Flags: %s\n'%flags,a.upper(),LEN[a],ident,K,OLD[a],extra)
SA='#include "libpk/CSoundAtmos.h"\n\n'; TM='template <class T, class V, const V& (T::*Getter)() const>\n'; TU='template <class T>\n'
G='(static_cast<const T*>(%s)->*Getter)()'; X0='0x012B1AB0'
MSG='''    {
        CString line;
        line << "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCTRList.h" << "(" << (long)%d << ") : " << "Error: Cannot resolve access to a key object in a list!" << "\\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(line.m_pchData);
    }
    CDebugBreak();
    return 0;
'''
CS='#define FABLE_RETAIL_CSTRING_BUILDERS\n#define FABLE_RETAIL_CSTRING_ALLOCCOPY\n#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR\n#include "engine/CString.h"           // CString, CDebugBreak, g_pfnAssertHook\n'
GSD="::`scalar deleting destructor'(unsigned int) -- runs the destructor 0x%s and frees the object when bit 0 of the flags is set"
def lists():
    for C,M,mg,item,t,tm,cmp_,tr,fk,con,md,mx in LISTS:
        un='Unkeyed' in M; tn='PKCTRUnkeyedList<T>' if un else 'PKCTRMultiKeyedList<T, V, Getter>'; TP=TU if un else TM; noun='atmosphere' if item=='CSoundAtmos' else 'channel'
        base=M.split('<')[0]; ident='of the tables 0x%s (%s) and 0x%s, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h.'%(t,C,tm)
        F=[('IsEqual','const void* a, const void* b','    return a == b;\n','whether the two are one object'+('' if un else ': two channels may play groups of one bank')),
           ('IsLess','const void* a, const void* b','    return a < b;\n' if un else '''    const T* x = static_cast<const T*>(a);
    const T* y = static_cast<const T*>(b);
    if ((x->*Getter)() == (y->*Getter)())
        return x < y;
    return (x->*Getter)() < (y->*Getter)();
''','the order of two %ss: by their addresses'%noun if un else 'the order of two channels: by bank, then by their own addresses'),
           ('IsKeyEqual','const void* key, const void* item',MSG%39 if un else '    return *static_cast<const V*>(key) == %s;\n'%(G%'item'),'an unkeyed list has no key: reports the error with its file and line, breaks into the debugger and answers 0' if un else 'whether the channel plays a group of the bank given as the key'),
           ('IsKeyLess','const void* key, const void* item',MSG%44 if un else '    return *static_cast<const V*>(key) < %s;\n'%(G%'item'),'an unkeyed list has no key: reports the error with its file and line, breaks into the debugger and answers 0' if un else 'whether the key is below the bank of the channel')]
        for i,(n,ar,body,say) in enumerate(F):
            err=un and i>1; a=cmp_[i]
            wr(a,head(a,'%s::%s -- %s'%(M,n,say),'?%s@%sUBEHPBX0@Z'%(n,mg),'Slot %d '%i+ident+(' The message names PKCTRList.h, line %d: retail\'s class stands in that header.'%(39 if i==2 else 44) if err else ''),'/EHsc' if err else '')
              +('' if un else '#define FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETBANK\n')+(CS if err else '')+SA+TP+'int %s::%s(%s) const\n{\n%s}\n\ntemplate int %s::%s(%s) const;\n'%(tn,n,'const void*, const void*' if err else ar,body,M,n,ar))
        if tr: wr(tr,head(tr,M+'::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here','?TransferAllFrom@%sUAEXPAV?$PKCTRList@V%s@@@@@Z'%(mg,item),'Slot 16 '+ident)+SA+TP+'''void %s::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void %s::TransferAllFrom(PKCTRList<%s>* source);
'''%(tn,M,item))
        if fk: wr(fk,head(fk,M+'::FindByKey -- asks the container (+4, its slot 8) for the first channel that plays a group of this bank','?FindByKey@%sUAEPAVCSoundAtmosChannel@@ABQAVCBank@LHA@@@Z'%mg,'Slot 17 '+ident)+SA+TP+'''T* %s::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CSoundAtmosChannel* %s::FindByKey(LHA::CBank* const& key);
'''%(tn,M))
        def thin(a,p,line,leaf,idn): wr(a,head(a,line,leaf,idn,'/EHsc','// Option S thin row: the unit of 0x%s emits this function.\n'%p.upper())+inc(p))
        if con:
            p,d,x=con; off={'CSoundAtmosList':'+0x10','CSoundAtmosBankChannelList':'+0x40'}[C]
            wr(p,head(p,'%s::%s(PKCTRAllocator*) -- %s: hands the base the address of the tree at +8, then builds the tree with the allocator'%(C,C,'the atmospheres of the system' if un else 'every channel of the system, by the bank of its group'),'??0%s@@QAE@PAUPKCTRAllocator@@@Z'%C,'Stores the table 0x%s. The constructor 0x00C14E40 of the atmosphere system has the same code inline for its member at %s; nothing calls this copy.'%(t,off),'/EHsc',
              '// The unit also emits the destructor 0x%s, the deleting destructor 0x%s and, of the list class below it (table 0x%s), the destructor 0x%s and the deleting destructor 0x%s: they are Option S thin rows of it.\n'%(d.upper(),x.upper(),tm,md.upper(),mx.upper()))
              +SA+'''namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void Emit%s()
{
    %s list(0);
}
}
'''%(C,C))
            thin(d,p,'%s::~%s() -- destroys the tree at +8; the store of the root table %s is what is left of the base destructors'%(C,C,X0),'??1%s@@UAE@XZ'%C,'Called by the deleting destructor 0x%s in slot 4 of the table 0x%s and by unwind funclets of the system\'s constructor 0x00C14E40 and destructor 0x00C14F90; inline in that destructor.'%(x.upper(),t))
            thin(x,p,C+GSD%d.upper(),'??_G%s@@UAEPAXI@Z'%C,'Slot 4 of the table 0x%s.'%t)
            thin(md,p,M+'::~%s() -- nothing to release: the store of the root table %s is all that is left'%(base,X0),'??1%sUAE@XZ'%mg,'Called by the deleting destructor 0x%s in slot 4 of the table 0x%s and by the unwind funclets of the functions that build or destroy a %s.'%(mx.upper(),tm,C))
            thin(mx,p,M+GSD%md.upper(),'??_G%sUAEPAXI@Z'%mg,'Slot 4 of the table 0x%s, the only slot in which it differs from the table 0x%s.'%(tm,t))
        else: thin(mx,'00c2cbd0',M+GSD%'00C2CD90','??_G%sUAEPAXI@Z'%mg,'Slot 4 of the table 0x%s, the only slot in which it differs from the table 0x%s.'%(tm,t))
def base():
    SL=dict(MorphToArray=5,MorphToTree=6,Find=7,Add=9)
    for a,s in BASE:
        t=rd(s); body=t[re.search(r'^#',t,re.M).start():]; leaf=re.search(r'^// Leaf: (\S+)',t,re.M)[1].replace('VCSoundAtmos@@','VCSoundAtmosChannel@@'); body=re.sub(r'\bCSoundAtmos\b(?!\.h)','CSoundAtmosChannel',body); body=re.sub(r'(class CSoundAtmosChannel;) *//.*',r'\1',body)
        n=re.match(r'\?(\w+)@',leaf); tb='the table 0x012B2848, and of the four over it, 0x012B2968, 0x012B28D8, 0x012B4670 and 0x012B46B8.'
        if n: line='PKCTRList<CSoundAtmosChannel>::%s -- hands the call to the container (+4)'%n[1]; ident='Slot %d of '%SL[n[1]]+tb
        elif leaf.startswith('??1'): line='PKCTRList<CSoundAtmosChannel>::~PKCTRList() -- nothing to release: the store of the root table %s is all that is left'%X0; ident='Called by the deleting destructor 0x00C15270, slot 4 of the table 0x012B2848.'
        else: line='PKCTRList<CSoundAtmosChannel>'+GSD%'00C15150'; ident='Slot 4 of the table 0x012B2848.'
        wr(a,head(a,line,leaf,ident+' Class: libpk/PKCTRList.h.')+body)
def funclets():
    for l in open(H+'/funclets.tsv'):
        f,p=l.split(); g=glob.glob('rebuild/src/compiled/01/21/*_%s.cpp'%f)[0]; t=s=open(g,newline='').read()
        z=re.search(r"^// (.+?)(?:\(| --)",rd(p),re.M)[1]; t=re.sub(r'(EH unwind funclet @ 0x[0-9A-F]{8} of )\S+( \(parent @)',lambda m:m[1]+z+m[2],t); t=t.replace(OLD[p],LEAF[p])
        if t!=s: open(g,'w',newline='').write(t)
if __name__=='__main__':
    lists(); base(); funclets()
    open(H+'/leaf.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(LEAF.items()))); print(len(LEAF),'rows; without an old name:',set(LEAF)-set(OLD),'missing:',set(OLD)-set(LEAF))
    if os.path.exists(H+'/tests.py'): subprocess.run([sys.executable,H+'/tests.py'],check=True)
