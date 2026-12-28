import subprocess,sys,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ONEFILE_1/'
s=open(R+'v/hdr_base.h',encoding='latin-1',newline='').read()
i=s.index('CEngineWorldMap::MapHasDataAtPoint(long x'); wm=s[i:]
O='#ifdef FABLE_RETAIL_CENGINEMAP_PEEKLANDSCAPEHEIGHT_ORIGINAL\n    long mapX = x;\n    long mapY = y;\n#else\n    long mapX = x - MapOffsetX;\n    long mapY = y - MapOffsetY;\n#endif\n'
assert wm.count(O)==2
def noloc(t): return t.replace(O,'').replace('mapX','x').replace('mapY','y')
def nc(t): return t.replace('const CEngineMap* map','CEngineMap* map')
def decl(t): return t.replace('const CEngineMap* map = GetMap(','const CEngineMap* map; map = GetMap(')
def el(t): return t.replace('    return 0.0f;\n}','    else\n        return 0.0f;\n}')
A=s[:i]
def pconst(a): return a.replace('        CEngineMap* map = FABLE_CENGINEMAP_WORLDMAP->GetMap(PeekWorldX() + x','        const CEngineMap* map = FABLE_CENGINEMAP_WORLDMAP->GetMap(PeekWorldX() + x')
def pelse(a): return a.replace('        return QuantiseLandscapeHeight(GameMap->DrawBlockGetSizeZAt(x, y, 1.0f));\n    return 0.0f;\n}\n#else','        return QuantiseLandscapeHeight(GameMap->DrawBlockGetSizeZAt(x, y, 1.0f));\n    else\n        return 0.0f;\n}\n#else')
def helse(a): return a.replace('            return false;\n        if (GameMap)\n            return true;','            return false;\n        else if (GameMap)\n            return true;')
V={'noloc':(A,noloc(wm)),'noloc_nc':(A,nc(noloc(wm))),'nc':(A,nc(wm)),'el':(A,el(noloc(wm))),'decl':(A,decl(noloc(wm))),'pconst':(pconst(A),noloc(wm)),'pelse':(pelse(A),noloc(wm)),'helse':(helse(A),noloc(wm)),'all':(helse(pelse(A)),el(nc(noloc(wm))))}
for k,(a,b) in V.items():
    os.makedirs(R+'v/hv/'+k+'/engine',exist_ok=True); open(R+'v/hv/'+k+'/engine/CEngineMap.h','w',encoding='latin-1',newline='').write(a+b)
