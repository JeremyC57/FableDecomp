import sys
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_WEATHER_1/'; I=R+'inc/engine/'; import os,shutil
for n in ('CEngineMap','CEngineWorldMap'):
    k=R+'v/%s_pd0.h'%n
    if not os.path.exists(k): shutil.copy(I+n+'.h',k)
o=set(sys.argv[1]); m=open(R+'v/CEngineMap_pd0.h',encoding='latin-1').read(); w=open(R+'v/CEngineWorldMap_pd0.h',encoding='latin-1').read()
def sub(t,a,b,c=1): assert t.count(a)==c,(t.count(a),a); return t.replace(a,b)
i=m.index('// The text of the row 0x00B439C0: GetMap takes'); j=m.index('#else\n',i); b=m[i:j]
if 'm' in o:
    for x,y in (('PeekWorldX() + x - map->PeekWorldX()','WorldPosX + x - map->WorldPosX'),('PeekWorldY() + y - map->PeekWorldY()','WorldPosY + y - map->WorldPosY'),('PeekWorldX() + x','WorldPosX + x'),('PeekWorldY() + y','WorldPosY + y'),('PeekWidth()','MapWidth'),('PeekHeight()','MapHeight')): assert x in b; b=b.replace(x,y)
if 'q' in o: b=b.replace('        return QuantiseLandscapeHeight(GameMap->DrawBlockGetSizeZAt(x, y, 1.0f));\n    return 0.0f;','        return QuantiseLandscapeHeight(GameMap->DrawBlockGetSizeZAt(x, y, 1.0f));\n    else\n        return 0.0f;')
m=m[:i]+b+m[j:]
if 'h' in o:
    a='''#ifdef XA
        if (x >= PeekWidth() || y >= PeekHeight() || x < 0 || y < 0)
            return false;'''; m=sub(m,a,a.replace('PeekWidth()','MapWidth').replace('PeekHeight()','MapHeight'))
if 'g' in o:
    a=w[w.index('        if (world_x>=0 && world_y>=0) {'):w.index('#else',w.index('        if (world_x>=0 && world_y>=0) {'))]
    e='''        if (world_x >= 0 && world_y >= 0 && world_x < MapArrayWidth * 32 && world_y < MapArrayHeight * 32) {
            long index = Map[(world_x >> 5) + (world_y >> 5) * MapArrayWidth];
            if (index > 0)
                return MapList[index];
            else
                return 0;
        } else
            return 0;
    }
'''
    w=sub(w,a,e)
open(I+'CEngineMap.h','w',encoding='latin-1').write(m); open(I+'CEngineWorldMap.h','w',encoding='latin-1').write(w)
