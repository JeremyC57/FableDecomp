"""mapcall.py: caller rows of the C_MAPCTOR kits: the stand-in member type becomes std::map<K, V> with the constructor declared out of line"""
import re,glob,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/'; E=W+'rebuild/include/engine/'
INC='#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n#include "stlport/fable_map.h"\n'
en=lambda t:(f'#include "engine/{t}.h"\n' if os.path.exists(E+t+'.h') else f'enum {t};\n')
def mp(nm,k,v,h): return f'typedef std::map<{k}, {v} > {nm};\ntemplate <> std::map<{k}, {v} >::map();   // 0x{h.upper()}\n'
UI='namespace NUISystem { class CComponent; class CList; }\n'; C='NUISystem::CComponent*'
# row: kit, [(regex of the stand-in definition, new text)], extra subs
def HA(c,m,v,a,h):
    f={'float':'0x0191ADE2','long':'0x0191ADFB'}[v]
    return f'''// {c}::{c}() -- the compiler's own default constructor: it only constructs the map {m} at +0x0
// Leaf: ??0{c}@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 12 bytes, thiscall (`push esi ; mov esi,ecx ; call map ; mov eax,esi ; pop esi ; ret`).
// Identity: Ego_r.pdb gives the class one member, map<EHeroTrainableStatType, {v}> {m}; the callee 0x{h.upper()} is that map's constructor. FableWin.pdb
//   has ??0CHeroAbilityStatWeight 0x0191ADE2 and ??0CHeroAbilityStatPackage 0x0191ADFB one after the other, as Fable.exe has 0x0045368C and 0x00453698.
//   The class records of Ego_r.pdb and FableWin.pdb both mark this constructor as compiler-generated, so it is a pick-any function.
// Nothing calls it in Fable.exe: the constructors that need it, CHeroCombatDef 0x00458AA7 and (Package) CMeleeCombatAbilityDef 0x00458C19, have it expanded.
// TU: the unit of ??0CHeroCombatDef 0x00458AA7 emits the function; included below with no code of its own (Option S thin row, EXTRA_RULES).
#include "../src/compiled/00/45/CHeroCombatDef_CEngineVSConstantLayoutRepeatedMesh_00458aa7.cpp"
'''
J={
'004e380e':(1,INC,[(r'struct CMember_00430345 \{.*?\n\};\n','class CCharString;\n'+mp('CSoundMap','CCharString','long','00430345'))],[(r'CMember_00430345 m_member; ','CSoundMap Sound;           ')],[(r'm_member\(\)','Sound()')]),
'004e0900':(2,INC,[(r'struct CMember_004df7ff \{.*?\n\};\n',en('EClothingSuitPart')+mp('CSuitPartMap','EClothingSuitPart','long','004df7ff'))],[(r'CMember_004df7ff m_member; ','CSuitPartMap SuitParts;    ')],[(r'm_member\(\)','SuitParts()')]),
'004538cb':(1,INC,[(r'struct CMember_00453429 \{.*?\n\};\n',en('ETargetingType')+mp('CTargetingRangeMap','ETargetingType','float','00453429'))],[(r'CMember_00453429 m_member; ','CTargetingRangeMap TargetingRanges;')],[(r'm_member\(\)','TargetingRanges()')]),
'0045a0ee':(1,INC,[(r'struct CMember12_00453309 \{.*?\n\};\n',en('EWorldMapNameGraphic')+mp('CRegionNameGraphicMap','EWorldMapNameGraphic','unsigned long','00453309'))],[(r'CMember12_00453309 m_member3c; ','CRegionNameGraphicMap WorldMapRegionName;')],[(r'm_member3c\(\)','WorldMapRegionName()')]),
'00455cd1':(1,INC,[(r'struct CBlendedEffectsMap \{.*?\n\};\n','class CBlendedParticleEffectSet;\n'+mp('CBlendedEffectsMap','long','CBlendedParticleEffectSet','0045336d'))],[],[]),
'00456f71':(1,INC,[(r'class CAttitudeEnabledMap \{.*?\n\};\n',en('EOpinionAttitudeType')+mp('CAttitudeEnabledMap','EOpinionAttitudeType','bool','004534a6'))],[],[]),
'004e00bc':(2,INC,[(r'struct CPrerequisiteMap \{.*?\n\};\n',en('EQuestCardPrerequisite')+mp('CPrerequisiteMap','EQuestCardPrerequisite','long','004df7d3'))],[],[]),
'004e06c3':(2,INC,[(r'class CAttitudeMultiplierMap \{.*?\n\};\n',en('EOpinionAttitudeType')+mp('CAttitudeMultiplierMap','EOpinionAttitudeType','float','004df92a'))],[],[]),
'004e0c61':(2,INC,[(r'struct CHasteMultiplierMap \{.*?\n\};\n',mp('CHasteMultiplierMap','void*','float','004df9a0'))],[],[]),
'004e1722':(2,INC,[(r'struct CDefMember_004dfac5 .*?\n',en('EQuakeStrength')+mp('CQuakeIntensityMap','EQuakeStrength','float','004dfac5')),(r'struct CDefMember_004dfae3 .*?\n',en('EQuakeLength')+mp('CQuakeDurationMap','EQuakeLength','float','004dfae3'))],[(r'CDefMember_004dfac5    m_28; ','CQuakeIntensityMap     QuakeIntensities;'),(r'CDefMember_004dfae3    m_34; ','CQuakeDurationMap      QuakeDurations;')],[]),
'004eb9e8':(2,INC,[(r'class CDefString;\nclass CComboMultiplierData;\nclass CHeroStatIncreaseData;\n','class CDefString;\n'),(r'struct CMapLongDefString .*?\n',mp('CMapLongDefString','long','CDefString','004df84e')),(r'struct CMapLongComboMultiplierData .*?\n','#include "engine/CComboMultiplierData.h"\n'+mp('CMapLongComboMultiplierData','long','CComboMultiplierData','004eb953')),(r'struct CMapStatIncreasePerHitType .*?\n','#include "engine/CHeroStatIncreaseData.h"\n'+mp('CMapStatIncreasePerHitType','EDamageAttribute','CHeroStatIncreaseData','004eb971'))],[],[]),
'004e7cc3':(2,'',[(r'struct CSuitPartMap \{.*?\n\};\n',en('EClothingSuitPart')+mp('CSuitPartMap','EClothingSuitPart','long','004df7ff'))],[],[]),
'0047df8a':(2,INC,[(r'    CTCInGameMenu\(CThing\* thing\);','    CTCInGameMenu(CThing& thing);'),(r'CTCInGameMenu::CTCInGameMenu\(CThing\* thing\)\n    : CTCBase\(\*thing\)','CTCInGameMenu::CTCInGameMenu(CThing& thing)\n    : CTCBase(thing)'),(r'struct CSignatureMap \{.*?\n\};\n','class CWideString;\n'+mp('CSignatureMap','CWideString','bool','00486055'))],[],[]),
'0059eb0c':(2,'',[(r'    CTCInventoryTrade\(CThing\* thing\);','    CTCInventoryTrade(CThing& thing);'),(r'CTCInventoryTrade::CTCInventoryTrade\(CThing\* thing\)\n    : NInventory::CTCInventoryBase\(\*thing\)','CTCInventoryTrade::CTCInventoryTrade(CThing& thing)\n    : NInventory::CTCInventoryBase(thing)'),(r'namespace std \{ .*?\n\}\n','#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE\n#include "stlport/fable_containers.h"\n'+INC),(r'class CWideString \{ public: void\* m_pData; CWideString\(\); \};.*?\n',''),(r'(?=struct CComponentPairMap )','namespace NUISystem { class CList; }\nclass CWideString { public: void* m_pData; CWideString(); };       // 0x0099AED0\n'),(r'struct CLongLongMap .*?\n',mp('CLongLongMap','long','long','004df86c')),(r'struct CComponentPairMap .*?\n',mp('CComponentPairMap',C,'std::pair<long, long>','005b2706')),(r'struct CComponentListMap .*?\n',mp('CComponentListMap',C,'NUISystem::CList*','005b2724')),(r'struct CComponentMap .*?\n',mp('CComponentMap',C,C,'005b2747')),(r'struct CComponentStringMap .*?\n',mp('CComponentStringMap',C,'std::pair<CWideString, long>','005b2e6c'))],[],[]),
'004e3e2a':(1,INC,[(r'struct CTrapTrigger \{.*?\n\};\n','class CCharString;\n'+mp('CSoundMap','CCharString','long','00430345'))],[(r'CTrapTrigger m_trigger;                 // \+0x28','CSoundMap    Sound;                     // +0x28\n    unsigned char _pad34[0xc];              // +0x34')],[(r'm_trigger\(\)','Sound()')]),
'0045368c':(2,'',[(r'(?s).*\Z',lambda:HA('CHeroAbilityStatWeight','StatWeights','float','0045368c','0045326d'))],[],[]),
'00453698':(2,'',[(r'(?s).*\Z',lambda:HA('CHeroAbilityStatPackage','StatThresholds','long','00453698','0045324f'))],[],[]),
'00458aa7':(2,INC,[(r'class CHeroAbilityStatWeight \{.*?\n\};\n','#define FABLE_RETAIL_CCREATUREDEF_TRANSFER   // CHeroAbilityStatWeight with its map member\n#include "engine/CHeroAbilityStatWeight.h"\n#include "engine/CHeroAbilityStatPackage.h"\ntemplate <> std::map<EHeroTrainableStatType, float>::map();     // 0x0045326D; the default constructors of the two classes are the compiler\'s own, expanded\ntemplate <> std::map<EHeroTrainableStatType, long>::map();      // 0x0045324F\n'),(r'class CHeroAbilityStatPackage \{.*?\n\};\n','')],[],[]),
'005953e2':(2,'',[(r'enum FRONTEND_SCREEN \{ FRONTEND_SCREEN_NONE \};\n','#include "engine/FRONTEND_SCREEN.h"\n'),(r'template <class K, class V> class map \{','template <class T> struct less;\ntemplate <class A, class B> struct pair;\ntemplate <class K, class V, class C = less<K>, class A = allocator<pair<const K, V> > > class map {')],[],[]),
'00458c19':(2,INC,[(r'class CHeroAbilityStatPackage \{.*?\n\};\n','#include "engine/CHeroAbilityStatPackage.h"\ntemplate <> std::map<EHeroTrainableStatType, long>::map();      // 0x0045324F; the default constructor of the package is the compiler\'s own, expanded\n'),(r'ComboMultiplierLowerBound;      // \+0x78','ComboMultiplierLowerBound;      // +0x74'),(r'ComboMultiplierUpperBound;      // \+0x7c','ComboMultiplierUpperBound;      // +0x78')],[],[]),
'00459bb6':(1,INC,[(r'struct CScriptSpriteMap \{.*?\n\};\n',mp('CScriptSpriteMap','CCharString','long','00430345')),(r'struct CGameActionMap \{.*?\n\};\n',en('EGameAction')+mp('CGameActionMap','CCharString','EGameAction','00454aef'))],[],[]),
}
def M(k,v): return f'std::map<{k}, {v}>'
def gen(o,cls,mem,off,a,k,v): return [(f'the embedded CMember_{a} member at +{off}',f'the map {mem} at +{off}'),(f'call CMember_{a}::CMember_{a}',f'call {M(k,v)}::map'),
  (f'the member object at +{off} is constructed out of line\n// @ 0x{a.upper()}. Base and member class names come from unique manifest labels, else from the\n// callee address. One of 16 bodies of this shape.',f'the map {mem} at +{off} (its type in Ego_r.pdb: {M(k,v)}) is\n// constructed out of line @ 0x{a.upper()}. One of 16 bodies of this shape.')]
