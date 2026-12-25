"""dt5hdr.py: headers and Alloc rows of nine definition classes whose Alloc unit still has a local class -> in/C_DEFTAB_5; constructor rows become thin rows on them"""
import re,glob
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; O=L+'in/C_DEFTAB_5/'; H='rebuild/include/engine/'
P={}
for f,n in (('egor_pdb_names.tsv','Ego_r.pdb'),('fablewin_pdb_names.tsv','FableWin.pdb')):
    for l in open('ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t'); P.setdefault(q[-1],{})[n]='0x'+q[0].upper().zfill(8)
def ev(s): d=P[s]; return ', '.join(a+' '+b for a,b in d.items())+('' if len(d)>1 else ' (one PDB)')
def alloc(c,r):
    s=f'?Alloc@{c}@@SIPAVCDefClassBase@@XZ'
    return f'''#ifdef FABLE_RETAIL_{c.upper()}_ALLOC
    // Opt-in (row 0x{r.upper()}): the static allocator {s} ({ev(s)}). Declaration only.
public:
    static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
'''
def over(c,r,tab,which,sfx='DEF_OVERRIDES'):
    T={'Transfer':(18,'virtual void Transfer(class CPersistContext&);',f'?Transfer@{c}@@UAEXAAVCPersistContext@@@Z'),'Copy':(19,'virtual void Copy(const class CDefClassBase*);',f'?Copy@{c}@@UAEXPBVCDefClassBase@@@Z'),'GetSizeofClass':(20,'virtual unsigned long GetSizeofClass();',f'?GetSizeofClass@{c}@@UAEKXZ')}
    return f'''#ifdef FABLE_RETAIL_{c.upper()}_{sfx}
    // Opt-in (row 0x{r.upper()}): the class's own functions in the class table 0x{tab.upper()} of Fable.exe, as the PDB class record declares them. Declarations only.
public:
'''+''.join(f'    {T[w][1]:58}// slot {T[w][0]}, {ev(T[w][2])}\n' for w in which)+'#endif\n'
def sub(t,a,b,n=1):
    assert t.count(a)==n,(a,t.count(a)); return t.replace(a,b)
A={'CBuyHouseDef':('004d7b5b','004d324b','0123a61c'),'CStockItemDef':('004d8482','004d40fe','0123b74c'),'COccupiableDef':('004d88fc','004d4e66','0123c514'),'CCameraCollisionDef':('004d9465','004d6239','0123dfbc'),
   'CVillageMemberDef':('004da7ad','004d7a0f','0123e854'),'CContextSensitiveItemDef':('0044f969','0044c368','0123227c'),'CDragonActionHoverDef':('0044fec7','0044c5e9','01232814'),
   'CEngineDef':('004343f0','00433f90','0123118c'),'CConfigOptionsDefaultsDef':('00434660','00434240','0123125c')}
out={}
for c in ('CBuyHouseDef','COccupiableDef','CCameraCollisionDef','CVillageMemberDef'):
    t=open(H+c+'.h').read(); m=re.search(r'    virtual unsigned long GetSizeofClass\(\);[^\n]*\n',t); out[c]=t[:m.end()]+alloc(c,A[c][0])+t[m.end():]
