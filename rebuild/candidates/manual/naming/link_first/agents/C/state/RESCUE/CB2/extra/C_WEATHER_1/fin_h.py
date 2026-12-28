"""one.py : inc = HEAD's two headers with ONE text for MapHasDataAtPoint, PeekThemeId, PeekThemeBlend, PeekLandscapeHeight, GetMap(x, y) and the two functions of CEngineWorldMap"""
import re
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_WEATHER_1/'; H=S+'wt_cb2_h/rebuild/include/engine/'
m=open(H+'CEngineMap.h',encoding='latin-1').read(); w=open(H+'CEngineWorldMap.h',encoding='latin-1').read()
F='#ifdef FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE\n%sFABLE_FORCEINLINE\n#endif\n'
i=m.index('    bool MapHasDataAtPoint(long x, long y) const\n'); j=m.index('    long PeekThemeId(long x, long y, long layer) const;',i)
m=m[:i]+F%'    '+'''    bool MapHasDataAtPoint(long xp, long yp) const
    {
        if (xp >= MapWidth || yp >= MapHeight || xp < 0 || yp < 0)
            return false;
        if (GameMap)
            return true;
        return false;
    }
'''+m[j:]
def body(ret,name,extra,call,last,none,pre):
    a=', level' if extra else ''
    return pre+'''%s CEngineMap::%s(long xp, long yp%s) const
{
    if (!MapHasDataAtPoint(xp, yp)) {
        CEngineMap* map = NEngineInternal::GPEngineWorldMap->GetMap(WorldPosX + xp, WorldPosY + yp);
        if (map && map->MapHasDataAtPoint(WorldPosX + xp - map->WorldPosX, WorldPosY + yp - map->WorldPosY))
            return map->%s(WorldPosX + xp - map->WorldPosX, WorldPosY + yp - map->WorldPosY%s);
        if (xp < 0)
            xp = 0;
        else if (xp > MapWidth - 1)
            xp = MapWidth - 1;
        if (yp < 0)
            yp = 0;
        else if (yp > MapHeight - 1)
            yp = MapHeight - 1;
    }
    if (GameMap)
        return %s;
    return %s;
}
'''%(ret,name,', long level' if extra else '',name,a,last,none)
i=m.index('#ifdef FABLE_RETAIL_CENGINEMAP_GPENGINEWORLDMAP'); j=m.index('#ifdef FABLE_RETAIL_CENGINEWORLDMAP_PEEKLANDSCAPE',i)
m=m[:i]+'namespace NEngineInternal { extern CEngineWorldMap* GPEngineWorldMap; }   // 0x01436E8C\n\n'+body('long','PeekThemeId',1,0,'GameMap->DrawGetEngineThemeAt(xp, yp, level)','0','inline ')+'\n'+body('unsigned char','PeekThemeBlend',1,0,'GameMap->DrawGetEngineBlendAt(xp, yp, level)','0','inline ')+'\n'+F%''+body('float','PeekLandscapeHeight',0,0,'QuantiseLandscapeHeight(GameMap->DrawBlockGetSizeZAt(xp, yp, 1.0f))','0.0f','inline ').replace('inline float','inline float')+m[j:]
i=m.index('FABLE_FORCEINLINE bool CEngineWorldMap::MapHasDataAtPoint'); j=m.index('#endif',i)
def q(a,b): return '''    map = GetMap(%s, %s);
    if (map)
        return map->MapHasDataAtPoint(xp - map->PeekWorldX(), yp - map->PeekWorldY());
'''%(a,b)
m=m[:i]+'FABLE_FORCEINLINE bool CEngineWorldMap::MapHasDataAtPoint(long xp, long yp) const\n{\n'+q('xp','yp').replace('    map','    CEngineMap* map',1)+q('xp - 1','yp')+q('xp','yp - 1')+q('xp - 1','yp - 1')+'''    return false;
}

FABLE_FORCEINLINE float CEngineWorldMap::PeekLandscapeHeight(long xp, long yp) const
{
    CEngineMap* map = GetMap(xp, yp);
    if (map)
        return map->PeekLandscapeHeight(xp - map->PeekWorldX(), yp - map->PeekWorldY());
    return 0.0f;
}
'''+m[j:]
i=w.index('#ifdef FABLE_RETAIL_CENGINEWORLDMAP_GETMAP_ORIGINAL_PASS26'); j=w.index('#endif\n#endif\n',i)
w=w[:i]+F%'    '+'''    CEngineMap* GetMap(long world_x, long world_y) const
    {
        world_x -= MapOffsetX;
        world_y -= MapOffsetY;
        if (world_x >= 0 && world_y >= 0 && world_x < MapArrayWidth * 32 && world_y < MapArrayHeight * 32) {
            long index = Map[(world_x >> 5) + (world_y >> 5) * MapArrayWidth];
            if (index > 0)
                return MapList[index];
            else
                return 0;
        } else
            return 0;
    }
#endif
'''+w[j+14:]
def sub(x,a,b,n=1): assert x.count(a)==n,(x.count(a),a[:80]); return x.replace(a,b)
FI="""#ifdef FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE
"""
# comments
i=m.index('// Retail opt-in (chunk 2021, rows 0x00B40BD0'); j=m.index('#include "engine/CEngineWorldMap.h"',i)
m=m[:i]+"""// The bodies of engine_world_map_inline.hpp (FableWin.pdb line numbers): PeekThemeId 163-190, PeekThemeBlend 195-222, PeekLandscapeHeight
// 228-262; names of the parameters and of the local `map` from the same PDB. A cell outside this map, or a map without its game map, is
// looked up in the map that holds the world cell (the self call: a loop in the out-of-line copy, a call of that copy where the body is
// expanded), else clamped to this map's edge. GetMap takes world coordinates and subtracts the map offset itself.
// - One text for all users: the copies 0x00B43720, 0x00B43870, 0x00B439C0 and the bodies expanded in the CEngineMap rows of
//   engine_world_map.cpp and in the CEngineWeatherRenderer rows of engine_weather_renderer.cpp.
// - Plain inline: other files call the copy (CWaterPatchMesh::GetWaterType 0x00BEAB40 calls 0x00B43720 three times). The CEngineMap file
//   expands them by its /d2inlT<N>. FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE (engine_weather_renderer.cpp only) forces MapHasDataAtPoint,
//   PeekLandscapeHeight and CEngineWorldMap::GetMap(x, y): see the Inline-budget line of CEngineWeatherRenderer::ClipBoxToCamera 0x00B51F60.
// Needs FABLE_RETAIL_CENGINEMAP_PEEK, FABLE_RETAIL_CIDRAWMAP(_DRAW) and FABLE_RETAIL_CENGINEWORLDMAP(_GETMAPXY).
"""+m[j:]
m=sub(m,FI+"    FABLE_FORCEINLINE\n#endif\n    bool MapHasDataAtPoint","    // engine_world_map_inline.hpp 134-158 (FableWin.pdb).\n"+FI+"    FABLE_FORCEINLINE\n#endif\n    bool MapHasDataAtPoint")
m=sub(m,"    long PeekThemeId(long x, long y, long layer) const;\n    unsigned char PeekThemeBlend(long x, long y, long layer) const;\n    float PeekLandscapeHeight(long x, long y) const;","    long PeekThemeId(long xp, long yp, long level) const;\n    unsigned char PeekThemeBlend(long xp, long yp, long level) const;\n    float PeekLandscapeHeight(long xp, long yp) const;")
m=sub(m,"    bool PeekHasWater(long x, long y) const;","    bool PeekHasWater(const long mapx, const long mapy) const;")
m=sub(m,"    bool PeekHasWaterFast(long x, long y) const;\n    float PeekWaterDepth(long x, long y) const;\n    float PeekInterpolatedWaterHeight(long x, long y, long radius) const;","    bool PeekHasWaterFast(const long mapx, const long mapy) const;\n    float PeekWaterDepth(const long mapx, const long mapy) const;\n    float PeekInterpolatedWaterHeight(const long mapx, const long mapy, const long distance_to_look) const;\n    // ?PeekInterpolatedWaterDepth@CEngineMap@@QBEMJJJ@Z (Ego_r.pdb / FableWin.pdb, retail 0x00B41C30).\n    float PeekInterpolatedWaterDepth(const long mapx, const long mapy, const long distance_to_look) const;")
m=sub(m,"    float PeekWaterHeight(long x, long y) const;","    float PeekWaterHeight(const long mapx, const long mapy) const;")
m=sub(m,"    C3DVector PeekMapNormal(long x, long y) const;\n    C3DVector PeekInterpolatedMapNormal(float x, float y) const;","    C3DVector PeekMapNormal(long xp, long yp) const;\n    C3DVector PeekInterpolatedMapNormal(float xp, float yp) const;")
m=sub(m,"(FableWin keeps","(FableWin keeps") if "(FableWin keeps" in m else m
m=sub(m,"// Retail opt-in (chunk 2037, row 0x00B52DD0 CEngineWeatherRenderer::ClipBoxToLandscape, which expands both four times): the bodies of\n// FableWin.pdb ?MapHasDataAtPoint@CEngineWorldMap@@QBE_NJJ@Z and ?PeekLandscapeHeight@CEngineWorldMap@@QBEMJJ@Z.","// Retail opt-in (row 0x00B52DD0 CEngineWeatherRenderer::ClipBoxToLandscape, which expands both four times): engine_world_map_inline.hpp\n// 361-392 ?MapHasDataAtPoint@CEngineWorldMap@@QBE_NJJ@Z and 347-356 ?PeekLandscapeHeight@CEngineWorldMap@@QBEMJJ@Z (FableWin.pdb).")
w=sub(w,"    // CEngineMap::PeekThemeId 0x00B43720 (`test edx,edx ; jl` .. `shl ebp,5 ; cmp` .. `movsx eax,word [edx+eax*2] ; test ; jle`\n    // .. `mov eax,[edx+eax*4]`) and its two siblings.\n","    // CEngineMap::PeekThemeId 0x00B43720 (`test edx,edx ; jl` .. `shl ebp,5 ; cmp` .. `movsx eax,word [edx+eax*2] ; test ; jle`\n    // .. `mov eax,[edx+eax*4]`) and its two siblings. Body: engine_world_map_inline.hpp 110-130 (FableWin.pdb; parameters world_x, world_y,\n    // local index); it subtracts the map offset itself.\n")
w=sub(w,"    bool MapHasDataAtPoint(long x, long y) const;\n    float PeekLandscapeHeight(long x, long y) const;","    bool MapHasDataAtPoint(long xp, long yp) const;\n    float PeekLandscapeHeight(long xp, long yp) const;")
m=sub(m,"#ifdef FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE\nFABLE_FORCEINLINE\n#endif\ninline float CEngineMap::PeekLandscapeHeight","#ifdef FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE\nFABLE_FORCEINLINE\n#else\ninline\n#endif\nfloat CEngineMap::PeekLandscapeHeight")
open(R+'inc/engine/CEngineMap.h','w',encoding='latin-1').write(m); open(R+'inc/engine/CEngineWorldMap.h','w',encoding='latin-1').write(w)
