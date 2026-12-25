import re,glob
B='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_DEFTAB_4/'
def src(a): return open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read()
PD={}
for f,n in (('egor_pdb_names.tsv','Ego_r.pdb'),('fablewin_pdb_names.tsv','FableWin.pdb')):
    for l in open('ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: PD.setdefault(q[1],[]).append(n+' 0x'+q[0].upper().zfill(8))
def ev(s): p=PD[s]; return ', '.join(p)+('' if len(p)>1 else ' (one PDB)')
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r'); import vt
C={'CSpecialAbilitiesForcePushDataDef':('01232144','0044f8a5','float','Damage'),'CAbilityDef':('012328e4','0044ff53','EHeroAbility','Ability'),'CDrunkennessDef':('0123cb3c','004d8c91','float','DrunkennessThresholdMult')}
for c,(tab,al,ty,m) in C.items():
    G=c.upper(); s=['%08X'%vt.rd(int(tab,16)+4*k) for k in (18,19,20)]; tab=tab.upper(); print(c,s)
    decl=f'''    virtual void Transfer(CPersistContext&);                  // slot 18 0x{s[0]}
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x{s[1]}
    virtual unsigned long GetSizeofClass();                   // slot 20 0x{s[2]}
'''
    inc=f'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n'+(f'#define FABLE_RETAIL_{G}_DEF_OVERRIDES\n#include "fable_string.h"\n' if 'Drunk' in c else '')+f'#include "engine/{c}.h"\n'
    if 'Drunk' in c:
        t=open(f'rebuild/include/engine/{c}.h').read(); a='public: static CCharString FABLE_FASTCALL StatGetTypeName();\n#endif\n'; assert t.count(a)==1
        t=t.replace(a,a+f'''#ifdef FABLE_RETAIL_{G}_DEF_OVERRIDES
// Opt-in (rows 0x004D8C91 and 0x004E0F1B): the class's own functions in the class table 0x{tab} of Fable.exe and the static allocator, as the class records of both PDBs
// declare them. Declarations only.
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x{al.upper()}
{decl}#endif
''')
        t=t.replace('class CDrunkennessDef : public','class CPersistContext;\nclass CDrunkennessDef : public') if 0 else t.replace('virtual void Transfer(CPersistContext&); ','virtual void Transfer(class CPersistContext&);')
        open(B+f'hdr/{c}.h','w').write(t)
    else:
        open(B+f'hdr/{c}.h','w').write(f'''#ifndef FABLE_ENGINE_{G}_H
#define FABLE_ENGINE_{G}_H
// {c} : CSubDefClassBase (RTTI of Fable.exe, class table 0x{tab}, 25 slots). Member from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv, the same offset);
// functions from the class records of Ego_r.pdb and FableWin.pdb, which mark the default constructor compiler-generated (not declared here).
// Needs FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_DEF_CLASS_BASE.
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
'''+('#include "engine/EHeroAbility.h"\n' if ty[0]=='E' else '')+f'''class CPersistContext;
class {c} : public CSubDefClassBase {{
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x{al.upper()}
{decl}    {ty+" "+m+";":58}// +0x28
}};
FABLE_STATIC_ASSERT(sizeof({c}) == 0x2c);
#endif
''')
    t=src(al); i=t.index('#define'); j=t.index('CDefClassBase* FABLE_FASTCALL %s::Alloc'%c)
    h=re.sub(r'// Class: no engine header.*?(?=// Overrides:|\n#|$)','// Class: engine/%s.h, with the Ego_r.pdb member; sizeof asserted there against the push of Fable.exe.\n'%c,t[:i],flags=re.S)
    if 'engine/%s.h'%c not in h: print('NO CLASS LINE',al); print(h)
    open(B+f'src/{al}.cpp','w').write(h+inc+'#pragma optimize("s",on)\n// (the size pragma follows the includes, so the shared headers\' inline COMDATs keep the command-line /O2, as retail\'s copies)\n\n'+t[j:].rstrip()+'\n')
    lf=f'?Copy@{c}@@UAEXPBVCDefClassBase@@@Z'
    open(B+f'src/{s[1].lower()}.cpp','w').write(f'''// {c}::Copy(const CDefClassBase* other) -- copy every member of another {c}
// Leaf: {lf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{s[1]}.
// Name: slot 19 of the class table 0x{tab}; {ev(lf)}.
{inc}#pragma optimize("s", on)

void {c}::Copy(const CDefClassBase* other)
{{
    const {c}& source = *(const {c}*)other;
    CDefClassBase::operator=(source);
    {m} = source.{m};
}}
''')
