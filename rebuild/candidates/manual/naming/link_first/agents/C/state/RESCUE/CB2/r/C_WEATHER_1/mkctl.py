R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_WEATHER_1/'; o=[]
F=open(R+'e/00b3f5e0.cpp').read(); W=open(R+'e/00b51f60.cpp').read(); H=open(R+'inc/engine/CEngineMap.h').read()
def fn(T,name):
    i=T.index(name)
    while T[T.rindex('\n',0,i)+1:i].startswith('//') if '\n' in T[:i] else True: i=T.index(name,i+1)   # not in a comment
    return i,T.index('\n}\n',i)+3
def c(a,T,name,x,y,nth=0,hdr=''):
    """one error inside the function `name` of T: x grows by the text before it until it is unique in T"""
    i,j=(0,len(T)) if not name else fn(T,name); p=i-1
    for _ in range(nth+1): p=T.index(x,p+1); assert p<j,(a,x)
    b=p
    while T.count(T[b:p+len(x)])!=1: b-=1
    old=T[b:p+len(x)]; new=T[b:p]+y; o.append('%s%s | %s | %s'%(a,' @'+hdr if hdr else '',old.replace('\n','\\n'),new.replace('\n','\\n')))
N='CEngineMap::PeekMapNormal('; c('00b3f5e0',F,N,'xp - 1','xp + 1'); c('00b3f5e0',F,N,'height_top - height_bottom','height_bottom - height_top'); c('00b3f5e0',F,N,'normal_comp_hor.Y * normal_comp_ver.Y','normal_comp_hor.Y'); c('00b3f5e0',F,N,'    normal.Normalise();\n','')
N='CEngineMap::PeekInterpolatedMapNormal('; c('00b3fc40',F,N,'normal10 * (frac_x * (1.0f - frac_y))','normal10 * (frac_x * frac_y)'); c('00b3fc40',F,N,'(int_xp + 1, int_yp + 1)','(int_xp + 1, int_yp)'); c('00b3fc40',F,N,'GFFloatToLongFloor(yp)','(long)yp'); c('00b3fc40',F,N,'    normal.Normalise();\n','')
N='CEngineMap::PeekHasWaterFast('; c('00b40260',F,N,'if (t1 > 0)','if (t1 >= 0)'); c('00b40260',F,N,'mapy, 2)','mapy, 1)'); c('00b40260',F,N,'!= WATER_TYPE_NULL','!= WATER_TYPE_NULL && t0 != 106'); c('00b40260',F,N,'return true;','return false;',2)
N='CEngineMap::PeekHasWater('; c('00b412a0',F,N,'has_water && ',''); c('00b412a0',F,N,' && PeekWaterDepth(mapx, mapy) > 0.001f',''); c('00b412a0',F,N,'0.001f','0.002f'); c('00b412a0',F,N,'has_water |=','has_water ='); c('00b412a0',F,N,'if (t2 > 0)','if (t2 > 0 && !has_water)')
N='CEngineMap::PeekWaterDepth('; c('00b40bd0',F,N,'255 - b1 - b0','PeekThemeBlend(mapx, mapy, 2)'); c('00b40bd0',F,N,'255 - b1 - b0','255 - b1'); c('00b40bd0',F,N,'if (t1 > 0)','if (t1 >= 0)'); c('00b40bd0',F,N,'water_depth += (b2','water_depth = (b2')
N='CEngineMap::PeekWaterHeight('; c('00b41a80',F,N,'0.001f','0.002f'); c('00b41a80',F,N,' + water_depth',''); c('00b41a80',F,N,'water_depth > 0.001f ? PeekLandscapeHeight(mapx, mapy) + water_depth : 0.0f','PeekLandscapeHeight(mapx, mapy) + water_depth')
N='CEngineMap::PeekInterpolatedWaterHeight('
c('00b41770',F,N,'!PeekHasWater(','!PeekHasWaterFast('); c('00b41770',F,N,' + water_depth;',';'); c('00b41770',F,N,'max_i = i + distance_to_look','max_i = i'); c('00b41770',F,N,'j <= max_j && !found','j <= max_j'); c('00b41770',F,N,'0.001f','0.0f')
N='CEngineMap::PeekInterpolatedWaterDepth('
c('00b41c30',F,N,'if (!PeekHasWaterFast(','if (!PeekHasWater('); c('00b41c30',F,N,'total_water_depth / points_with_water','total_water_depth'); c('00b41c30',F,N,'min_j = j - distance_to_look','min_j = j'); c('00b41c30',F,N,'i <= max_i && !found','i < max_i && !found'); c('00b41c30',F,N,'0.001f','0.0f')
h='CEngineMap.h'
for a,n in (('00b43720','inline long CEngineMap::PeekThemeId('),('00b43870','inline unsigned char CEngineMap::PeekThemeBlend(')):
    c(a,H,n,'yp = MapHeight - 1','yp = MapHeight',0,h); c(a,H,n,'WorldPosX + xp','xp',0,h); c(a,H,n,'WorldPosY + yp - map->WorldPosY','yp',1,h); c(a,H,n,'(xp, yp, level)','(xp, yp, 0)',0,h); c(a,H,n,'if (GameMap)\n','if (GameMap && xp)\n',0,h)
