"""defgen.py [ROW...]: trial texts in in/C_DEFX/src: constructor rows of definition classes on the shared header with its override switches"""
import re,os,sys,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; I=L+'in/C_DEFTAB_1/src/'; O=L+'in/C_DEFX/src/'; os.makedirs(O,exist_ok=True); H='rebuild/include/engine/'
C={'00459102':'CThingObjectDef','00454d9e':'CThingHolySiteDef','00454df4':'CThingMarkerDef','00454f32':'CThingVillageDef','004550ac':'CInventoryDef','00455da3':'CCombatTypeDef','004560e1':'CHeroStatsDef','00456964':'CExpressionDef','00456f09':'CVillagerInteractionsDef','00457178':'CSpecialAbilitiesMultiStrikeDef','00457776':'CSpecialAbilitiesPhysicalShieldDef','004578de':'CSpecialAbilitiesDrainLifeDef','00457973':'CSpecialAbilitiesHealLifeDef','00457a83':'CSpecialAbilitiesTurncoatSpellDef','00458033':'CSpecialAbilitiesDivineWrathDef','00458413':'CSoundDef','00458573':'CArmourDef','00471f60':'COpinionDeedReactionDef'}
X={'00457973':['FABLE_RETAIL_CTCHEALLIFE_START_ORIGINAL'],'004578de':['FABLE_RETAIL_CDRAINLIFEDEF_PASS22'],'00455da3':['FABLE_RETAIL_CCOMBATTYPEDEF'],'004550ac':['FABLE_RETAIL_CINVENTORYDEF_FULL'],'00457776':['FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26'],'00456964':['FABLE_RETAIL_INVENTORY_EXPRESSIONS_PASS26']}
exec(open(L+'r/defgen_x.py').read()) if os.path.exists(L+'r/defgen_x.py') else None
for r in sys.argv[1:] or C:
    c=C[r]; t=open(I+r+'.cpp').read(); h=open(H+c+'.h').read()
    sw=sorted(set(re.findall(r'\b(FABLE_RETAIL_%s_(?:DEF_OVERRIDES|RTTI_DECLS|COPY_DECLS|DTOR_DECL|DTOR_DECL_ONLY|VALIDATE))\b'%c.upper(),h)))
    com=[]
    for l in t.split('\n'):
        if not l.startswith('//'): break
        com.append(l)
    com=[l for l in com if not re.match(r'// (Header debt|Model|Plan phase|Label)',l)]
    base=['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CDEFSTRING','FABLE_RETAIL_CDEFSTRINGTABLE','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_STLP_VECTOR','FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE','FABLE_RETAIL_STLP_MAP','FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY']
    if 'CThing' in c: base.append('FABLE_RETAIL_CTHINGBASEDEF')
    inc=['#include "fable_string.h"']+(['#include "stlport/fable_containers.h"'] if 'vector' in h else [])+(['#include "stlport/fable_map.h"'] if 'std::map' in h else [])+[f'#include "engine/{c}.h"']
    x=X.get(r,[]); no=[z[4:] for z in x if z[:4]=='NOT:']; sw=[z for z in sw if z not in no]; base=[z for z in base if z not in no]; x=[z for z in x if z[:4] not in ('NOT:','PRE:')]; body=next((z[4:] for z in x if z.startswith('BODY')),f'::{c}()'); inc[-1:-1]=['#include "engine/%s.h"'%z[4:] for z in x if z.startswith('INC:')]; x=[z for z in x if z[:4] not in ('BODY','INC:')]
    open(O+r+'.cpp','w').write('\n'.join(com)+'\n'+''.join(f'#define {s}\n' for s in dict.fromkeys(base+x+sw))+'\n'.join(inc)+('\n\n' if r in ('00670f70','00f29d00') else '\n#pragma optimize("s", on)\n\n')+f'{c}{body}'+('\n' if body.rstrip().endswith('}') else '\n{\n}\n'))
