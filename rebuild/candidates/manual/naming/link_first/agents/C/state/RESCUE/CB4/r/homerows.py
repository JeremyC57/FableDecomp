import glob,sys,os
W='/tmp/claude-0/s/912842151751/scratchpad/'; L=W+'lanes/CB4/'; LT=W+'wt_coord/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator',LT+'/coordinator/kit',LT]; sys.dont_write_bytecode=True
from objeq_rename import coff
def size(a,s):
    q,y=coff(L+f'homeobj/{a}.obj')
    for v in y.values():
        if v['name']==s and v['sec']>0: return len(q[v['sec']-1]['raw'].rstrip(b'\xcc'))
CG='VC7.1 writes it where the class table is written'; BO='compiler-generated in Ego_r.pdb and FableWin.pdb; '
for k,a,s,inc,d,why in (
 ('C_DEFTAB_3F','004e3cb3','??1CContainerRewardHeroDef@@UAE@XZ','004e247a','destroys the ObjectFamilies array, then the base',BO+CG),
 ('C_DEFTAB_3F','0044f81a','??1CHeroMarriageDef@@UAE@XZ','0044c29c','destroys the five CCharString members, then the base',BO+CG),
 ('C_DEFTAB_3F','004573fd','??1CSpecialAbilitiesBerserkDef@@UAE@XZ','004572ce','destroys the vectors, last declared first, then the CParentDefClassBase part',BO+CG),
 ('C_DEFTAB_3F','004575fc','??1CSpecialAbilitiesBulletTimeDef@@UAE@XZ','00457537','destroys the seven screen filter vectors, last declared first, then the CParentDefClassBase part',BO+CG),
 ('C_DEFTAB_3F','00457ca0','??1CSpecialAbilitiesLightningSpellDef@@UAE@XZ','00457b8b','destroys the vectors, last declared first, then the CParentDefClassBase part',BO+CG),
 ('C_DEFTAB_3F','004d7fad','??1CTrophyDef@@UAE@XZ','004d36fe','destroys the seven sound name strings in reverse order, then the base',BO+CG),
 ('C_DEFTAB_3G','0045641a','??1CAppearanceModifierDef@@UAE@XZ','004546af','destroys the MorphGraphics array and HideMaterials, then the base',BO+CG),
 ('C_DEFTAB_3G','004e2365','??1CQuestCardDef@@UAE@XZ','004e00bc','destroys the members, last declared first, then the base',BO+CG),
 ('C_DEFTAB_3G','004e3d4a','??1CWeaponDef@@UAE@XZ','004e2612','destroys the members, last declared first, then the base',BO+CG),
 ('C_DEFTAB_3G','0046fece','??0CAppearanceModifierGraphics@@QAE@XZ','004546af','clears the three pointers of its array',BO+'VC7.1 writes it where the constructor of CAppearanceModifierDef expands it'),
 ('C_DEFTAB_10','00432c40','?Alloc@CUIMiscThingsDef@NUISystem@@SIPAVCDefClassBase@@XZ','004304e0','creates a definition','its `new` is what makes VC7.1 write the constructor and the class table'),
 ('C_SHADERTAB_1','00bb1db0','??0CParticleSimulationRenderData@@QAE@XZ','00bb63a0','the base constructor, then this class\'s table','compiler-generated in Ego_r.pdb; VC7.1 writes it where a derived constructor expands it')):
    n=s.split('@')[0]; c=n[3:]; fn=(f'{c}::~{c}()' if n[:3]=='??1' else f'{c}::{c}()' if n[:3]=='??0' else 'NUISystem::CUIMiscThingsDef::Alloc()')
    g=glob.glob(f'rebuild/src/compiled/*/*/*_{inc}.cpp')[0].split('rebuild/')[1]
    x=open(L+f'in/{k}/src/{inc}.cpp').read(); assert '../src/compiled' not in x,(a,inc)
    open(L+f'in/{k}/src/{a}.cpp','w').write(f'// {fn} -- {d}\n// Leaf: {s}\n// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {size(a,s)} bytes.\n// TU: {why}. The unit of 0x{inc.upper()} is included below, with no code of its own (Option S).\n#include "../{g}"\n')
    r=L+f'in/{k}/rows.txt'; R=sorted(set(open(r).read().split())|{a}); open(r,'w').write('\n'.join(R)+'\n'); print(k,a,size(a,s),len(R))