n='float CEngineMap::PeekLandscapeHeight('
c('00b439c0',H,n,'yp = MapHeight - 1','yp = MapHeight',0,h); c('00b439c0',H,n,'WorldPosY + yp','yp',0,h); c('00b439c0',H,'','return (float)GFFloatToLongNear(height * 128.0f) * (1.0f / 128.0f);','return height;',0,h); c('00b439c0',H,'','GFFloatToLongNear(height * 128.0f)','(long)(height * 128.0f)',0,h)
T=open(R+'e/00b40670.cpp').read(); N='CEngineMap::PeekWaterType('
for x,y in (('if (theme1 && ','if ('),('if (theme2 && ','if ('),('mapy, 2)','mapy, 1)'),('water_type == WATER_TYPE_NULL || water_type == WATER_TYPE_DUMMY_SHORE_POINT','water_type == WATER_TYPE_NULL')): c('00b40670',T,N,x,y)
N='CEngineWeatherRenderer::ClipBoxToCamera('
c('00b51f60',W,N,'<= radius','< radius'); c('00b51f60',W,N,' - box_radius',''); c('00b51f60',W,N,'WEATHER_MIN(WEATHER_MIN(Settings.ParticleBoxSpan.X, Settings.ParticleBoxSpan.Y), Settings.ParticleBoxSpan.Z)','WEATHER_MIN(Settings.ParticleBoxSpan.X, Settings.ParticleBoxSpan.Y)'); c('00b51f60',W,N,'box.E42 = pos.Y','box.E42 = pos.X'); c('00b51f60',W,N,'if (camera->ClipBox(box))','if (!camera->ClipBox(box))')
N='CEngineWeatherRenderer::ClipBoxToWeatherMaskSphere('
c('00b52090',W,N,'i < 3','i < 2'); c('00b52090',W,N,'() < box_radius','() <= box_radius'); c('00b52090',W,N,' + sphere.Radius',''); c('00b52090',W,N,'(float)sqrt(GetBoxBoundingSphereRadiusSquared())','GetBoxBoundingSphereRadiusSquared()')
N='CEngineWeatherRenderer::SetCommonParticleShaderConstants('
c('00b52160',W,N,'transform.E12, transform.E22','transform.E21, transform.E22'); c('00b52160',W,N,'PeekMinCoord','PeekMaxCoord'); c('00b52160',W,N,'8388608.0f','1.0f'); c('00b52160',W,N,'m < 3','m < 2'); c('00b52160',W,N,'index++, WeatherMaskList[m].BBox.PeekMaxCoord','index, WeatherMaskList[m].BBox.PeekMaxCoord')
N='CEngineWeatherRenderer::ClipBoxToLandscape('
[c('00b52dd0',W,N,'< test_z','<= test_z',k) for k in range(4)]; c('00b52dd0',W,N,'box_centre.Z + half_side_z','box_centre.Z'); [c('00b52dd0',W,N,'!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(test_pos_x, test_pos_y) || ','',k) for k in range(4)]; c('00b52dd0',W,N,'GFFloatToLongCeil(box_centre.Y + half_side_y)','GFFloatToLongFloor(box_centre.Y + half_side_y)'); c('00b52dd0',W,N,'GFFloatToLongCeil(box_centre.X + half_side_x)','GFFloatToLongFloor(box_centre.X - half_side_x)',1)
for a,N,P,L_ in (('00b54890','CEngineWeatherRenderer::RenderRain(','Rain','RenderRainBox'),('00b54e30','CEngineWeatherRenderer::RenderSnow(','Snow','RenderSnowBox')):
    c(a,W,N,'i * level','i'); c(a,W,N,'if (!Settings.ParticleBoxLocked)\n','if (true)\n'); c(a,W,N,'i < 81','i < 80'); c(a,W,N,'* 5.0f','* 4.0f'); c(a,W,N,'%s(clipped_boxes[c])'%L_,'%s(boxes[c])'%L_)
    c(a,W,N,'            if (ClipBoxToLandscape(pos) != WEATHER_BOX_VISIBLE)\n                continue;\n',''); c(a,W,N,'== WEATHER_BOX_CLIPPED','!= WEATHER_BOX_CLIPPED'); c(a,W,N,'ApplyVertexShader(%sParticleClippingVertexShader'%P,'ApplyVertexShader(%sParticleVertexShader'%P); c(a,W,N,'Settings.%sMaxAlpha'%P,'0.0f'); c(a,W,N,'    CRenderStateScopedCaptureBlock capture;\n','')
N='CEngineWeatherRenderer::RenderRain('; c('00b54890',W,N,'- Settings.RainDropMinSize.Y',''); c('00b54890',W,N,'SelectVertexBuffer(0, &RainVertexBuffer)','SelectVertexBuffer(0, &SnowVertexBuffer)'); c('00b54890',W,N,'AttachVolumeTextureToStage(0','AttachVolumeTextureToStage(1')
N='CEngineWeatherRenderer::RenderSnow('; c('00b54e30',W,N,'SetPointScaleEnable(true)','SetPointScaleEnable(false)'); c('00b54e30',W,N,'AttachTextureToStage(3','AttachTextureToStage(2'); c('00b54e30',W,N,'Settings.WeatherWindMinSpeed, Settings.WeatherWindMaxSpeed','0.0f, Settings.WeatherWindMaxSpeed'); c('00b54e30',W,N,'Settings.WeatherWindMinSpeed, Settings.WeatherWindMaxSpeed','Settings.WeatherWindMinSpeed, 100.0f')
open(R+'ctl.txt','w').write('\n'.join(o)+'\n'); print(len(o),'controls')
