"""dt3fix.py: second forms of failed constructor rows of in/C_DEFTAB_3 + header switches (run from wt_coord)"""
import re,os
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_DEFTAB_3/'; H='rebuild/include/engine/'; os.makedirs(I+'hdr',exist_ok=True)
def src(a,sw=(),init=None,drop=()):
    f=I+f'src/{a}.cpp'; t=open(f).read()
    for x in sw:
        if f'#define FABLE_RETAIL_{x}\n' not in t: t=t.replace('#define FABLE_RETAIL_DEF_CLASS_BASE\n',f'#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_{x}\n',1)
    if init:
        t=re.sub(r'(\n\w+::\w+\(\))\n(?:    [:,][^\n]*\n)*\{',lambda m:m[1]+'\n'+(('    '+init+'\n') if init.strip() else '')+'{',t,1)
    open(f,'w').write(t); print(a,t[t.index('#define'):].replace('#define FABLE_RETAIL_','')[-420:])
src('004d3f83',['CDEFINDEX_INLINE_DEFAULT_CTOR'])
src('0044c213',['CDEFINDEX_INLINE_DEFAULT_CTOR','CSMASHABLEDEF_MEMBER_TYPES'],init=' ')
src('0044c253',['CCHARSTRING','CDEFSTRINGTABLE','CACTIONUSEDEF_MEMBER_TYPES'],init=' ')
src('0045647d',['CSOUNDMAP','CENTITYSOUNDDEF_PASS22_SOUNDMAP','CVECTORMAP_CTOR'])
src('0044c108',['CCHARSTRING','CDEFSTRINGTABLE','CENGINEGRAPHIC_CTOR','CTCQUESTCOMPLETIONUI_DESCRIPTION'])
src('004546af',['HERO_HIDDEN_MATERIALS','HERO_MODIFIER_GRAPHICS_PASS29'])
src('0046a130',['CENGINEGRAPHIC_CTOR','CANIMATIONSET_ANIMS','CANIMATIONSET_TRANSFERBINARYIN','CANIMATIONSET_CTOR_DECL','CANIMATIONENTRY_DTOR_DECL'])
src('0044c1dc',['CCARRYSLOTDEF_SUBDEF_BASE']); src('0044c3aa',['CTATTOODEF_SUBDEF_BASE'])
for a in ('004e0860','004e0900','004e00bc'): src(a,['STLP_TREE_CTOR_DTOR_OUTOFLINE','STLP_MAP_CTOR_NOINLINE'])
g=I+'src/004546af.cpp'; q=open(g).read()
if 'end of the unit' not in q: open(g,'w').write(q+'// Shape: the setting at the end of the unit counts for the members of ~vector<CCharString> 0x00414EA0, which Fable.exe has compiled for speed.\n#pragma optimize("", on)\n')
for a in ('0046a130','004ea1f0'):
    g=I+f'src/{a}.cpp'; q=open(g).read()
    if 'CAnimationEntry.h' not in q: open(g,'w').write(q.replace('#include "fable_string.h"\n','#include "fable_string.h"\n#include "engine/CAnimationEntry.h"\n'))
src('004e1049',['CTAVERNGAMEDEF_PRIZESCORES_VECTOR']); src('004ea1f0',['CANIMATIONSET_ANIMS','CANIMATIONSET_TRANSFERBINARYIN','CANIMATIONSET_CTOR_DECL','CANIMATIONENTRY_DTOR_DECL'])
def end(a,line):
    g=I+f'src/{a}.cpp'; q=open(g).read()
    if '#pragma optimize("", on)' not in q: open(g,'w').write(q+line+'\n#pragma optimize("", on)\n')