LF={'00456f71':'??0COpinionPersonalityDef@@QAE@XZ','00458aa7':'??0CHeroCombatDef@@QAE@XZ','0047df8a':'??0CTCInGameMenu@@QAE@AAVCThing@@@Z','004e06c3':'??0CShopDef@@QAE@XZ','004eb9e8':'??0CHeroExperienceDef@@QAE@XZ','0059eb0c':'??0CTCInventoryTrade@@QAE@AAVCThing@@@Z'}
CM={
'0047df8a':[('// CTCInGameMenu::CTCInGameMenu(CThing* thing)','// CTCInGameMenu::CTCInGameMenu(CThing& thing)'),('CTCBase::CTCBase(CThing*)','CTCBase::CTCBase(CThing&)')],
'004538cb':gen(0,'CTargetingDef','TargetingRanges','0x74','00453429','ETargetingType','float'),
'004e380e':gen(0,'CClockDef','Sound','0x28','00430345','CCharString','long'),
'004e0900':gen(0,'CHeroSuitDef','SuitParts','0x28','004df7ff','EClothingSuitPart','long'),
'00456f71':[('@ 0x004534A6 (manifest "CDisplayManager::CopyBackBufferToTexture",\n// propagated), operator','std::map<EOpinionAttitudeType, bool>::map @ 0x004534A6,\n// operator')],
'00458c19':[('the StatsNeeded package constructed (0x0045324F)','the map of the StatsNeeded package constructed (0x0045324F)'),('0x0045324F (the CHeroAbilityStatPackage\n// constructor; its manifest label CDisplayManager::CopyBackBufferToTexture is propagated garbage).','0x0045324F (std::map<EHeroTrainableStatType,\n// long>::map; the default constructor of CHeroAbilityStatPackage around it is the compiler\'s own and expanded here).'),
  ('the combo bounds +0x78/+0x7c.','the combo bounds +0x74/+0x78 (GetSizeofClass 0x00458C46 returns 0x7c; the package is one 12-byte map).'),("the package's out-of-line constructor","the out-of-line constructor of the package's map")],
'00458aa7':[('CHeroAbilityStatWeight ctor0045326D (7),\n// CHeroAbilityStatPackage ctor0045324F.','std::map<EHeroTrainableStatType, float> ctor0045326D (7, the maps of\n// the CHeroAbilityStatWeight members), std::map<EHeroTrainableStatType, long> ctor0045324F (the map of HeavyWeapons).')],
'0045a0ee':[('the 12-byte member at +0x3c (its constructor @ 0x00453309 builds two allocator temporaries)','the map at +0x3c (std::map<EWorldMapNameGraphic, unsigned long>::map @ 0x00453309)'),(' The member constructor label "CDisplayManager::CopyBackBufferToTexture" is propagated too.','')],
'004e3e2a':[('the member at +0x28 built out of line, the index at +0x40 set to -1','the map Sound at +0x28 built out of line, TriggerHelperName at +0x40 set to -1'),('// Callees: the definition base constructor @ 0x0044C0C0 (the common def base behind the\n// propagated "CShoveHaPennyRegionDef" label), the member constructor @ 0x00430345 (a frame-pointer\n// body in the 0x43 module; the manifest\'s "CDisplayManager::CopyBackBufferToTexture" label is\n// propagated and rejected).','// Callees: the definition base constructor @ 0x0044C0C0, std::map<CCharString, long>::map @ 0x00430345.')],
'004e00bc':[('0x004DF7D3 (the Prerequisites map constructor; its label CopyBackBufferToTexture is propagated garbage)','0x004DF7D3 (the Prerequisites map constructor, std::map<EQuestCardPrerequisite, long>::map)')],
'004e06c3':[('@ 0x004DF92A (a VC6 std::map with default comparator/allocator temporaries) twice','@ 0x004DF92A (std::map<EOpinionAttitudeType, float>::map) twice')],
'004e0c61':[('@ 0x004DF9A0 (out of line; manifest "CDisplayManager::CopyBackBufferToTexture"\n// is a propagated name)','@ 0x004DF9A0 (std::map<void*, float>::map, out of line)')],
'004e1722':[('the CShoveHaPennyRegionDef-style base constructor','the CSubDefClassBase constructor'),('(labelled CShoveHaPennyRegionDef::CShoveHaPennyRegionDef, propagated), the member constructors @ 0x004DFAC5 (+0x28) and 0x004DFAE3 (+0x34) (both labelled "CDisplayManager::CopyBackBufferToTexture", propagated)',', the map constructors @ 0x004DFAC5 (QuakeIntensities +0x28, std::map<EQuakeStrength, float>) and 0x004DFAE3 (QuakeDurations +0x34, std::map<EQuakeLength, float>)'),(' (the manifest label names a sibling class)','')],
'004e7cc3':[(' (all three labelled "CopyBackBufferToTexture", propagated)','')],
'0059eb0c':[('// CTCInventoryTrade::CTCInventoryTrade(CThing* thing)','// CTCInventoryTrade::CTCInventoryTrade(CThing& thing)'),('CTCInventoryBase::CTCInventoryBase(CThing*)','CTCInventoryBase::CTCInventoryBase(CThing&)'),('the STLport map default ctors (manifest\n//          "CDisplayManager::CopyBackBufferToTexture" is propagated across the byte twins): CComponent','the STLport map default ctors: CComponent')],
}
if __name__=='__main__':
    for r,(k,inc,defs,mem,ini) in J.items():
        f=glob.glob(W+f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]; t=open(f).read()
        for a,b in defs:
            assert a.startswith('(?s)') or len(re.findall(a,t,re.S))==1,(r,a,len(re.findall(a,t,re.S))); t=re.sub(a,lambda m:b() if callable(b) else b,t,count=1,flags=re.S)
        for a,b in mem+ini: assert len(re.findall(a,t))==1,(r,a); t=re.sub(a,lambda m:b,t)
        if inc:
            i=min(m.start() for m in re.finditer(r'^(?!//|\s*$)',t,re.M)); m=re.search(r'^#(include|pragma|define)|^(?!//)\S',t,re.M); t=t[:m.start()]+inc+t[m.start():]
        for a,b in CM.get(r,()): assert t.count(a)==1,(r,a,t.count(a)); t=t.replace(a,b)
        if r in LF: t=re.sub(r'(?m)^// Leaf: \S+$',lambda m:'// Leaf: '+LF[r],t,count=1)
        open(L+f'in/C_MAPCTOR_{k}/src/{r}.cpp','w').write(t); print(r,'ok')
