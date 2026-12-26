import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('0082ba00','0082be60','006448a4','0066cc40','0066c630','00829d90','0065c36e','00865ac0','004db3db','005b5be6')
H='rebuild/include/engine/CRegionMinimap.h'
subprocess.run('git show HEAD:%s > %s'%(H,H),shell=True,check=True)
D='''#ifdef FABLE_RETAIL_CREGIONMINIMAP_SETEXTENTS_DECL
    // Opt-in (ED4, rows 0x0066C630 and 0x0066CC40): Ego_r.pdb / FableWin.pdb member functions; declarations only.
    void SetRegionMapExtents(const class CMap& map);                                                    // 0x0066C630
    void InitialiseRegionMinimapSize(const class CWorldMap& world_map, const class CRegion& region);    // 0x0066CC40
#endif
'''
edf(H,'struct CRegionMinimap {\n','struct CRegionMinimap {\n'+D)
I='#define FABLE_RETAIL_CREGIONMINIMAP_SETEXTENTS_DECL\n#include "engine/CRegionMinimap.h"'
t,n=rd(path('0066c630')); i=t.index('struct CRegionMinimap_SetRegionMapExtents'); j=t.index('void CRegionMinimap_SetRegionMapExtents::'); t=t[:i]+t[j:].replace('CRegionMinimap_SetRegionMapExtents::','CRegionMinimap::')
t=t.replace('#include "engine/CRegionMinimap.h"',I).replace('// The method is attached through a derived shell because the generated header is a plain layout struct.\n','').replace('// Leaf: SetRegionMapExtents\n','// Leaf: ?SetRegionMapExtents@CRegionMinimap@@QAEXABVCMap@@@Z\n'); wr(path('0066c630'),t,n)
wr(path('0066cc40'),'''// CRegionMinimap::InitialiseRegionMinimapSize(const CWorldMap& world_map, const CRegion& region) -- grow the region map box by every loaded map of the region
// Leaf: ?InitialiseRegionMinimapSize@CRegionMinimap@@QAEXABVCWorldMap@@ABVCRegion@@@Z
// Retail: Fable.exe @ 0x0066CC40. The name is the PDBs'; was CRegionMinimap_Methods::InitialiseRegionMinimapSize(CWorldMap*, CRegion*).
// Callees: vector<long> copy constructor 0x00514160 (a copy of CRegion::Maps, the first member of CRegion), CWorldMap virtual slots 10 (+0x28)
//   IsMapLoaded and 19 (+0x4C) PeekMap (engine/CWorldMap.h), CRegionMinimap::SetRegionMapExtents 0x0066C630, free 0x00BFEA14 (~vector).
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#include "stlport/fable_containers.h"
#include "engine/CRegion.h"
#define FABLE_RETAIL_CREGIONMINIMAP_SETEXTENTS_DECL
#include "engine/CRegionMinimap.h"  // retyped onto the PDB layout; byte parity re-verified
class CMap;

class CWorldMap { public:                      // the two virtual slots used here, at +0x28 and +0x4C
    virtual void  s0();  virtual void s1();  virtual void s2();  virtual void s3();
    virtual void  s4();  virtual void s5();  virtual void s6();  virtual void s7();
    virtual void  s8();  virtual void s9();
    virtual bool  IsMapLoaded(long map_id) const;      // slot 10  (+0x28)
    virtual void  s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void  s15(); virtual void s16(); virtual void s17(); virtual void s18();
    virtual const CMap& PeekMap(long map_id) const;    // slot 19  (+0x4C)
};

void CRegionMinimap::InitialiseRegionMinimapSize(const CWorldMap& world_map, const CRegion& region)
{
    std::vector<long> maps(region.GetMaps());
    long count = maps.size();
    for (long i = 0; i < count; ++i) {
        long map_id = maps[i];
        if (world_map.IsMapLoaded(map_id))
            SetRegionMapExtents(world_map.PeekMap(map_id));
    }
}
''','\n')
ed('00829d90',('    void InitialiseRegionMinimapSize(CWorldMap* map, const CWorldRegion* region);   // 0x0066CC40','    void InitialiseRegionMinimapSize(const CWorldMap& map, const class CRegion& region);   // 0x0066CC40'),('InitialiseRegionMinimapSize(worldMap, region);','InitialiseRegionMinimapSize(*worldMap, *reinterpret_cast<const CRegion*>(region));'))
G='''#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF_DECL
#include "engine/CPlayerGui.h"                   // CPlayerGui::PeekGuiDef 0x00438570
'''
t,n=rd(path('0082ba00')); t=re.sub(r'CPlayerGuiDef\* __fastcall PeekGuiDef\(\); .*\n',lambda m:G,t); t=t.replace('CPlayerGuiDef* def = PeekGuiDef();','CPlayerGuiDef* def = const_cast<CPlayerGuiDef*>(&CPlayerGui::PeekGuiDef());').replace('InitialiseRegionMinimapSize(CWorldMap* map, CRegion* region); ','InitialiseRegionMinimapSize(const CWorldMap& map, const CRegion& region); ').replace('InitialiseRegionMinimapSize(map, const_cast<CRegion*>(&region));','InitialiseRegionMinimapSize(*map, region);'); wr(path('0082ba00'),t,n)
t,n=rd(path('0082be60')); t=re.sub(r'CPlayerGuiDef\* __fastcall PeekGuiDef\(\); .*\n',lambda m:G,t); t=t.replace('CPlayerGuiDef* def = PeekGuiDef();','CPlayerGuiDef* def = const_cast<CPlayerGuiDef*>(&CPlayerGui::PeekGuiDef());'); wr(path('0082be60'),t,n)
t,n=rd(path('006448a4')); t=re.sub(r'PlayerGuiDefNative\* __fastcall PeekGuiDef\(\); .*\n','',t); t=t.replace('def=PeekGuiDef();','def=(PlayerGuiDefNative*)&CPlayerGui::PeekGuiDef();').replace('#include "engine/CPlayerGui.h"\n','class CPlayerGuiDef;\n'+G,1); wr(path('006448a4'),t,n)
ed('00865ac0',('const CCombatTypeDef* GetCombatTypeDef() const;','const CCombatTypeDef& GetCombatTypeDef() const;'),('GetCombatTypeDef()->','GetCombatTypeDef().'))
t,n=rd(path('0065c36e')); t=re.sub(r'bool __fastcall IS_THING_ALIVE\(const CBaseIntelligentPointer& thing\); .*\n','',t); t=re.sub(r'(template <class T> bool __fastcall IS_THING_ALIVE\(const T& thing\); ).*',r'class CThingAICreature;\n\1    // 0x004AB8F0 (T = CIntelligentPointer<CThingAICreature>), 0x0065F8CA (T = CIntelligentPointer<CThingBuilding>)',t)
t=t.replace('SListNode<CBaseIntelligentPointer>','SListNode<CIntelligentPointer<CThingAICreature> >').replace('CBaseIntelligentPointer& person','CIntelligentPointer<CThingAICreature>& person'); wr(path('0065c36e'),t,n)
cut('004db3db','struct CIntelligentPointer_CThing {','class CTCDiceGame','#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE   // 0x004A96F0\n#include "engine/CIntelligentPointer.h"\n\n')
ed('004db3db',('CIntelligentPointer_CThing CurrentPlayer; ','CIntelligentPointer<CThing> CurrentPlayer;'))
fresh('007a9fe0')
cut('007a9fe0','struct CEnvironmentSpellEffects {','class CEnvironment {','#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL\n#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_SCRIPTFORWARDS   // RadialBlurSetCenterWorldPos 0x006B8310\n#define FABLE_RETAIL_BATTLECHARGE_RADIAL_FLOAT_PASS27                     // RadialBlurFadeTo 0x006B8730\n#include "engine/CEnvironmentSpellEffectInterpolator.h"\n')
ed('007a9fe0',('CEnvironmentSpellEffects*','CEnvironmentSpellEffectInterpolator*'),('RadialBlurFadeTo(PDef->BlurStrength, 2,','RadialBlurFadeTo(PDef->BlurStrength, (NScreenEffect::ScreenEffectPriority)2,'))
