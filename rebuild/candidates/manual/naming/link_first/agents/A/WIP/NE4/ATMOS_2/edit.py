#!/usr/bin/env python3
"""edit.py : (tree root, after NE3_EVENT_LISTS_1) the source edits of NE3_ATMOS_2"""
import glob,os,re,collections
H=os.path.dirname(os.path.abspath(__file__)); K='kit NE3_ATMOS_2, 2026-12-23'; exec(open(H+'/spec.py').read())
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def rd(p): return open(p,newline='').read().replace('\r\n','\n')
def wrp(p,t): open(p,'w',newline='').write(t)
def sub(p,*q):
    t=rd(p)
    for u,v in q: assert t.count(u)==1,(p,u,t.count(u)); t=t.replace(u,v)
    wrp(p,t)
OLD=dict(l.rstrip('\n').split('\t') for l in open(H+'/oldself.tsv')); LEAF={}; LEN=collections.defaultdict(int)
if os.path.exists(H+'/len.tsv'): LEN.update((l.split('\t')[0],int(l.split('\t')[1])) for l in open(H+'/len.tsv'))
def wr(a,line,leaf,ident,flags,body):
    LEAF[a]=leaf; nm='' if OLD[a]==leaf else '// Naming (%s): the self was %s.\n'%(K,OLD[a])
    wrp(row(a),'// %s\n// Leaf: %s\n%s// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n// Identity: %s\n%s%s'%(line,leaf,'// Flags: %s\n'%flags if flags else '',a.upper(),LEN[a],ident,nm,body))
IH='rebuild/include/libpk/CSoundAtmos.h'
def headers():
    ov=''.join('    virtual %s %s(%s);%s// slot %d: 0x%s\n'%(r[4],r[2],r[5],' '*max(1,69-len('virtual %s %s(%s);'%(r[4],r[2],r[5]))),r[1],r[0].upper()) for r in ROWS if r[1] is not None)
    REG='''// One place of a sound in a map: made by the map system, at most one for each handle.
struct CResourceEntry {
    const unsigned long& GetHandle() const { return m_handle; }        // the key of CResourceKeyIndex (comparators 0x00C2B460 to 0x00C2B4C0)
    unsigned char _pad00[8];
    unsigned long m_handle;                                             // +0x08
    unsigned char _pad0c[0x154];
    float m_gain;                                                       // +0x160
};
class CResourceKeyIndex : public PKCTRKeyedList<CResourceEntry, unsigned long, &CResourceEntry::GetHandle> {           // table 0x012B42B0
public:
    CResourceKeyIndex(PKCTRAllocator* allocator);
    virtual ~CResourceKeyIndex();
    PKCTRRedblackTree m_tree;                                           // +0x08
};
// The map system of the atmospheres (constructor 0x00C2A8C0, destructor 0x00C2A9B0, 0xD4 bytes). Three of its four lists are only kept as room here.
class CResourceRegistry {
public:
    void SetEntryValue(unsigned long handle, float gain);               // 0x00C2A300
    bool HasEntry(unsigned long handle);                                // 0x00C2A320
    void ReleaseByKey(unsigned long handle);                            // 0x00C2A6D0
    void ReleaseOwnerEntries(void* owner);                              // 0x00C2A640
    PKCDeferredBank* m_pSystem;                                         // +0x00
    bool m_bDirty;                                                      // +0x04 look at every map again
    unsigned char m_lists08[0x60];                                      // +0x08 table 0x012B4460, +0x38 table 0x012B4268
    CResourceKeyIndex m_byHandle;                                       // +0x68
    unsigned char m_list98[0x30];                                       // +0x98 table 0x012B42F8
    float m_blendTime;                                                  // +0xC8
    bool m_bMuted;                                                      // +0xCC
    bool m_bFrozen;                                                     // +0xCD
    bool m_bSFXRangeOverrides;                                          // +0xCE
    LHA::CGameMap* m_pGameMap;                                          // +0xD0
};
// What the atmospheres have started and what still plays (constructor 0x00C2BD90, destructor 0x00C2BE10, 0x64 bytes).
class CInstanceRegistry {
public:
    void DestroyOwnerInstances(void* owner);                            // 0x00C2BC10
};

'''
    sub(IH,('// The atmosphere system (LHA::CAtmosSystem, table 0x012B29F8, constructor 0x00C14E40, 0xA4 bytes), as far as its atmospheres use it.\n',REG+'// The atmosphere system: LHA::CAtmosSystem, table 0x012B29F8, 0xA4 bytes; the names of its slots come from the interface\'s type records.\n'),
        ('class PKCDeferredBank : public LHA::CAtmosSystem {\npublic:\n','class PKCDeferredBank : public LHA::CAtmosSystem {\npublic:\n    PKCDeferredBank(CSoundSystem* system, const LHA::CInitialiseAtmosOptions& options, int limit);                                  // 0x00C14E40\n'
         +ov+'    virtual ~PKCDeferredBank();                                         // 0x00C14F90; slot 17: 0x00C15A10\n'),
        ('class CSoundAtmosChannel;\nstruct CDriverGroup;','class CSoundAtmosChannel;\nnamespace LHA { class CInitialiseAtmosOptions; class CGameMap; }        // engine/LHA_CSystem.h\nstruct CDriverGroup;'),
        ('#define FABLE_RETAIL_PKCTRUNKEYEDLIST\n','#define FABLE_RETAIL_PKCTRUNKEYEDLIST\n#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE\n') if 'FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE' not in rd(IH) else ('class CInstanceRegistry;\n','class CInstanceRegistry;\n'),
        ('FABLE_STATIC_ASSERT(sizeof(PKCDeferredBank) == 0xa4);\n','FABLE_STATIC_ASSERT(sizeof(PKCDeferredBank) == 0xa4);\nFABLE_STATIC_ASSERT(offsetof(CResourceEntry, m_gain) == 0x160);\nFABLE_STATIC_ASSERT(offsetof(CResourceRegistry, m_blendTime) == 0xc8);\nFABLE_STATIC_ASSERT(sizeof(CResourceRegistry) == 0xd4);\n'))
    p='rebuild/include/libpk/CSoundSystemOwner.h'; t=rd(p); i=t.index('#ifndef FABLE_LIBPK_CSOUNDATMOS_H  '); j=t.index('#endif\n',i)+7; t=t[:i]+t[j:]
    u='    void ReleaseDevice();\n'; assert t.count(u)==1; t=t.replace(u,'    void DeleteAtmosSystem();                                        // 0x00C088D0 (descriptive, libpk has no PDB)\n'); wrp(p,t)