c='CStockItemDef'; t=open(H+c+'.h').read(); a='float ChanceOfBecomingAvailable;bool CanBeDisplayedInShop;};\nFABLE_STATIC_ASSERT(sizeof(CStockItemDef)==0x40);\nFABLE_STATIC_ASSERT(offsetof'
out[c]=sub(t,a,a.replace('InShop;};\n','InShop;\n'+over(c,A[c][0],A[c][2],('Transfer','Copy','GetSizeofClass'))+alloc(c,A[c][0])+'};\n'))
c='CContextSensitiveItemDef'; t=open(H+c+'.h').read(); a='public:\n    virtual unsigned long GetSizeofClass();\n#endif\n'
out[c]=sub(t,a,a+over(c,A[c][0],A[c][2],('Transfer','Copy'))+alloc(c,A[c][0]))
c='CDragonActionHoverDef'
out[c]=f'''#ifndef FABLE_ENGINE_CDRAGONACTIONHOVERDEF_H
#define FABLE_ENGINE_CDRAGONACTIONHOVERDEF_H
// CDragonActionHoverDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x{A[c][2].upper()}): the hover action of a dragon. Member and functions from the class
// record of Ego_r.pdb and FableWin.pdb; sizeof 0x2C (GetSizeofClass 0x0044C5FB).
// Needs FABLE_RETAIL_DEF_CLASS_BASE (engine/CSubDefClassBase.h).
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
class CDragonActionHoverDef : public CSubDefClassBase {{
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x00452CCD
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x0045406A
    virtual unsigned long GetSizeofClass();                   // slot 20 0x0044C5FB
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x0044FEC7
    float WindSpeed;                                          // +0x28
}};
FABLE_STATIC_ASSERT(sizeof(CDragonActionHoverDef) == 0x2c);
#endif
'''
c='CEngineDef'; t=open(H+c+'.h').read()
mem=[l.split('\t')[3:] for l in open('ghidra_out/struct_layouts_egor.tsv') if l.startswith('CEngineDef\t') and '_padding_' not in l]
off=[int(l.split('\t')[2]) for l in open('ghidra_out/struct_layouts_egor.tsv') if l.startswith('CEngineDef\t') and '_padding_' not in l]
model='''#ifdef FABLE_RETAIL_CENGINEDEF_CLASS
// Opt-in (rows 0x004343F0 and 0x00433F90; needs FABLE_RETAIL_DEF_CLASS_BASE): the class on its base CParentDefClassBase (RTTI of Fable.exe, class table 0x0123118C;
// Alloc 0x004343F0 expands the constructor of that base), with the members of Ego_r.pdb (offsets there + 4) and the functions of the PDB class record.
#include "engine/CParentDefClassBase.h"
class CPersistContext;
class CEngineDef : public CParentDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x00433FE0
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x00434360
    virtual unsigned long GetSizeofClass();                   // slot 20 0x00433FD0
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x004343F0
'''+''.join(f'    {k:5} {n.strip()+";":52}// +0x{o-4:02x}\n' for (k,n),o in zip([(x[0],x[1]) for x in mem],off))+'''};
FABLE_STATIC_ASSERT(sizeof(CEngineDef) == 0x80);
#else
'''
t=sub(t,'#include "engine/CDefClassBase.h"\nclass CEngineDef : public CDefClassBase {','#include "engine/CDefClassBase.h"\n'+model+'class CEngineDef : public CDefClassBase {')
out[c]=sub(t,'FABLE_STATIC_ASSERT_AT(24, sizeof(CEngineDef) == 0x80);\n','FABLE_STATIC_ASSERT_AT(24, sizeof(CEngineDef) == 0x80);\n#endif // FABLE_RETAIL_CENGINEDEF_CLASS\n')
c='CConfigOptionsDefaultsDef'; t=open(H+c+'.h').read(); a='    float         MaxEffectsDetail;                                  // +0x70\n'
out[c]=sub(t,a,a+over(c,A[c][0],A[c][2],('Transfer','Copy','GetSizeofClass'))+alloc(c,A[c][0]))
for c,t in out.items(): open(O+f'hdr/{c}.h','w').write(t)
SW={'CStockItemDef':['CSTOCKITEMDEF','CSTOCKITEMDEF_DEF_OVERRIDES','CSTOCKITEMDEF_ALLOC'],'CContextSensitiveItemDef':['CCONTEXTSENSITIVEITEMDEF_CLASS','CCONTEXTSENSITIVEITEMDEF_RTTI_DECLS','CCONTEXTSENSITIVEITEMDEF_DEF_OVERRIDES','CCONTEXTSENSITIVEITEMDEF_ALLOC'],
 'CDragonActionHoverDef':[],'CEngineDef':['CENGINEDEF_CLASS'],'CConfigOptionsDefaultsDef':['CCONFIGOPTIONSDEFAULTSDEF_PASS22','CCONFIGOPTIONSDEFAULTSDEF_DEF_OVERRIDES','CCONFIGOPTIONSDEFAULTSDEF_ALLOC']}