def destroy(a,c,dt,gd):
    g=I+f'src/{a}.cpp'; q=open(g).read()
    if 'DestroyOne' in q: return
    q=q.replace('// Shape:',f'// Inline-budget: #pragma inline_depth(0) round the scaffold DestroyOne only, set back directly after it -- the call of the implicit destructor in it stays a call and VC7.1 emits 0x{dt}, which retail has out of line; this constructor is compiled before it.\n// Shape:',1)
    open(g,'w').write(q+f'''
namespace {{
// Fidelity: scaffolding, not retail: an explicit call makes VC7.1 emit the implicit destructor 0x{dt}, which ??_G 0x{gd} then calls as in retail. Never called.
#pragma inline_depth(0)
void DestroyOne({c}& def)
{{
    def.{c}::~{c}();
}}
#pragma inline_depth()
}}
''')
destroy('004e1049','CTavernGameDef','004E108C','004E2D54'); end('004e1049','// Shape: the setting at the end of the unit counts for the members of ~vector<CPrizeScoreDef> 0x004DF9CC, which Fable.exe has compiled for speed.')
end('004ea1f0','// Shape: the setting at the end of the unit counts for the members of the vector destructor 0x00461F3B, which Fable.exe has compiled for speed.')
src('00454b5f',['CENGINEGRAPHIC_CTOR','CTHINGBASEDEF','CTHINGBASEDEF_COMPONENTS','CTHINGBASEDEF_CTOR_DECL']); src('0045604d',['CDEFINDEX_INLINE_DEFAULT_CTOR']); src('004eb9e8',['STLP_TREE_CTOR_DTOR_OUTOFLINE','STLP_MAP_CTOR_NOINLINE'])
src('004e2612',['STLP_TREE_CTOR_DTOR_OUTOFLINE','STLP_MAP_CTOR_NOINLINE','CWEAPONDEF_FLOURISHPARTICLES','CWEAPONDEF_WEAPONTRAILS','CWEAPONTRAILGRAPHICSET_CLASS','CWEAPONTRAILGRAPHICSET_CTOR','WEAPON_ARROW_TRAIL_PASS26','CFLOATRANGE_ORIGINAL_CTOR_PASS22','CWEAPONDEF_RELOADSPEEDRANGE'])
g=I+'src/004e2612.cpp'; q=open(g).read()
if 'ParticleSet.h' not in q: open(g,'w').write(q.replace('#include "engine/CWeaponDef.h"','#include "engine/CObjectAugmentationParticleSet.h"\n#include "engine/CFloatRange.h"\n#include "engine/CWeaponDef.h"'))
t=open(H+'CWeaponDef.h').read(); a='    float         ReloadSpeedRange[2];                               // +0xbc CFloatRange {HighValue, LowValue}\n'; assert t.count(a)==1
open(I+'hdr/CWeaponDef.h','w').write(t.replace(a,'''#ifdef FABLE_RETAIL_CWEAPONDEF_RELOADSPEEDRANGE
    // Opt-in (row 0x004E2612): the member with its original type (Ego_r.pdb); engine/CFloatRange.h stands before this header. No layout change.
    CFloatRange   ReloadSpeedRange;                                  // +0xbc
#else
'''+a+'#endif\n')); print('CWeaponDef',re.findall(r'FABLE_STATIC_ASSERT\(.*',t))
for c,old,new,inc,home in (('CSmashableDef','    long          ReplacementObject_Val;                     // +0x28 CDefIndex::Val\n','    CDefIndex     ReplacementObject;                         // +0x28\n','engine/CDefIndex.h','0044C213'),('CActionUseDef','    long          AnimationGroup_TablePos;                   // +0x28 CDefString::TablePos\n','    CDefString    AnimationGroup;                            // +0x28\n','engine/CDefString.h','0044C253')):
    t=open(H+c+'.h').read(); i=t.index(old); sw=f'FABLE_RETAIL_{c.upper()}_MEMBER_TYPES'
    t=t[:i]+f'#ifdef {sw}\n    // Opt-in (row 0x{home}): the member with its original type (Ego_r.pdb), whose inline constructor sets it. No layout change.\n{new}#else\n{old}#endif\n'+t[i+len(old):]
    k=t.index(f'#ifdef FABLE_RETAIL_{c.upper()}_VIRTUAL_MODEL'); t=t[:k]+f'#ifdef {sw}\n#include "fable_string.h"\n#include "{inc}"\n#endif\n'+t[k:]
    m=re.search(r'FABLE_STATIC_ASSERT(_AT\(\d+, |\()offsetof\(\w+, '+old.split()[1][:-1]+r'\) == 0x28\);\n',t); assert m,c
    t=t[:m.start()]+f'#ifndef {sw}\n'+m[0]+'#endif\n'+t[m.end():]
    open(I+f'hdr/{c}.h','w').write(t); print('HDR',c,re.findall(r'FABLE_STATIC_ASSERT\(.*',t))
for c,a,home in (('CCarrySlotDef','class CCarrySlotDef : public CDefClassBase {','0044C1DC'),('CTattooDef','class CTattooDef : public CDefClassBase {','0044C3AA')):
    t=open(H+c+'.h').read(); assert t.count(a)==1; sw='FABLE_RETAIL_%s_SUBDEF_BASE'%c.upper()
    t=t.replace(a,f'''#ifdef {sw}
// Opt-in (row 0x{home}): the base is CSubDefClassBase, as the class records of both PDBs and the call of its constructor 0x0044C0C0 show. No layout change.
#include "engine/CSubDefClassBase.h"
class {c} : public CSubDefClassBase {{
#else
{a}
#endif''')
    open(I+f'hdr/{c}.h','w').write(t); print(c,re.findall(r'FABLE_STATIC_ASSERT\(',t))
t=open(H+'CAnimationSet.h').read(); a='class CAnimationSet {\npublic:\n'; assert t.count(a)==1
t=t.replace(a,a+'''#ifdef FABLE_RETAIL_CANIMATIONSET_CTOR_DECL
    // Opt-in (row 0x0046A130): the default constructor. Declaration only.
    CAnimationSet();                                         // 0x005DD2E0
#endif
'''); open(I+'hdr/CAnimationSet.h','w').write(t); print(re.findall(r'FABLE_STATIC_ASSERT\(.*',t))
