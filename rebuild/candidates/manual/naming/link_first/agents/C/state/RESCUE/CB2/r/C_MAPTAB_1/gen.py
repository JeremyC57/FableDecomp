import re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; K='C_MAPTAB_1'; R=S+'lanes/CB2/r/%s/'%K; W=S+'wt_cb2_h/'
SELF={q[0]:q[1] for q in (l.split('\t') for l in open(W+'rebuild/oracles/self_symbols.tsv')) if len(q)>1}
def head(a):
    f=[l for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled/%s/%s'%(a[:2],a[2:4])],capture_output=True,text=True).stdout.split() if l.endswith(a+'.cpp')][0]
    return f,open(W+f).read()
def cm(a,drop=()):
    o=[]
    for l in head(a)[1].splitlines():
        if not l.startswith('//'): break
        o.append(l)
    t='\n'.join(o)
    for d in drop: t=re.sub(d,'',t)
    return re.sub(r'\n+','\n',t).strip('\n')+'\n'
w=lambda a,t: open(R+'e/%s.cpp'%a,'w').write(t)
D='#define FABLE_RETAIL_%s\n'
B=''.join(D%x for x in 'BASE_OBJECT CSCRIPTEDMAPBRUSH CSCRIPTEDMAPBRUSH_CELLS CSCRIPTEDMAPBRUSH_THINGSETS CSCRIPTEDMAPBRUSH_THINGSTOMOVE CSCRIPTEDMAPBRUSH_CTORS'.split())
I='#include "stlport/fable_map.h"\n#include "stlport/fable_containers.h"\n#include "engine/CScriptedMapBrush.h"\n\n'
w('0082e600',cm('0082e600')+B+D%'C2DBOXI_GETWIDTH'+D%'C2DBOXI_GETHEIGHT'+D%'C2DBOXI'+D%'C2DBOXI_COPY'+D%'STLP_VECTOR_N_OUTOFLINE'+I+'''CScriptedMapBrush::CScriptedMapBrush(const CScriptedMapBrushInit& init)
    : Cells(init.GameArea.GetWidth() * init.GameArea.GetHeight()), GameArea(init.GameArea), BrushName(init.Name),
      CreationTimeSeconds(init.CreationTimeSeconds), CreationPattern(init.CreationPattern)
{
}
''')
w('0082e6e0',cm('0082e6e0')+B+I+'''CScriptedMapBrush::CScriptedMapBrush()
{
}
''')
w('00827040',cm('00827040')+B+D%'C2DBOXI'+D%'C2DBOXI_COPY'+D%'STLP_VECTOR_COPY_DECL_ONLY'+D%'STLP_SET_COPY'+D%'STLP_MAP_COPY_OUTOFLINE'+I+'''namespace {
void CopyOne(void* place, const CScriptedMapBrush& other) { new (place) CScriptedMapBrush(other); }   // Fidelity: scaffolding, not retail; the use that makes the compiler write the copy constructor
}
''')
w('0082e780',cm('0082e780')+B+I+'''CScriptedMapBrush::~CScriptedMapBrush()
{
}
''')

# CMap
M=''.join(D%x for x in 'MAP_CACHED_VOLUMES_PASS26 CMAP_CLASS CMAP_THEMEPALETTE CIDRAWMAP CIDRAWMAP_DRAW CIDRAWMAP_INLINE_DTOR CGAMEMAP CHEIGHTMAPCELL CHEIGHTMAP_GETCELL C2DBOXI CCHARSTRING CCOUNTEDPOINTER SCOPED_PTR SCOPED_PTR_RESET CWORLDMAP CWORLD STLP_LIST STLP_DESTROY_AUX_FASTCALL'.split())+''.join(D%x for x in 'BASE_OBJECT CSCRIPTEDMAPBRUSH CSCRIPTEDMAPBRUSH_CELLS CSCRIPTEDMAPBRUSH_THINGSETS CSCRIPTEDMAPBRUSH_THINGSTOMOVE'.split())
MI='''#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMap.h"

'''
w('00820e20','// CMap::~CMap()\n// Leaf: ??1CMap@@UAE@XZ\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820E20, 346 bytes.\n'+M+D%'CWORLDMAP_DEREGISTERSCRIPTEDMAPBRUSH'+MI+'''CMap::~CMap()
{
    CWorldMap& world_map = World.GetWorldMap();
    for (std::list<CScriptedMapBrush>::iterator it = ScriptedMapBrushes.begin(); it != ScriptedMapBrushes.end(); ++it)
        world_map.DeregisterScriptedMapBrush(*it);
    ScriptedMapBrushes.clear();
}
''')
C='''    WorldSizeX = %s;
    WorldSizeY = %s;
'''
w('00820cc0',cm('00820cc0')+M+D%'STLP_LIST_CLEAR_OUTOFLINE'+MI+'''void CMap::Clear()
{
    HeightMap->Clear();
    NoChangedHeightAreas = 0;
    NoChangedGameAreas = 0;
    SeaLevel = 0.0f;
}

CMap::CMap(const CGameDefinitionManager& definition_manager, CWorld& world, unsigned long* world_seed, const C2DCoordI& world_pos, const CMapInit& init)
    : DefinitionManager(definition_manager), World(world), WorldSeed(world_seed)
{
    WorldSizeX = init.WorldSizeX;
    WorldSizeY = init.WorldSizeY;
    InitialisePassabilityFromThemes = false;
    GameMapSizeX = (long)(WorldSizeX * 0.25f);
    GameMapSizeY = (long)(WorldSizeY * 0.25f);
    HeightMapSizeX = GameMapSizeX * 4;
    HeightMapSizeY = GameMapSizeY * 4;
    ScriptedMapBrushes.clear();
    ScriptedMapBrushUpdateAreas.clear();
    WorldPos = world_pos;
    InitHeightMap();
    InitGameMap();
    InitThemePalette();
    Clear();
    MapUID = 0;
    ThingUIDCount = 1;
}
''')
w('008224e0',cm('008224e0')+M+D%'STLP_LIST_CLEAR_OUTOFLINE'+MI+'''CMap::CMap(const CGameDefinitionManager& definition_manager, CWorld& world, unsigned long* world_seed, long world_map_number, const C2DBoxI& area, CAFile& file, CASuspendableProcess* psuspendable_process)
    : DefinitionManager(definition_manager), World(world), WorldSeed(world_seed)
{
    InitialisePassabilityFromThemes = false;
    MapUID = 0;
    ThingUIDCount = 1;
    WorldSizeX = area.BRX - area.TLX;
    WorldSizeY = area.BRY - area.TLY;
    GameMapSizeX = (long)(WorldSizeX * 0.25f);
    GameMapSizeY = (long)(WorldSizeY * 0.25f);
    HeightMapSizeX = GameMapSizeX * 4;
    HeightMapSizeY = GameMapSizeY * 4;
    ScriptedMapBrushes.clear();
    ScriptedMapBrushUpdateAreas.clear();
    WorldPos = C2DCoordI(area.TLX, area.TLY);
    InitHeightMap();
    InitGameMap();
    InitThemePalette();
    LoadFromFile(file, psuspendable_process);
}
''')
w('00827870','// CMap::DrawGetSeaLevel(float scale) const -- slot 8 of the class table 0x0127252C\n// Leaf: ?DrawGetSeaLevel@CMap@@UBEMM@Z\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x00827870, 9 bytes: fld [ecx+0x1D08]; ret 4.\n'+M+MI+'''float CMap::DrawGetSeaLevel(float scale) const
{
    return SeaLevel;
}
''')

# thin rows
P={'820cc0':'','x':''}
def thin(a,p,leaf,title,why):
    f=head(p)[0].split('compiled/')[1]
    w(a,'// %s\n// Leaf: %s\n// %s\n#include "../src/compiled/%s"\n'%(title,leaf,why,f))
thin('0081e7e0','00820cc0','?Clear@CMap@@IAEXXZ','CMap::Clear() -- Retail: Fable.exe (TLC, VC7.1) function @ 0x0081E7E0, 36 bytes.','The constructor 0x00820CC0 expands it, so both stand in one source file; Ego_r.pdb has it protected.')
thin('0081e250','00820e20','??_GCIDrawMap@@UAEPAXI@Z','CIDrawMap::`scalar deleting destructor\'(unsigned int), slot 0 of the class table 0x01272494 -- Retail: Fable.exe (TLC, VC7.1) function @ 0x0081E250, 31 bytes.','The compiler writes it beside the class table, which ~CMap 0x00820E20 stores.')
thin('008278b0','008224e0','??_GCMap@@UAEPAXI@Z','CMap::`scalar deleting destructor\'(unsigned int), slot 0 of the class table 0x0127252C -- Retail: Fable.exe (TLC, VC7.1) function @ 0x008278B0.','The compiler writes it beside the class table, which the constructor 0x008224E0 stores.')
thin('00827880','008224e0','??_ECMap@@W3AEPAXI@Z','CMap::`vector deleting destructor\'(unsigned int) `adjustor{4}\', slot 0 of the class table 0x01272524 -- Retail: Fable.exe (TLC, VC7.1) function @ 0x00827880, 8 bytes.','The compiler writes it beside the class table, which the constructor 0x008224E0 stores; it jumps to 0x008278B0.')
thin('008270c0','0082e780','??_GCScriptedMapBrush@@UAEPAXI@Z','CScriptedMapBrush::`scalar deleting destructor\'(unsigned int), slot 0 of the class table 0x01272518 -- Retail: Fable.exe (TLC, VC7.1) function @ 0x008270C0.','The compiler writes it beside the class table, which the destructor 0x0082E780 stores.')
H=[('0081e7e0','?Clear@CMap@@IAEXXZ'),('00820e20','??1CMap@@UAE@XZ'),('00827870','?DrawGetSeaLevel@CMap@@UBEMM@Z'),('008270c0','??_GCScriptedMapBrush@@UAEPAXI@Z'),('008278b0','??_GCMap@@UAEPAXI@Z')]
open(R+'HAND0.tsv','w').write(''.join('%s\t%s\t%s\t%s\n'%(a,SELF.get(a,'?CMap_DrawGetSeaLevel@@YIMPAVCMap@@HH@Z'),n,a) for a,n in H))
open(R+'new_names.tsv','w').write(''.join('%s\t%s\n'%x for x in H))
