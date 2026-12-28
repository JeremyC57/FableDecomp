import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MAPBRUSH_1/'; E=R+'e/'
def ed(f,*P):
    t=open(f,encoding='latin-1').read()
    for a,b in P:
        n=len(re.findall(a,t))
        if not n: print('NONE',f[-14:],a); continue
        t=re.sub(a,b,t)
    open(f,'w',encoding='latin-1').write(t)
ed(E+'0081e9c0.cpp',('the brush_no-th','the no-th'),(r'\bbrush_no\b','no'),(r'long i = 0','long c1 = 0'),(r'\+\+i\)','++c1)'),(r'if \(i ==','if (c1 =='))
B=[(r'\bamount_3\b','interpolate_3'),(r'\bamount_4\b','interpolate_4'),(r'\bamount\b','interpolate'),(r'\binverse_radius\b','oo_max_distance'),(r'\bweight\b','new_interpolate'),(r'\bfalloff\b','point_interpolate'),
 (r'float height = ','float new_height = '),(r', height\);',', new_height);'),
 (r'    const C2DBoxI& area = brush.GetGameArea\(\);\n    C2DBoxI box = area;\n','    C2DBoxI area = brush.GetGameArea();\n'),(r'\bbox\b','area'),(r'\bworld_area\b','global_space_area'),
 (r'\bblend\b','c1'),(r'\blayer\b','c1')]
t=open(E+'008203a0.cpp',encoding='latin-1').read(); i=t.index('void CMap::ApplyScriptedMapBrushUpdate('); j=t.index('void CMap::SetEngineThemeAtInc',i)
h=t[:i].replace('Update(float amount','Update(float interpolate').replace('while amount is','while interpolate is'); b=t[i:j]
for a,c in B:
    if not re.search(a,b): print('none',a)
    b=re.sub(a,c,b)
t=h+b+'''void CMap::SetEngineThemeAtIncludingExtraCells(long x, long y, unsigned long theme_def_index, unsigned long index)   // 0x0081EF30, a row of its own on this file
{
    if (theme_def_index > 0) {
        unsigned long theme_palette_index = AddThemeDefIndexToPalette(theme_def_index);
        HeightMap->GetCell(C2DCoordI(x, y)).EngineThemePaletteIndex[index] = (unsigned char)theme_palette_index;
    } else
        HeightMap->GetCell(C2DCoordI(x, y)).EngineThemePaletteIndex[index] = 0;
}
'''
open(E+'008203a0.cpp','w',encoding='latin-1').write(t); print(b)
ed(E+'0081ef30.cpp',('unsigned long theme, unsigned long layer\\)','unsigned long theme_def_index, unsigned long index)'))
ed(E+'00820b80.cpp',(r'\bover_time\b','use_script_time'))
M=''.join('#define '+x+'\n' for x in '''FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26 FABLE_RETAIL_CMAP_CLASS FABLE_RETAIL_CMAP_THEMEPALETTE FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES FABLE_RETAIL_CIDRAWMAP FABLE_RETAIL_CIDRAWMAP_DRAW FABLE_RETAIL_CHEIGHTMAPCELL FABLE_RETAIL_CHEIGHTMAP_GETCELL FABLE_RETAIL_C2DBOXI FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CCOUNTEDPOINTER FABLE_RETAIL_SCOPED_PTR FABLE_RETAIL_CWORLDMAP'''.split())
open(E+'00820c90.cpp','w').write('''// CMap::ApplyAllScriptedMapBrushes() -- queue every scripted map brush of the list, each over its own creation time
// Leaf: ?ApplyAllScriptedMapBrushes@CMap@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820C90, 44 bytes, no direct caller. Callees: CScriptedMapBrush::GetName 0x0082E250, CMap::ApplyScriptedMapBrush 0x00820B80.
// Name: Ego_r.pdb and FableWin.pdb (map.cpp 159-164): the same walk with GetName and ApplyScriptedMapBrush(name, true). Was landed as CMapBrushApplier_00820c90::ApplyAll.
'''+M+'''#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMap.h"

void CMap::ApplyAllScriptedMapBrushes()
{
    for (std::list<CScriptedMapBrush>::iterator it = ScriptedMapBrushes.begin(); it != ScriptedMapBrushes.end(); ++it)
        ApplyScriptedMapBrush(it->GetName(), true);
}
''')
open(E+'004fe510.cpp','w').write('''// CWorldMap::ApplyScriptedMapBrush(const CCharString& name, bool use_script_time) -- look up the map that holds the scripted map brush of this name and have that map apply it
// Leaf: ?ApplyScriptedMapBrush@CWorldMap@@QAEXABVCCharString@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FE510, 54 bytes. Callees: std::map<CCharString, long>::find, the const one, 0x0042B467; CMap::ApplyScriptedMapBrush 0x00820B80.
// Name: Ego_r.pdb and FableWin.pdb (world_map.cpp 1662-1678). The PDBs have two overloads; the one for a CScriptedMapBrush stands directly behind, 0x004FE550.
//   Was landed as CMapBrushOwner004fe510::ApplyScriptedMapBrushByName.
'''+M+'''#define FABLE_RETAIL_CWORLDMAP_APPLYSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMapInfo.h"
#include "engine/CMap.h"
#include "engine/CWorldMap.h"

void CWorldMap::ApplyScriptedMapBrush(const CCharString& name, bool use_script_time)
{
    const std::map<CCharString, long>& brushes = LoadedScriptedMapBrushes;
    std::map<CCharString, long>::const_iterator scr_it = brushes.find(name);
    if (scr_it != brushes.end())
        Maps[scr_it->second].PMap->ApplyScriptedMapBrush(name, use_script_time);
}
''')
