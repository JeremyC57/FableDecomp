import glob,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_coord/rebuild/src/compiled/00/'; E=S+'lanes/CB2/r/C_PSCTAB_1/e/'
for a,c,d in (('00afbbd0','CPSCRenderSprite',1),('00b017f0','CPSCRenderMesh',0)):
    t=open(glob.glob(W+a[2:4]+'/*_'+a+'.cpp')[0]).read().split('\n'); h=[]
    for l in t:
        if not l.startswith('//'): break
        h.append(l)
    D=['FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR','FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR','FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE','FABLE_RETAIL_CENGINEPRIMITIVEHANDLE','FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR','FABLE_RETAIL_CIVCOUNTEDPOINTER']
    if d: D+=['FABLE_RETAIL_CPSCRENDERSPRITE_ALLOC','FABLE_RETAIL_CPSCRENDERSPRITE_OVERRIDES','FABLE_RETAIL_CPSCRENDERSPRITE_BOUNDING_PASS24']
    open(E+a+'.cpp','w').write('\n'.join(h)+'\n'+''.join('#define %s\n'%x for x in D)+f'#include "engine/{c}.h"\n\nnamespace NParticleEngine {{\n\n{c}::~{c}()\n{{\n    PrimHandle.Clear();\n    TrailPrimHandle.Clear();\n}}\n\n}}\n')
