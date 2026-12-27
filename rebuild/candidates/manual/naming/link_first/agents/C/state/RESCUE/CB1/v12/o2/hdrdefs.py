# header drafts of the definition classes: opt-ins without the special members that both PDBs mark as made by the compiler
import os,re,sys
H=os.environ['H']+'/include/engine/'; O='inc/engine/'
def load(f):
    t=open(H+f,newline='').read(); return t,('\r\n' if '\r\n' in t else '\n')
def pin(old,new,nl):
    ol=old.split(nl); L=new.split(nl); o={}
    for i,l in enumerate(ol): o.setdefault(l,[]).append(i+1)
    for i,l in enumerate(L):
        if l.startswith('FABLE_STATIC_ASSERT(') and l in o:
            n=o[l].pop(0)
            if n!=i+1: L[i]=l.replace('FABLE_STATIC_ASSERT(','FABLE_STATIC_ASSERT_AT(%d, '%n,1)
    return nl.join(L)
def save(f,old,t,nl): open(O+f,'w',newline='').write(pin(old,t,nl)); print('ok',f)
def rep(t,a,b,nl):
    a=a.replace('\n',nl); assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b.replace('\n',nl))
def implicit(f,sw,rows,lines):
    old,nl=load(f); t=old
    i=[t.index(l+nl) for l in lines]; a,b=min(i),max(t.index(l+nl)+len(l)+len(nl) for l in lines)
    block=t[a:b]; assert block.count(nl)==len(lines),block
    t=t[:a]+f'#ifndef {sw}   // opt-in (rows {rows}): these are the compiler\'s own (Ego_r.pdb and FableWin.pdb)'+nl+block+'#endif'+nl+t[b:]
    save(f,old,t,nl)
implicit('CShopDef.h','FABLE_RETAIL_CSHOPDEF_IMPLICIT_MEMBERS','0x004E26BC 0x004E06C3 0x004E26F1 0x004E26D5',[' CShopDef(const CShopDef&);',' CShopDef();',' virtual ~CShopDef();',' CShopDef& operator=(const CShopDef&);'])
implicit('CVillageDef.h','FABLE_RETAIL_CVILLAGEDEF_IMPLICIT_MEMBERS','0x004E213B 0x004DFF04 0x004E2170 0x004E2154',[' CVillageDef(const CVillageDef & p0);',' CVillageDef();',' virtual ~CVillageDef();',' CVillageDef & operator=(const CVillageDef & p0);'])
implicit('CObjectAugmentationsDef.h','FABLE_RETAIL_COBJECTAUGMENTATIONSDEF_IMPLICIT_MEMBERS','0x004EC526 0x004EBBA3 0x004ECAFD 0x004ECAE1',[' CObjectAugmentationsDef(const CObjectAugmentationsDef & p0);',' CObjectAugmentationsDef();',' virtual ~CObjectAugmentationsDef();',' CObjectAugmentationsDef & operator=(const CObjectAugmentationsDef & p0);'])
# InterestingToVillagers: the constructor is written, the rest is the compiler's
old,nl=load('CInterestingToVillagersDef.h'); t=old; S='FABLE_RETAIL_CINTERESTINGTOVILLAGERSDEF_IMPLICIT_MEMBERS'
t=rep(t,' CInterestingToVillagersDef(const CInterestingToVillagersDef & p0);\n',f'#ifndef {S}   // opt-in (rows 0x004D89B4 0x004D4FCF 0x004D89CA): these three are the compiler\'s own (Ego_r.pdb and FableWin.pdb)\n CInterestingToVillagersDef(const CInterestingToVillagersDef & p0);\n#endif\n',nl)
t=rep(t,' virtual ~CInterestingToVillagersDef();\n CInterestingToVillagersDef & operator=(const CInterestingToVillagersDef & p0);\n',f'#ifndef {S}\n virtual ~CInterestingToVillagersDef();\n CInterestingToVillagersDef & operator=(const CInterestingToVillagersDef & p0);\n#endif\n',nl)
save('CInterestingToVillagersDef.h',old,t,nl)
# CarriedReadable, Fireheart: typed members
old,nl=load('CCarriedReadableDef.h'); t=old; S='FABLE_RETAIL_CCARRIEDREADABLEDEF_TYPED'
t=rep(t,'#include "engine/CSubDefClassBase.h"\n',f'#include "engine/CSubDefClassBase.h"\n#ifdef {S}\n#include "engine/CDefString.h"\n#endif\n',nl)
a='''public:
    unsigned char _pad_0x25[0x3];                    // +0x25 (tail of the flat member that straddles the base end)
    long          TitleTextTag_TablePos;                     // +0x28 CDefString::TablePos
    long          BodyTextTag_TablePos;                      // +0x2c CDefString::TablePos
'''
t=rep(t,a,f'''#ifdef {S}
    // Opt-in (rows 0x004D92B0 0x004D5ECA 0x004D92C6): the two strings with their type (Ego_r.pdb: CDefString), and Alloc. No layout change.
    static CDefClassBase* FABLE_FASTCALL Alloc();                         // 0x004D92B0
    unsigned char _pad_0x25[0x3];                                         // +0x25
    CDefString    TitleTextTag;                                           // +0x28
    CDefString    BodyTextTag;                                            // +0x2c
#else
'''+a+'#endif\n',nl)
for n in ('TitleTextTag','BodyTextTag'):
    ls=[l for l in t.split(nl) if l.startswith('FABLE_STATIC_ASSERT_AT(3') and f'{n}_TablePos' in l][:1]
    t=t.replace(ls[0]+nl,f'#ifndef {S}'+nl+ls[0]+nl+'#endif'+nl,1)
