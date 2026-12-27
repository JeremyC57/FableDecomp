# ins.py SNIPPETFILE : rows of HEAD with the snippet before the header (or behind the enum) that names the vector's class
import sys,glob,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; q=open(sys.argv[1]).read()
for a in '0047955b 0067c370 0067c520 0067c6d0 0067c720 0067c7e0 0067c8b0 0067c9f0 0067ca70 0067cb20 0067d6b0'.split():
    t=open(glob.glob(S+f'wt_cb2_h/rebuild/src/compiled/00/{a[2:4]}/*_{a}.cpp')[0],encoding='utf-8').read()
    m=re.search(r'^#include "engine/(CBlurredAttitudesDef|COpinionDeedReactionDef)\.h".*\n',t,re.M); i=m.start() if m else re.search(r'^enum EOpinionAttitudeType \{ \};.*\n',t,re.M).end()
    pre='#include "stlport/fable_containers.h"\n'+('enum EOpinionAttitudeType { };\n' if 0 else 'enum EOpinionAttitudeType;\n' if m else '')
    open(S+f'lanes/CB2/r/OPV/e/{a}.cpp','w',encoding='utf-8').write(t[:i]+pre+q+t[i:])