SA='#include "libpk/CSoundAtmos.h"\n'; PI='#include "libpk/PKCProtectionInstance.h"\nextern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14\n'; SO='#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33\n#include "libpk/CSoundSystem.h"\n'
def rows():
    for a,sl,n,mg,ret,ar,say,lock,body in ROWS:
        ty=', '.join(x.rsplit(' ',1)[0] for x in ar.split(', ')) if ar else ''; eh='/EHsc' if a in ('00c148c0','00c14970','00c149e0','00c14b50','00c14bc0','00c14c40','00c14ca0','00c14d00') else ''
        idt='slot %d of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.'%sl if sl is not None else 'descriptive, libpk has no PDB or RTTI. Called by CSoundAtmos::DeleteMe 0x00C2C750 and by the destructor 0x00C14F90; it deletes its argument through slot 7, ~CAtmos in the type record of LHA::CAtmos.'
        wr(a,'PKCDeferredBank::%s(%s) -- %s%s'%(n,ty,'under the library\'s lock, ' if lock else '',say),mg,idt,eh,SA+(SO if a=='00c14c30' else '')+(PI if lock else '')+'\n%s PKCDeferredBank::%s(%s)\n{\n%s%s}\n'%(ret,n,ar,LK if lock else '',body))
    wr('00c2a300','CResourceRegistry::SetEntryValue(unsigned long, float) -- the gain of the entry with this handle, when there is one','?SetEntryValue@CResourceRegistry@@QAEXKM@Z',
       'descriptive, libpk has no PDB or RTTI. Only caller: PKCDeferredBank::SetMapHandleGain 0x00C148C0, which passes the float of LHA::CAtmosSystem::SetMapHandleGain(uint, float). The list is asked through its slot 17.','',
       SA+'\nvoid CResourceRegistry::SetEntryValue(unsigned long handle, float gain)\n{\n    CResourceEntry* entry = m_byHandle.FindByKey(handle);\n    if (entry)\n        entry->m_gain = gain;\n}\n')
    wr('00c088d0','CSoundSystem::DeleteAtmosSystem() -- under the library\'s lock, deletes the atmosphere system when there is one','?DeleteAtmosSystem@CSoundSystem@@QAEXXZ',
       'descriptive, libpk has no PDB or RTTI. Its two users call it on the sound system: the destructor 0x00C09380 (call 0x00C093EB) and PKCDeferredBank::DeleteMe 0x00C14C30 on its member +0x04. The object at +0x64 is what LHA::CSystem::GetAtmosSystem returns; slot 17 is its destructor.','/EHsc',
       SA+SO+PI+'\nvoid CSoundSystem::DeleteAtmosSystem()\n{\n'+LK+'    if (Atmos) {\n        delete Atmos;\n        Atmos = 0;\n    }\n}\n')
    p=row('00c08b80'); sub(p,('#include "libpk/CSoundSystem.h"\n','#include "libpk/CSoundSystem.h"\n#include "libpk/CSoundAtmos.h"\n'),('reinterpret_cast<PKCDeferredBank*>(Atmos)->Owner->GameMap = options.GameMap;','static_cast<PKCDeferredBank*>(Atmos)->m_pResources->m_pGameMap = options.GameMap;'),
        ('Atmos = reinterpret_cast<LHA::CAtmosSystem*>(new PKCDeferredBank(this, options, LimitA));','Atmos = new PKCDeferredBank(this, options, LimitA);'))
    p=row('00c09380'); t=rd(p); assert t.count('ReleaseDevice')==4,t.count('ReleaseDevice'); wrp(p,t.replace('ReleaseDevice','DeleteAtmosSystem'))
def funclets():
    for l in open(H+'/funclets.tsv'):
        f,p=l.split(); q=row(f); t=rd(q); n={r[0]:'PKCDeferredBank::'+r[2] for r in ROWS}; n['00c088d0']='CSoundSystem::DeleteAtmosSystem'
        t2=re.sub(r'(// EH unwind funclet @ 0x[0-9A-Fa-f]+ of )\S+( \(parent @)',lambda m:m[1]+n[p]+m[2],t,count=1); assert t2!=t,f; wrp(q,t2)
if __name__=='__main__':
    headers(); rows(); funclets(); open(H+'/leaf.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(LEAF.items())))
    import sys; print(len(LEAF),'rows; missing old:',sorted(set(LEAF)-set(OLD)))
    if os.path.exists(H+'/tests.py'): sys.argv=['tests.py']; exec(open(H+'/tests.py').read())
