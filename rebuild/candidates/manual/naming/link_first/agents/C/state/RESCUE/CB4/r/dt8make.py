"""dt8make.py: in/C_DEFTAB_8 -- the combat ability classes: constructors, deleting destructors, Transfer/Copy/GetSizeofClass (run from wt_coord)"""
import re,os,sys,glob,shutil,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; I=L+'in/C_DEFTAB_8/'; os.makedirs(I+'src',exist_ok=True)
fs=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split(); F={os.path.basename(p)[-12:-4]:p[len('rebuild/src/'):] for p in fs}
PD={}
for k,f in (('Ego_r.pdb','egor_pdb_names.tsv'),('FableWin.pdb','fablewin_pdb_names.tsv')):
    for l in open('ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and 'CCombatAbility' in q[1]: PD.setdefault(q[1],{})[k]=q[0]
def ev(n):
    g=PD.get(n)
    if g: return ', '.join(k+' 0x'+v.upper().zfill(8) for k,v in g.items())+(' (one PDB)' if len(g)==1 else '')
    return None
SWB='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS\n'
A='CCombatAbility'
def w(a,t,leaf): open(I+f'src/{a}.cpp','w').write(t); NM[a]=leaf
NM={}
SH='// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line\'s setting.\n'
def ctor(a,c,n,tab,desc,sw,args,init,slots=25,inc='#include "fable_string.h"\n'):
    leaf=f'??0{c}@@QAE@{args[1]}@Z' if args else f'??0{c}@@QAE@XZ'
    w(a,f'''// {c}::{c}({args[0] if args else ''}) -- {desc}
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} bytes.
// Name: {ev(leaf)}. It stores the class table 0x{tab}.
// Class: engine/{c}.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all {slots} slots of Fable.exe.
// Shape: the definition modules are compiled for size. The pragma stands behind {'engine/CDefString.h' if slots==4 else 'engine/CSubDefClassBase.h'} and before the combat ability classes: in Fable.exe their small inline functions are compiled for size, the ones of the bases are not.
{SWB}{sw}{inc}#include "engine/{'CDefString' if slots==4 else 'CSubDefClassBase'}.h"
#pragma optimize("s", on)
#include "engine/{c}.h"

{c}::{c}({args[2] if args else ''})
    : {init}
{{
}}
''',leaf)
d=lambda *x:''.join(f'#define FABLE_RETAIL_{y}\n' for y in x)
MA=d('CCOMBATABILITYDATA','CCOMBATABILITYMELEEATTACKDATA'); IT=('ECombatAbilityInterfaceType interfaceType','W4ECombatAbilityInterfaceType@@','ECombatAbilityInterfaceType interfaceType')
AB=MA+d('CCOMBATABILITYATTACKBASE','CCOMBATABILITYATTACKBASE_TRANSFER'); BB=d('CCOMBATABILITYDATA','CCOMBATABILITYBLOCKINGDATA','CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR','STLP_TREE_CTOR_DTOR_OUTOFLINE','CCOMBATABILITYBLOCKDEFBASE_TRANSFER')
ctor('0044c47b',A+'MeleeAttackData',37,'01232498','the base part with the interface type, then blockable, no knockdown, no damage',MA,IT,'CCombatAbilityData(interfaceType)\n    , Blockable(true)\n    , Knockdown(false)\n    , Damage(0.0f)',4)
ctor('0044c4ab',A+'StrafingData',31,'012324AC','the base part with the interface type, then a rotation speed of 20',d('CCOMBATABILITYDATA','CCOMBATABILITYSTRAFINGDATA'),IT,'CCombatAbilityData(interfaceType)\n    , RotationSpeed(20.0f)',4)
ctor('0044c4d5',A+'ProjectileAttackData',35,'012324C0','the base part with the interface type, then no strafing while shooting and a shot accuracy of 30 percent',d('CCOMBATABILITYDATA','CCOMBATABILITYPROJECTILEATTACKDATA'),IT,'CCombatAbilityData(interfaceType)\n    , AbleToStrafeAndShoot(false)\n    , ShotAccuracyPercentage(30)',4)
ctor('0044c503',A+'AttackBase',50,'012324D4','the definition base, then the melee attack data for the interface type',AB,IT,'CombatAbility(interfaceType)')
ctor('00453e2d',A+'BlockDefBase',50,'01232E04','the definition base, then the blocking data for the interface type and the weapon class',BB,('ECombatAbilityInterfaceType interfaceType, EWeaponClass weaponClass','W4ECombatAbilityInterfaceType@@W4EWeaponClass@@','ECombatAbilityInterfaceType interfaceType, EWeaponClass weaponClass'),'CombatAbility(interfaceType, weaponClass)')
def der(k,base): u=k.upper(); return base+d(f'CCOMBATABILITY{u}',f'CCOMBATABILITY{u}_ALLOC',f'CCOMBATABILITY{u}_COPY_DECLS',f'CCOMBATABILITY{u}_DEF_OVERRIDES')
CT={'0044c535':('BlockCounterAttackDef','0123253C','ATTACK_BLOCK_COUNTER','0044fd16'),'0044c54d':('FlourishCounterAttackDef','012325A4','ATTACK_FLOURISH_COUNTER','0044fd55'),'0044c565':('GetHitCounterAttackDef','0123260C','ATTACK_GET_HIT_COUNTER','0044fd94')}
for a,(k,tab,e,g) in CT.items(): ctor(a,A+k,20,tab,f'the attack base for COMBAT_ABILITY_INTERFACE_{e}',der(k,AB),None,f'CCombatAbilityAttackBase(COMBAT_ABILITY_INTERFACE_{e})')
BT={'00453e6a':('BlockUnarmedAttackDef','01232E6C','BLOCK_UNARMED_MELEE_ATTACK','WC_UNARMED','00454a00'),'00453e84':('BlockLightWeaponAttackDef','01232ED4','BLOCK_LIGHT_MELEE_ATTACK','WC_LIGHT','00454a32'),'00453e9e':('BlockHeavyWeaponAttackDef','01232F3C','BLOCK_HEAVY_MELEE_ATTACK','WC_HEAVY','00454a64'),'00453eb8':('BlockProjectileWeaponAttackDef','01232FA4','BLOCK_PROJECTILE_ATTACK','WC_PROJECTILE','00454a96')}
for a,(k,tab,e,wc,g) in BT.items(): ctor(a,A+k,22,tab,f'the block base for COMBAT_ABILITY_INTERFACE_{e} and {wc}',der(k,BB)+d(f'CCOMBATABILITY{k.upper()}_STATGETTYPENAME'),None,f'CCombatAbilityBlockDefBase(COMBAT_ABILITY_INTERFACE_{e}, {wc})')
ctor('0044c57d',A+'StrafeDef',28,'01232674','the definition base, then the strafing data for COMBAT_ABILITY_INTERFACE_MOVEMENT_STRAFE',der('StrafeDef',d('CCOMBATABILITYDATA','CCOMBATABILITYSTRAFINGDATA')),None,'CombatAbility(COMBAT_ABILITY_INTERFACE_MOVEMENT_STRAFE)')
ctor('0044c59d',A+'UseProjectileWeaponDef',28,'012326DC','the definition base, then the projectile attack data for COMBAT_ABILITY_INTERFACE_ATTACK_PROJECTILE',der('UseProjectileWeaponDef',d('CCOMBATABILITYDATA','CCOMBATABILITYPROJECTILEATTACKDATA')),None,'CombatAbility(COMBAT_ABILITY_INTERFACE_ATTACK_PROJECTILE)')
f=I+'src/00453e2d.cpp'; q=open(f).read().replace('// Shape:','// Inline-budget: #pragma inline_depth(0) round the scaffold DestroyOne only, set back directly after it -- the call of the implicit destructor in it stays a call and VC7.1 emits 0x00453E51, which retail has out of line; this constructor is compiled before it.\n// Shape:')
open(f,'w').write(q+"""
namespace {
// Fidelity: scaffolding, not retail: an explicit call makes VC7.1 emit the implicit destructor 0x00453E51, which ??_G 0x004549CE then calls as in retail. Never called.
#pragma inline_depth(0)
void DestroyOne(CCombatAbilityBlockDefBase& def)
{
    def.CCombatAbilityBlockDefBase::~CCombatAbilityBlockDefBase();
}
#pragma inline_depth()
}
""")
leaf='??1CCombatAbilityBlockDefBase@@UAE@XZ'
w('00453e51',f"""// CCombatAbilityBlockDefBase::~CCombatAbilityBlockDefBase() -- destroy the blocking data, then the definition base
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453E51.
// Name: {ev(leaf)}; the deleting destructor 0x004549CE in slot 0 of the class table 0x01232E04 calls it, and so do those of the four derived classes.
// TU: written by the compiler in the unit of 0x00453E2D, included below with no code of its own (Option S).
#include "../src/{F['00453e2d']}"
""",leaf)
# deleting destructors: thin rows on the constructor's unit
def thin(a,k,tab,r):
    leaf=f'??_G{A}{k}@@UAEPAXI@Z'; e=ev(leaf); e2=ev(leaf.replace('??_G','??_E',1))
    w(a,f'''// {A}{k}::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x{tab}: destroy the object, then free it when flag bit 0 is set
// Leaf: {leaf}
// Name: written by the compiler; {e or (e2+' has the ??_E form' if e2 else 'no PDB has it; the class is the one of the table (RTTI)')}.
// TU: VC7.1 writes it beside the class table, in the unit of 0x{r.upper()}, included below with no code of its own (Option S).
#include "../src/{F[r]}"
''',leaf)
for r,v in CT.items(): thin(v[3],v[0],v[1],r)
for r,v in BT.items(): thin(v[4],v[0],v[1],r)
thin('0044fcd7','AttackBase','012324D4','0044c503'); thin('004549ce','BlockDefBase','01232E04','00453e2d'); thin('0044fdd3','StrafeDef','01232674','0044c57d'); thin('0044fe12','UseProjectileWeaponDef','012326DC','0044c59d')
# Transfer
def trans(a,k,tab,sw,mem,n):
    c=A+k; leaf=f'?Transfer@{c}@@UAEXAAVCPersistContext@@@Z'
    w(a,f'''// {c}::Transfer(CPersistContext& context) -- persist the combat ability data: {', '.join(mem)}, then the CCombatAbilityData part
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} bytes.
// Name: slot 18 of the class table 0x{tab}; {ev(leaf)}.
// Callees: CPersistContext::Transfer<T>, the last one for CCombatAbilityData @ 0x00452B4D.
{SWB}{sw}#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/{c}.h"

class CPersistContext {{ public:
    template <class T> void Transfer(T& value);
}};

void {c}::Transfer(CPersistContext& context)
{{
'''+''.join(f'    context.Transfer(CombatAbility.{m});\n' for m in mem)+'''    context.Transfer<CCombatAbilityData>(CombatAbility);
}
''',leaf)
trans('00452b14','AttackBase','012324D4',AB,['Blockable','Knockdown','Damage'],57)
trans('00452bb4','UseProjectileWeaponDef','012326DC',der('UseProjectileWeaponDef',d('CCOMBATABILITYDATA','CCOMBATABILITYPROJECTILEATTACKDATA')),['AbleToStrafeAndShoot','ShotAccuracyPercentage'],46)
c=A+'StrafeDef'; leaf=f'?GetSizeofClass@{c}@@UAEKXZ'
w('0044c599',f'''// {c}::GetSizeofClass() -- the size of the class
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C599.
// Name: slot 20 of the class table 0x01232674; {ev(leaf)}.
{SWB}{der('StrafeDef',d('CCOMBATABILITYDATA','CCOMBATABILITYSTRAFINGDATA'))}#include "fable_string.h"
#include "engine/{c}.h"
#pragma optimize("s", on)

unsigned long {c}::GetSizeofClass()
{{
    return sizeof({c});
}}
''',leaf)
for a in '0044c549 0044c561 00453e80 00453e9a 00453ed2 00454ab2 00461b98 00461d0d 00461d2c 00463bdb'.split():
    t=open(L+f'in/C_DEFTAB_4/src/{a}.cpp').read(); open(I+f'src/{a}.cpp','w').write(t); NM[a]=re.search(r'// Leaf: (\S+)',t)[1]
CB3={x.strip() for x in open(L+'../CB3/in/C_BLOCKDEF_1/rows.txt')}   # the block family is CB3's kit C_BLOCKDEF_1
for a in list(NM):
    if a in CB3: del NM[a]; os.remove(I+f'src/{a}.cpp')
if os.path.exists(I+'hdr/CCombatAbilityBlockDefBase.h'): os.remove(I+'hdr/CCombatAbilityBlockDefBase.h')
H={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
open(I+'rows.txt','w').write(''.join(a+'\n' for a in sorted(NM))); open(I+'names.txt','w').write(''.join(f'{a}={s}\n' for a,s in sorted(NM.items()) if H.get(a)!=s)); open(I+'desc.py','w').write('D={}\n')
open(I+'NEW','w').write(''.join('rebuild/include/engine/'+x+'\n' for x in sorted(os.listdir(I+'hdr'))))
print(len(NM),' '.join(sorted(NM)))
print('NO PDB',[ (a,n) for a,n in NM.items() if not ev(n)])
