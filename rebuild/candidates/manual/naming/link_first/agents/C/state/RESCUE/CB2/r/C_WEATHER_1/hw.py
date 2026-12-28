import os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_WEATHER_1/'
rd=lambda p:open(p,encoding='latin-1',newline='').read()
M=rd(R+'v/hv/noloc_nc/engine/CEngineMap.h'); W=rd(R+'inc/engine/CEngineWorldMap.h')
def r(t,a,b,n=1): assert t.count(a)>=1,a; return t.replace(a,b)
g='                if (index>0) return MapList[index];\n                else return 0;\n'
V={}
V['g1']=(M,r(W,g,'                if (index>0) return MapList[index];\n'))
V['g2']=(M,r(W,'long index=Map[','short index=Map['))
V['g3']=(M,r(W,'        if (world_x>=0 && world_y>=0) {\n            if (world_x<MapArrayWidth*32 && world_y<MapArrayHeight*32) {','        {\n            if (world_x>=0 && world_y>=0 && world_x<MapArrayWidth*32 && world_y<MapArrayHeight*32) {'))
V['g4']=(M,r(W,'Map[(world_x>>5)+(world_y>>5)*MapArrayWidth]','Map[(world_y>>5)*MapArrayWidth+(world_x>>5)]'))
V['g5']=(M,r(W,g,'                if (index>0) return GetMap(index);\n                else return 0;\n'))
a='        if (map && map->MapHasDataAtPoint(PeekWorldX() + x - map->PeekWorldX(), PeekWorldY() + y - map->PeekWorldY()))'
V['m1']=(r(M,a,a.replace('map &&','map != 0 &&')),W)
V['m2']=(r(M,'        if (x >= PeekWidth() || y >= PeekHeight() || x < 0 || y < 0)\n            return false;\n        if (GameMap)\n            return true;\n        return false;','        if (x >= PeekWidth() || y >= PeekHeight() || x < 0 || y < 0)\n            return false;\n        else {\n            if (GameMap)\n                return true;\n            else\n                return false;\n        }'),W)
b='            return map->PeekLandscapeHeight(PeekWorldX() + x - map->PeekWorldX(), PeekWorldY() + y - map->PeekWorldY());\n'
V['m3']=(r(M,b,b+'        else {\n        }\n'),W)
V['m4']=(r(M,'        if (x < 0)\n            x = 0;\n        else if (x > PeekWidth() - 1)\n            x = PeekWidth() - 1;\n        if (y < 0)\n            y = 0;\n        else if (y > PeekHeight() - 1)\n            y = PeekHeight() - 1;\n    }\n    if (GameMap)\n        return Q','        if (x < 0)\n            x = 0;\n        else {\n            if (x > PeekWidth() - 1)\n                x = PeekWidth() - 1;\n        }\n        if (y < 0)\n            y = 0;\n        else {\n            if (y > PeekHeight() - 1)\n                y = PeekHeight() - 1;\n        }\n    }\n    if (GameMap)\n        return Q'),W)
V['m5']=(r(M,'float QuantiseLandscapeHeight(float height) const\n    {\n        return (float)GFFloatToLongNear(height * 128.0f) * (1.0f / 128.0f);','float QuantiseLandscapeHeight(float height) const\n    {\n        return GFFloatToLongNear(height * 128.0f) / 128.0f;'),W)
for k,(m,w) in V.items():
    d=R+'v/hw/'+k; os.makedirs(d,exist_ok=True); open(d+'/CEngineMap.h','w',encoding='latin-1',newline='').write(m); open(d+'/CEngineWorldMap.h','w',encoding='latin-1',newline='').write(w)
