import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
# CRegionMinimap::InitialiseTexture 0x0066CB00: its own class; comments with old names
fresh('0066cb00')
H='rebuild/include/engine/CRegionMinimap.h'; t,n=rd(H)
if 'void InitialiseTexture();' not in t:
    edf(H,'(ED4, rows 0x0066C630 and 0x0066CC40)','(ED4, rows 0x0066C630, 0x0066CB00 and 0x0066CC40)')
    edf(H,'    void InitialiseRegionMinimapSize(const class CWorldMap& world_map','    void InitialiseTexture();                                                                           // 0x0066CB00\n    void InitialiseRegionMinimapSize(const class CWorldMap& world_map')
t,n=rd(path('0066cb00')); i=t.index('struct CRegionMinimap_Methods'); j=t.index('};\n',i)+3
t=t[:i]+t[j:].replace('CRegionMinimap_Methods::','CRegionMinimap::').replace('= Texture();','= *(CTexture*)RegionMinimapTexture;').replace('Surface(), &box','*(CSurface*)RegionMinimapSurface, &box')
t=t.replace('#include "engine/CRegionMinimap.h"','#define FABLE_RETAIL_CREGIONMINIMAP_SETEXTENTS_DECL\n#include "engine/CRegionMinimap.h"',1).replace('opaque CSurface/CTexture members are reached through inline accessors','opaque CSurface/CTexture members are cast in place').replace('// Leaf: InitialiseTexture\n','// Leaf: ?InitialiseTexture@CRegionMinimap@@QAEXXZ\n'); wr(path('0066cb00'),t,n)
def rep(a,*S):
    t,n=rd(path(a))
    for x,y in S: t=t.replace(x,y)
    wr(path(a),t,n)
rep('0064560d',('IsHighlighted 0x004381B0','IsHardCoded 0x004381B0')); rep('008b8cb0',('GetAnimationFraction','GetPercentageComplete')); rep('008ec3f0',('GetProgressRatio','GetPercentageComplete')); rep('008e8ac0',('PeekAllThings','PeekClassList'))
