import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_WEATHER_1/'
t=open(R+'u/m2.cpp',encoding='latin-1').read()
i=t.index('EWaterType CEngineMap::PeekWaterType'); j=t.index('\n}\n',i)+3
P='NEngineInternal::GPLandscapeRenderer->PeekTheme(%s).WaterType'
H='''EWaterType CEngineMap::PeekWaterType(const long mapx, const long mapy) const
{
%s    long theme0 = PeekThemeId(mapx, mapy, 0);
    long theme1 = PeekThemeId(mapx, mapy, 1);
    long theme2 = PeekThemeId(mapx, mapy, 2);
    theme0 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(theme0);
    theme1 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(theme1);
    theme2 = NEngineInternal::GPDefinitionManager->GetDefClassIndexFromGlobalIndex(theme2);
%s    return water_type;
}
'''
D='    EWaterType water_type = WATER_TYPE_NULL;\n'
p0,p1,p2=P%'theme0',P%'theme1',P%'theme2'
C='(water_type == WATER_TYPE_NULL || water_type == WATER_TYPE_DUMMY_SHORE_POINT)'
T0='    if (%s != WATER_TYPE_NULL)\n        water_type = %s;\n'%(p0,p0)
V={}
V['a']=(D,T0+f'''    if (theme1)
        if ({p1} != WATER_TYPE_NULL) {{
            if {C}
                water_type = {p1};
            if (theme2)
                if ({p2} != WATER_TYPE_NULL)
                    if {C}
                        water_type = {p2};
        }}
''')
V['b']=(D,T0+f'''    if (theme1 && {p1} != WATER_TYPE_NULL) {{
        if (water_type == WATER_TYPE_NULL)
            water_type = {p1};
        else if (water_type == WATER_TYPE_DUMMY_SHORE_POINT)
            water_type = {p1};
        if (theme2 && {p2} != WATER_TYPE_NULL) {{
            if (water_type == WATER_TYPE_NULL)
                water_type = {p2};
            else if (water_type == WATER_TYPE_DUMMY_SHORE_POINT)
                water_type = {p2};
        }}
    }}
''')
V['c']=(D,T0+f'''    if (theme1 && {p1}) {{
        if (!water_type || water_type == WATER_TYPE_DUMMY_SHORE_POINT)
            water_type = {p1};
        if (theme2 && {p2})
            if (!water_type || water_type == WATER_TYPE_DUMMY_SHORE_POINT)
                water_type = {p2};
    }}
''')
V['d']=(D,T0+f'''    if (theme1 && {p1} != WATER_TYPE_NULL) {{
        if {C} {{
            water_type = {p1};
        }}
        if (theme2 && {p2} != WATER_TYPE_NULL && {C})
            water_type = {p2};
    }}
''')
V['e']=(D,T0+f'''    if (theme1 != 0 && {p1} != WATER_TYPE_NULL) {{
        if {C}
            water_type = (EWaterType){p1};
        if (theme2 != 0 && {p2} != WATER_TYPE_NULL)
            if {C}
                water_type = (EWaterType){p2};
    }}
''')
for k,(a,b) in V.items(): open(R+'u/pw_%s.cpp'%k,'w',encoding='latin-1').write(t[:i]+H%(a,b)+t[j:])
print(' '.join(V))
