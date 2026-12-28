"""mkmap.py : e2/00b3f5e0.cpp = the CEngineMap functions of engine_world_map.cpp in the order of the source lines, with the PDB's names"""
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_WEATHER_1/'; import os
os.makedirs(R+'e2',exist_ok=True)
t=open(R+'u/m3.cpp',encoding='latin-1').read()
def sub(a,b,n=1):
    global t; assert t.count(a)==n,(t.count(a),a[:90]); t=t.replace(a,b)
def fn(name):
    import re; m=re.search(r'^[A-Za-z]\w* CEngineMap::%s\(.*?^\}\n'%name,t,re.S|re.M); return m[0]
o=fn('PeekMapNormal'); sub(o,'''C3DVector CEngineMap::PeekMapNormal(long xp, long yp) const
{
    float height_left = PeekLandscapeHeight(xp - 1, yp);
    float height_right = PeekLandscapeHeight(xp + 1, yp);
    float height_top = PeekLandscapeHeight(xp, yp - 1);
    float height_bottom = PeekLandscapeHeight(xp, yp + 1);
    C2DVector normal_comp_hor(height_left - height_right, 2.0f);
    C2DVector normal_comp_ver(height_top - height_bottom, 2.0f);
    normal_comp_hor.Normalise();
    normal_comp_ver.Normalise();
    C3DVector normal(normal_comp_hor.X, normal_comp_ver.X, normal_comp_hor.Y * normal_comp_ver.Y);
    normal.Normalise();
    return normal;
}
''')
o=fn('PeekWaterHeight'); sub(o,'''float CEngineMap::PeekWaterHeight(const long mapx, const long mapy) const
{
    const float water_depth = PeekWaterDepth(mapx, mapy);
    return water_depth > 0.001f ? PeekLandscapeHeight(mapx, mapy) + water_depth : 0.0f;
}
''')
o=fn('PeekInterpolatedWaterHeight'); i=o.replace('CEngineMap::PeekInterpolatedWaterHeight','CEngineMap::PeekInterpolatedWaterDepth').replace('!PeekHasWater(mapx','!PeekHasWaterFast(mapx').replace('PeekLandscapeHeight(i, j) + water_depth','water_depth')
sub(fn('PeekInterpolatedWaterDepth'),i)
P='NEngineInternal::GPLandscapeRenderer->PeekTheme(%s).WaterHeight'; D='NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(%s)'
sub(fn('PeekWaterDepth'),f'''float CEngineMap::PeekWaterDepth(const long mapx, const long mapy) const
{{
    long t0 = PeekThemeId(mapx, mapy, 0);
    if (t0 > 0) {{
        t0 = {D%'t0'};
        unsigned char b0 = PeekThemeBlend(mapx, mapy, 0);
        float water_depth = (b0 * {P%'t0'}) * (1.0f / 255.0f);
        long t1 = PeekThemeId(mapx, mapy, 1);
        if (t1 > 0) {{
            t1 = {D%'t1'};
            unsigned char b1 = PeekThemeBlend(mapx, mapy, 1);
            water_depth += (b1 * {P%'t1'}) * (1.0f / 255.0f);
            long t2 = PeekThemeId(mapx, mapy, 2);
            if (t2 > 0) {{
                t2 = {D%'t2'};
                unsigned char b2 = 255 - b1 - b0;
                water_depth += (b2 * {P%'t2'}) * (1.0f / 255.0f);
            }}
        }}
        return water_depth;
    }}
    return 0.0f;
}}
''')
open(R+'e2/00b3f5e0.cpp','w',encoding='latin-1').write(t)