save('CCarriedReadableDef.h',old,t,nl)
old,nl=load('CFireheartMinigameDef.h'); t=old; S='FABLE_RETAIL_CFIREHEARTMINIGAMEDEF_TYPED'
t=rep(t,'#include "engine/CSubDefClassBase.h"\n',f'#include "engine/CSubDefClassBase.h"\n#ifdef {S}\n#include "fable_string.h"\n#endif\n',nl)
a='''    CCharStringData* MoonFX_PStringData;                     // +0x28 CCharString::PStringData
    CCharStringData* SunFX_PStringData;                      // +0x2c CCharString::PStringData
'''
i=t.index(a.replace('\n',nl)); 
t=t[:i]+f'''#ifdef {S}
    // Opt-in (rows 0x004D982F 0x004D6638 0x004D9861 0x004D9845): the two strings with their type (Ego_r.pdb: CCharString), and Alloc. No layout change.
    static CDefClassBase* FABLE_FASTCALL Alloc();            // 0x004D982F
    CCharString      MoonFX;                                 // +0x28
    CCharString      SunFX;                                  // +0x2c
#else
'''.replace('\n',nl)+a.replace('\n',nl)+'#endif'+nl+t[i+len(a.replace('\n',nl)):]
for n in ('MoonFX','SunFX'):
    l='FABLE_STATIC_ASSERT(offsetof(CFireheartMinigameDef, %s_PStringData) == '%n; i=t.index(l); j=t.index(nl,i)+len(nl); t=t[:i]+f'#ifndef {S}'+nl+t[i:j]+'#endif'+nl+t[j:]
save('CFireheartMinigameDef.h',old,t,nl)
# HeroMorph: Alloc
old,nl=load('CTCHeroMorph.h'); t=old
a='''#ifdef FABLE_RETAIL_CHEROMORPHDEF_ASSIGN_DECL
    // Opt-in (row 0x004E6F0B, landed as'''
t=rep(t,a,'''#ifdef FABLE_RETAIL_CHEROMORPHDEF_ALLOC
    static CDefClassBase* FABLE_FASTCALL Alloc();       // 0x004E4219. Opt-in (rows 0x004E4219 0x004E373B 0x004E424B 0x004E422F)
#endif
'''+a,nl)
save('CTCHeroMorph.h',old,t,nl)
# two new headers
def new(c,vt,al,tr,cp,gs,inc,mem,size,extra=''):
    g='FABLE_ENGINE_%s_H'%c.upper()
    open(O+c+'.h','w').write(f'''#ifndef {g}
#define {g}
// RTTI .?AV{c}@@ : CSubDefClassBase, class table 0x{vt}. Members and offsets: Ego_r.pdb, with the 12-byte vector of Fable.exe. The constructors, the destructor and the
// assignment are the compiler's own (Ego_r.pdb and FableWin.pdb), so none is declared. Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
{inc}class CPersistContext;
class {c} : public CSubDefClassBase {{
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();       // 0x{al}
    virtual void Transfer(CPersistContext&);            // slot 18 0x{tr}
    virtual void Copy(const CDefClassBase*);            // slot 19 0x{cp}
    virtual unsigned long GetSizeofClass();             // slot 20 0x{gs}
    {mem}
}};
FABLE_STATIC_ASSERT(sizeof({c}) == 0x{size});
#endif
'''); print('new',c)
new('CMultiStaticMeshDef','0124265C','004E31FA','004EDE1B','004EB6C8','004E1533','class CMultiStaticMeshEntryDef;\n','std::vector<CMultiStaticMeshEntryDef> Meshes;       // +0x28','34')
new('CSoundAtmospheresDef','012427A4','004E32E3','004EC153','004E3FD0','004E1765','','std::vector<CCharString> SoundAtmospheres;          // +0x28','34')
