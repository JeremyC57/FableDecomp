"""defhdr.py: hdr/ files of the DEF kit: one switch _DTOR_DECL per class whose deleting destructor calls a destructor of its own"""
import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; H='rebuild/include/engine/'
T={'CThingCreatureDef':('00670f70','00671100'),'CCombatTypeDef':('00455da3','00455dff'),'CHeroStatsDef':('004560e1','0045619e'),'CSpecialAbilitiesMultiStrikeDef':('00457178','0045720a'),'CSpecialAbilitiesPhysicalShieldDef':('00457776','0045784b'),'CSpecialAbilitiesDrainLifeDef':('004578de','00457936'),'CSpecialAbilitiesHealLifeDef':('00457973','004579c2'),'CSpecialAbilitiesTurncoatSpellDef':('00457a83','00457ae4'),'CSpecialAbilitiesDivineWrathDef':('00458033','00458111'),'CSoundDef':('00458413','00458476'),'CArmourDef':('00458573','004585bd')}
import glob,os
for _f in glob.glob(L+'in/C_DEFX/hdr/*.h'): os.remove(_f)
P={}
for f,n in (('egor_pdb_names.tsv','Ego_r.pdb'),('fablewin_pdb_names.tsv','FableWin.pdb')):
    for l in open('ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        for x in q:
            if x.startswith('??1') and x.endswith('@@UAE@XZ'): P.setdefault(x,[]).append((n,next((y for y in q if re.fullmatch(r'(0x)?[0-9A-Fa-f]{6,8}',y)),'?')))
for c,(r,d) in T.items():
    h=open(H+c+'.h').read(); n='??1%s@@UAE@XZ'%c; ev=', '.join(a+' 0x'+b.replace('0x','').upper().zfill(8) for a,b in P.get(n,[]))
    body=f'''#ifdef FABLE_RETAIL_{c.upper()}_DTOR_DECL
    // Opt-in (row 0x{r.upper()}): the destructor {n} 0x{d.upper()} ({ev}) stays a call in the deleting destructor, slot 0, as in Fable.exe.
    // Declaration only; slot 0 is the base's.
public:
    virtual ~{c}();
#endif
'''
    if c=='CSpecialAbilitiesMultiStrikeDef':
        body+=f'''#ifdef FABLE_RETAIL_{c.upper()}_DEF_OVERRIDES
    // Opt-in (row 0x{r.upper()}): the default constructor and the overrides of slots 18 and 20 of the class table 0x0123412C, as both PDBs' class records
    // declare them (0x{r.upper()}, 0x00472415, 0x004571E8). Declarations only.
public:
    {c}();
    virtual void Transfer(CPersistContext&);
    virtual unsigned long GetSizeofClass();
#endif
'''
    m=[x for x in re.finditer(r'(?m)^class (?:__declspec\(novtable\) )?%s ?: ?public'%c,h)]
    e=h.index('\n};',m[-1].start())+1
    h=h[:e]+body+h[e:]; open(L+f'in/C_DEFX/hdr/{c}.h','w').write(h); print(c,ev)
D=L+'in/C_DEFX/hdr/'
def rd(c):
    import os
    return open(D+c+'.h').read() if os.path.exists(D+c+'.h') else open(H+c+'.h').read()
# CExpressionDef: constructor of the second branch
h=rd('CExpressionDef'); a='''    EExpressionInventoryType ExpressionType;                         // +0x8c
'''; assert h.count(a)==1
h=h.replace(a,a+'''#ifdef FABLE_RETAIL_CEXPRESSIONDEF_CTOR_DECL
    CExpressionDef();                                                // 0x00456964, opt-in (that row): ??0CExpressionDef@@QAE@XZ (both PDBs)
#endif
'''); open(D+'CExpressionDef.h','w').write(h)
# CThingBaseDef: destructor
h=rd('CThingBaseDef'); a='#ifdef FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL\n'; assert h.count(a)==1
h=h.replace(a,'''#ifdef FABLE_RETAIL_CTHINGBASEDEF_DTOR_DECL
    virtual ~CThingBaseDef();                                    // 0x00454B4C, opt-in: ??1CThingBaseDef@@UAE@XZ (FableWin.pdb), called by the deleting destructors of the derived defs
#endif
'''+a); open(D+'CThingBaseDef.h','w').write(h)
# CHeroStatsDef: all vectors typed
h=rd('CHeroStatsDef'); a='#include "engine/CParentDefClassBase.h"\n'; assert h.count(a)==1
h=h.replace(a,a+'''#ifdef FABLE_RETAIL_CHEROSTATSDEF_VECTORS   // opt-in (row 0x004560E1): every table as the STLport vector of its Ego_r.pdb type; same offsets
#define FABLE_RETAIL_CHEROSTATSDEF_APPEARANCESCALING
#define FABLE_RETAIL_CHEROSTATSDEF_RENOWNLEVELS
#define FABLE_RETAIL_CHEROSTATSDEF_STATLEVELS
#define FABLE_RETAIL_HUD_STAMINA_PASS30
#endif
''')
import re as _r
def sub(m):
    return '#ifdef FABLE_RETAIL_CHEROSTATSDEF_VECTORS\n    std::vector<%s> %s;\n#else\n%s\n#endif'%(m[2],m[1],m[0])
i=h.index('unsigned char RenownLevelMaxFollowers')
for n in ('RenownLevelMaxFollowers','TradeSkillForGuileLevel','MaxHitPointsPerHealthLevel','SoundDistanceMultiplierPerStealthLevel','VisibilityMultiplierPerStealthLevel'):
    h=_r.sub(r'    unsigned char (%s)\[0xc\]; .*?vector<(\w+)>'%n,sub,h,count=1)
open(D+'CHeroStatsDef.h','w').write(h)

# CArmourDef: the three maps typed, for the constructor (no novtable)
h=rd('CArmourDef')
a='#ifdef FABLE_RETAIL_CARMOURDEF_DTOR\n#include "engine/EObjectAugmentationType.h"\n'; assert h.count(a)==1
h=h.replace(a,a.replace('#ifdef FABLE_RETAIL_CARMOURDEF_DTOR','#if defined(FABLE_RETAIL_CARMOURDEF_DTOR) || defined(FABLE_RETAIL_CARMOURDEF_DTOR_DECL)'))
a='#ifdef FABLE_RETAIL_CARMOURDEF_DTOR\n// NF84 opt-in'; assert h.count(a)==1
h=h.replace(a,a.replace('#ifdef FABLE_RETAIL_CARMOURDEF_DTOR','#if defined(FABLE_RETAIL_CARMOURDEF_DTOR) || defined(FABLE_RETAIL_CARMOURDEF_DTOR_DECL)   // _DTOR_DECL: opt-in (row 0x00458573), the same without novtable'))
i=h.index('#ifdef FABLE_RETAIL_CARMOURDEF_DTOR_DECL\n    // Opt-in'); j=h.index('#endif\n',i)+7; h=h[:i]+h[j:]
open(D+'CArmourDef.h','w').write(h)
h=rd('CBrainDef'); a="""    CBrainDef();
    virtual void Transfer"""; assert h.count(a)==1
h=h.replace(a,"""    CBrainDef();
#ifdef FABLE_RETAIL_CBRAINDEF_DTOR_DECL
    virtual ~CBrainDef();                                // opt-in (row 0x00459A6F): ??1CBrainDef@@UAE@XZ 0x00459ABE stays a call in the deleting destructor 0x00459AA2
#endif
    virtual void Transfer""")
open(D+'CBrainDef.h','w').write(h)

h=rd('CSpecialAbilitiesUnholyPowerDef'); a="""    CSpecialAbilitiesUnholyPowerDef();
    virtual void Transfer"""; assert h.count(a)==1
h=h.replace(a,"""    CSpecialAbilitiesUnholyPowerDef();
#ifdef FABLE_RETAIL_CSPECIALABILITIESUNHOLYPOWERDEF_DTOR_DECL
    virtual ~CSpecialAbilitiesUnholyPowerDef();          // opt-in (row 0x004581F8): 0x004582D6 stays a call in the deleting destructor 0x004582BA
#endif
    virtual void Transfer""")
open(D+'CSpecialAbilitiesUnholyPowerDef.h','w').write(h)

# new headers
V='std::vector<%s,std::allocator<%s> >'
M=[('float','RunSpeed',0x3c),('v','DashDistance',0x40),('v','RadiusOfEffect',0x4c),('v','BattleChargeDamage',0x58),('float','BattleChargeCombatMultiplierFactor',0x64),('float','BattleChargeRadialStartSeconds',0x68),('float','BattleChargeRadialEndSeconds',0x6c),('float','BattleChargeRadialThreshold',0x70),('float','BattleChargeRadialLength',0x74),('float','BattleChargeRadialIntensity',0x78),('float','BattleChargeRadialFade',0x7c),('float','BattleChargeRadialRange',0x80),('float','BattleChargeRadialTwist',0x84),('float','PoseDelaySecs',0x88),('float','ChargeDelay',0x8c),('l','NumPeopleHit',0x90),('float','DragonExtraGumphRadiusMultiplier',0x9c),('float','DragonExtraGumphRadius',0xa0)]
mem=''.join(('    '+{'v':V%('float','float'),'l':V%('long','long')}.get(a,a)+' '+n+';').ljust(76)+'// +0x%X\n'%o for a,n,o in M)
c='CSpecialAbilitiesBattleChargeDef'; U=c.upper()
open(D+c+'.h','w').write(f'''#ifndef FABLE_ENGINE_{U}_H
#define FABLE_ENGINE_{U}_H
// {c} (new shared header, row 0x004570D3): members in the order, type and spelling of Ego_r.pdb and FableWin.pdb (Ego_r 0xB8 bytes with 16-byte
// vectors), 0xA4 bytes in Fable.exe (GetSizeofClass 0x00457110) on the 0x39-byte CParentDefClassBase. Class table 0x012340C4, 25 slots; its own functions:
// slot 0 0x00457116, slot 18 Transfer 0x0046A178, slot 19 Copy 0x0045F630, slot 20 GetSizeofClass 0x00457110; the rest is the base's. The destructor
// 0x00457132 is a call in slot 0, so it is declared here. Needs FABLE_RETAIL_DEF_CLASS_BASE before the first include.
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
class {c} : public CParentDefClassBase {{
public:
    {c}();                                  // 0x004570D3 ??0{c}@@QAE@XZ (Ego_r.pdb 0x0045FA3E, FableWin.pdb 0x01940270)
    virtual ~{c}();                         // 0x00457132 ??1{c}@@UAE@XZ (0x0045FC55, 0x0194070F)
    virtual void Transfer(CPersistContext& context);                        // slot 18 0x0046A178
    virtual void Copy(const CDefClassBase* other);                          // slot 19 0x0045F630
    virtual unsigned long GetSizeofClass();                                 // slot 20 0x00457110
{mem}}};
FABLE_STATIC_ASSERT_AT(12, sizeof({c}) == 0xa4);
#endif // FABLE_ENGINE_{U}_H
''')
c='CThingGroupDef'; U=c.upper()
open(D+c+'.h','w').write(f'''#ifndef FABLE_ENGINE_{U}_H
#define FABLE_ENGINE_{U}_H
// {c} (new shared header, row 0x00459537): Ego_r.pdb and FableWin.pdb: CParentDefClassBase and one member, `bool Dummy` (Ego_r +0x3D, here +0x39, the byte behind the packed base).
// 0x3A bytes in Fable.exe (Alloc 0x00462864). Class table 0x01234F8C, 25 slots; its own functions: slot 0 0x00459550, slot 18 Transfer 0x0045954D,
// slot 19 Copy 0x0046284B, slot 20 GetSizeofClass 0x00459549 (`return 58`); the rest is the base's. The destructor is implicit: slot 0 calls ~CParentDefClassBase
// 0x00430300 directly. Needs FABLE_RETAIL_DEF_CLASS_BASE before the first include.
#include "engine/CParentDefClassBase.h"
class CPersistContext;
class {c} : public CParentDefClassBase {{
public:
    // implicit constructor 0x00459537 ??0{c}@@QAE@XZ (FableWin.pdb 0x0191D9D7, one PDB)
    static CDefClassBase* FABLE_FASTCALL Alloc();                        // 0x00462864 ?Alloc@{c}@@SIPAVCDefClassBase@@XZ (both PDBs)
    virtual void Transfer(CPersistContext& context);                     // slot 18 0x0045954D
    virtual void Copy(const CDefClassBase* other);                       // slot 19 0x0046284B
    virtual unsigned long GetSizeofClass();                              // slot 20 0x00459549
    bool Dummy;                                                          // +0x39
}};
FABLE_STATIC_ASSERT_AT(12, sizeof({c}) == 0x3a);
#endif // FABLE_ENGINE_{U}_H
''')

for c,cp,op,ev in (('CSpecialAbilitiesPhysicalShieldDef','0045FEDE','0045FEE3','Ego_r.pdb 0x00477F6C, FableWin.pdb 0x01944453'),('CSpecialAbilitiesDrainLifeDef','004600C6','004600CB','Ego_r.pdb 0x0047819F, FableWin.pdb 0x01944CB0')):
    h=rd(c); a="""    virtual unsigned long GetSizeofClass();
#endif
"""; assert h.count(a)==1
    h=h.replace(a,a+f"""#ifdef FABLE_RETAIL_{c.upper()}_ASSIGN_DECL
    // Opt-in (row 0x{cp}, Copy, slot 19): the assignment 0x{op} ??4{c}@@QAEAAV0@ABV0@@Z ({ev}) is the target of its jump. Declaration only.
    {c}& operator=(const {c}&);
#endif
"""); open(D+c+'.h','w').write(h)
