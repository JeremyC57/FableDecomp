B='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n'
def al(a,c,vt,n,ctor,dtor,gg,defs,pre,h,note=''):
    vol={'4d':'4d','4e':'4e'}[a[2:4]]
    names='Ego_r.pdb and FableWin.pdb'
    open(f'src/{a}.cpp','w').write(f'''// {c}::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@{c}@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x{ctor.upper()}.
// Names: {names}. Class table: 0x{vt} (RTTI .?AV{c}@@).
// {note or f'Constructor, destructor 0x{dtor.upper()} and deleting destructor 0x{gg.upper()} are the compiler own functions; their rows are this source.'}
'''.replace('compiler own functions',"compiler's own")+B+defs+pre+'#pragma optimize("s", on)\n'+h+f'''
CDefClassBase* FABLE_FASTCALL {c}::Alloc()
{{
    return new {c};
}}
''')
F='#include "fable_string.h"\n#include "engine/CSubDefClassBase.h"\n'; C='#include "stlport/fable_containers.h"\n'
al('004e0d4c','CBossDef','0124185C',0,'004de8c2','004e0d7e','004e0d62','',F+C,'#include "engine/CBossDef.h"\n')
al('004e26bc','CShopDef','01241F9C',0,'004e06c3','004e26f1','004e26d5','#define FABLE_RETAIL_CSHOPDEF_IMPLICIT_MEMBERS\n#define FABLE_RETAIL_CSHOPITEMDEF\n#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE\n#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL\n#define FABLE_RETAIL_STLP_MAP\n',F+'#include "engine/CShopItemDef.h"\n#include "stlport/fable_map.h"\n','#include "engine/CShopDef.h"\n')
al('004e31fa','CMultiStaticMeshDef','0124265C',0,'004e1516','x','004e3210','#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE\n#define FABLE_RETAIL_CMULTISTATICMESHENTRYDEF\n',F+C+'#include "engine/CMultiStaticMeshEntryDef.h"\n','#include "engine/CMultiStaticMeshDef.h"\n','Constructor and deleting destructor 0x004E3210 (with the destructor expanded) are the compiler\'s own; their rows are this source.')
al('004e32e3','CSoundAtmospheresDef','012427A4',0,'004e1748','x','004e32f9','#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE\n',F+C,'#include "engine/CSoundAtmospheresDef.h"\n','Constructor and deleting destructor 0x004E32F9 (with the destructor expanded) are the compiler\'s own; their rows are this source.')
al('004e213b','CVillageDef','01241DDC',0,'004dff04','004e2170','004e2154','#define FABLE_RETAIL_BASE_OBJECT\n#define FABLE_RETAIL_CVILLAGEDEF_IMPLICIT_MEMBERS\n',F+'#include "engine/CDefString.h"\n#include "engine/CVillageTaskBase.h"\n'+C,'#include "engine/CVillageDef.h"\n')
al('004e4219','CHeroMorphDef','01242BCC',0,'004e373b','004e424b','004e422f','''#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_CHEROMORPHDEF_ALLOC
''','#include "engine/CThing.h"\n#include "engine/CSubDefClassBase.h"\n','#include "engine/CTCHeroMorph.h"\n#pragma optimize("s", on)\n')
al('004ec526','CObjectAugmentationsDef','01243974',0,'004ebba3','004ecafd','004ecae1','#define FABLE_RETAIL_AUGMENTATION_PARTICLES\n#define FABLE_RETAIL_COBJECTAUGMENTATIONSDEF_IMPLICIT_MEMBERS\n#define FABLE_RETAIL_STLP_MAP\n',F+'#include "stlport/fable_map.h"\n','#include "engine/CObjectAugmentationsDef.h"\n')
al('004d92b0','CCarriedReadableDef','0123DB94',0,'004d5eca','x','004d92c6','#define FABLE_RETAIL_CCARRIEDREADABLEDEF_VIRTUAL_MODEL\n#define FABLE_RETAIL_CCARRIEDREADABLEDEF_TYPED\n',F+'#include "engine/CDefString.h"\n','#include "engine/CCarriedReadableDef.h"\n','Constructor and deleting destructor 0x004D92C6 (with the destructor expanded) are the compiler\'s own; their rows are this source.')
al('004d982f','CFireheartMinigameDef','0123E584',0,'004d6638','004d9861','004d9845','#define FABLE_RETAIL_CFIREHEARTMINIGAMEDEF_VIRTUAL_MODEL\n#define FABLE_RETAIL_CFIREHEARTMINIGAMEDEF_TYPED\n',F,'#include "engine/CFireheartMinigameDef.h"\n')
al('004d89b4','CInterestingToVillagersDef','0123C6D4',0,'004d4fcf','x','004d89ca','#define FABLE_RETAIL_FIND_INTERESTING\n#define FABLE_RETAIL_CINTERESTINGTOVILLAGERSDEF_IMPLICIT_MEMBERS\n',F,'#include "engine/CInterestingToVillagersDef.h"\n','The deleting destructor 0x004D89CA (with the destructor expanded) is the compiler\'s own; its row is this source.')