for c,(al,ct,tab) in A.items():
    old=open(glob.glob(f'rebuild/src/compiled/*/*/*_{al}.cpp')[0]).read(); b=re.search(r'@ 0x[0-9A-F]{8}, (?:oracle |length )*(\d+) bytes|length (\d+) bytes',old); b=b.group(1) or b.group(2)
    sw=['DEF_CLASS_BASE']+SW.get(c,[c.upper()+'_VIRTUAL_MODEL',c.upper()+'_ALLOC']); big=c in('CEngineDef','CConfigOptionsDefaultsDef'); inc=[f'engine/{c}.h']; pre=''
    if c in('CStockItemDef','CContextSensitiveItemDef'): sw=['CCHARSTRING']+sw
    if big: sw=['CCHARSTRING','CDEFSTRINGTABLE','DEF_CLASS_BASE','CPARENTDEFCLASSBASE','DEF_CLASS_BASE_CTORS','CVECTORMAP_CTOR']+sw[1:]; inc=['fable_string.h','engine/CDefString.h','engine/CVectorMap.h']+inc
    s=f'?Alloc@{c}@@SIPAVCDefClassBase@@XZ'
    base='the constructors of the base definitions, expanded,' if big else "the base's constructor 0x0044C0C0"
    t=f'''// {c}::Alloc() -- factory of the definition class: new {c}, with the compiler's own default constructor expanded ({base} then the class table 0x{tab.upper()})
// Leaf: {s}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{al.upper()}, {b} bytes.
// Name: {ev(s)}.
// Identity: the block has sizeof({c}) bytes, and the stored class table 0x{tab.upper()} is {c}'s by RTTI.
// Class: engine/{c}.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x{ct.upper()} (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
'''+''.join(f'#define FABLE_RETAIL_{x}\n' for x in sw)
    if big: t=t+''.join(f'#include "{i}"\n' for i in inc[:-1])+'#define FABLE_PDCB_TYPED_MEMBERS\n'+f'#include "{inc[-1]}"\n'
    else: t+=''.join(f'#include "{i}"\n' for i in inc)
    t+=f'#pragma optimize("s", on)\n\nCDefClassBase* FABLE_FASTCALL {c}::Alloc()\n{{\n    return new {c};\n}}\n'
    if big and 'optimize("s"' not in old: t=t.replace('// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line\'s setting.\n','').replace('#pragma optimize("s", on)\n','')
    open(O+f'src/{al}.cpp','w').write(t)
print(len(out))
S0={'CBuyHouseDef':'004d7b7f','CStockItemDef':'004d84a6','COccupiableDef':'004d8920','CCameraCollisionDef':'004d9489','CVillageMemberDef':'004da7d1','CContextSensitiveItemDef':'0044f98d','CDragonActionHoverDef':'0044feeb'}
def pd(s): return ev(s) if s in P else None
for c,(al,ct,tab) in A.items():
    u=glob.glob(f'rebuild/src/compiled/*/*/*_{al}.cpp')[0][len('rebuild/'):]
    s=f'??0{c}@@QAE@XZ'; e=pd(s); assert e,s
    open(O+f'src/{ct}.cpp','w').write(f'// {c}::{c}() -- the implicit default constructor: the base, then the class table 0x{tab.upper()}\n// Leaf: {s}\n// Name: {e}; both type records mark it compiler-generated.\n// TU: VC7.1 writes it in the unit of Alloc 0x{al.upper()}, which expands it; included below with no code of its own (Option S).\n#include "../{u}"\n')
    if c in S0:
        s=f'??_G{c}@@UAEPAXI@Z'; e=pd(s) or pd('??_E'+s[4:]) ; print(c,e)
        open(O+f'src/{S0[c]}.cpp','w').write(f"// {c}::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x{tab.upper()}: run the destructors of the bases, then free the object when flag bit 0 is set\n// Leaf: {s}\n// Name: written by the compiler; {e} {'has it' if e and '(one' in e else 'have it'}.\n// TU: VC7.1 writes it beside the class table, in the unit of Alloc 0x{al.upper()}, included below with no code of its own (Option S).\n#include \"../{u}\"\n")
