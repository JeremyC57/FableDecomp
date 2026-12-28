"""one.py : inc3 = HEAD's two headers with ONE text for MapHasDataAtPoint, PeekThemeId, PeekThemeBlend, PeekLandscapeHeight, GetMap(x, y) and the two functions of CEngineWorldMap"""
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
open(R+'inc3/engine/CEngineMap.h','w',encoding='latin-1').write(m); open(R+'inc3/engine/CEngineWorldMap.h','w',encoding='latin-1').write(w)
