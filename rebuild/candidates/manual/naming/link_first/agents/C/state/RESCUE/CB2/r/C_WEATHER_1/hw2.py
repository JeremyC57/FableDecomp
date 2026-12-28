import os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_WEATHER_1/'
rd=lambda p:open(p,encoding='latin-1',newline='').read()
M=rd(R+'v/hv/noloc_nc/engine/CEngineMap.h'); W=rd(R+'inc/engine/CEngineWorldMap.h')
def r(t,a,b): assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
H='        if (x >= PeekWidth() || y >= PeekHeight() || x < 0 || y < 0)\n            return false;\n        if (GameMap)\n            return true;\n        return false;'
A='        if (map && map->MapHasDataAtPoint(PeekWorldX() + x - map->PeekWorldX(), PeekWorldY() + y - map->PeekWorldY()))\n'
B='            return map->PeekLandscapeHeight(PeekWorldX() + x - map->PeekWorldX(), PeekWorldY() + y - map->PeekWorldY());\n'
V={}
V['h1']=r(M,H,'        if (x < PeekWidth() && y < PeekHeight() && x >= 0 && y >= 0) {\n            if (GameMap)\n                return true;\n        }\n        return false;')
V['h2']=r(M,H,'        if (x < PeekWidth() && y < PeekHeight() && x >= 0 && y >= 0 && GameMap)\n            return true;\n        return false;')
V['h3']=r(M,H,'        if (x >= PeekWidth() || y >= PeekHeight() || x < 0 || y < 0)\n            return false;\n        if (GameMap == 0)\n            return false;\n        return true;')
V['h4']=r(M,H,'        if (x >= PeekWidth() || y >= PeekHeight() || x < 0 || y < 0 || !GameMap)\n            return false;\n        return true;')
yf='        if (map) {\n            long mapY = PeekWorldY() + y - map->PeekWorldY();\n            long mapX = PeekWorldX() + x - map->PeekWorldX();\n            if (map->MapHasDataAtPoint(mapX, mapY))\n    %s        }\n'
V['p1']=r(M,A+B,yf%B); V['p2']=r(M,A+B,yf%'            return map->PeekLandscapeHeight(mapX, mapY);\n')
V['p3']=r(M,A+B,A.replace('PeekWorldX() + x','x + PeekWorldX()').replace('PeekWorldY() + y','y + PeekWorldY()')+B.replace('PeekWorldX() + x','x + PeekWorldX()').replace('PeekWorldY() + y','y + PeekWorldY()'))
V['p4']=r(M,B,B.replace('PeekWorldX() + x - map->PeekWorldX()','PeekWorldX() - map->PeekWorldX() + x').replace('PeekWorldY() + y - map->PeekWorldY()','PeekWorldY() - map->PeekWorldY() + y'))
V['p5']=r(V['p4'],A,A.replace('PeekWorldX() + x - map->PeekWorldX()','PeekWorldX() - map->PeekWorldX() + x').replace('PeekWorldY() + y - map->PeekWorldY()','PeekWorldY() - map->PeekWorldY() + y'))
V['p6']=r(M,A,'        if (map)\n        if (map->MapHasDataAtPoint(PeekWorldX() + x - map->PeekWorldX(), PeekWorldY() + y - map->PeekWorldY()))\n')
for k,m in V.items():
    d=R+'v/hw/'+k; os.makedirs(d,exist_ok=True); open(d+'/CEngineMap.h','w',encoding='latin-1',newline='').write(m); open(d+'/CEngineWorldMap.h','w',encoding='latin-1',newline='').write(W)
