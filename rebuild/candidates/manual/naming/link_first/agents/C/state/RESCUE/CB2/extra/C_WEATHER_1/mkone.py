"""mkone.py : u/m1.cpp = the CEngineMap functions of engine_world_map.cpp in one file, bodies out of the landed rows, in the order of the source lines"""
import re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_WEATHER_1/'; W=S+'wt_coord/'
fs=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
def src(a): return open(W+[f for f in fs if f.endswith('_%s.cpp'%a)][0],encoding='latin-1').read()
O=[('00b3fc40','PeekMapNormal'),('00b3fc40','PeekInterpolatedMapNormal'),('00b412a0','PeekHasWater'),('00b40260','PeekHasWaterFast'),('00b40670','PeekWaterType'),('00b41770','PeekInterpolatedWaterHeight'),('00b41a80','PeekWaterHeight'),('00b41c30','PeekInterpolatedWaterDepth'),('00b40bd0','PeekWaterDepth')]
b={}; defs=[]; incs=[]
for a,n in O:
    t=src(a); m=re.search(r'^[^\n/]*\bCEngineMap::%s\(.*?^\}'%n,t,re.S|re.M); b[n]=m[0].replace('inline C3DVector','C3DVector')
    for l in t.split('\n'):
        l=re.sub(r'\s*//.*','',l)
        if re.match(r'#define FABLE_RETAIL\w+$',l) and l not in defs: defs.append(l)
        if l.startswith('#include') and l not in incs: incs.append(l)
gone=['PEEK_BODIES','GETMAP_ORIGINAL_PASS26','THEMEID_ORIGINAL_PASS27','MAPHASDATA_IFRETURN']
print([d for d in defs]); print(incs)
defs=[d for d in defs if not any(g in d for g in gone[1:])]
incs.sort(key=lambda l:0 if 'fable_string' in l else 1 if 'CDebugManager' in l else 2 if 'EWaterType' in l else 3)
open(R+'u/m1.cpp','w',encoding='latin-1').write('\n'.join(defs+incs)+'\n\nnamespace NEngineInternal { extern const CDefinitionManager* GPDefinitionManager; }\n\n'+'\n\n'.join(b[n] for a,n in O)+'\n')
