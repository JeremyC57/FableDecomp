import sys
d=sys.argv[1]
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; t=open(L+'r/004eda32.v1').read()
t=t.replace('#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE\n','#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE\n#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS\n#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND\n#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE\n')
t=t.replace('#include "engine/CSubDefClassBase.h"\n#pragma optimize("s", on)\n#include "engine/CPrizeScoreDef.h"\n','#include "engine/CPrizeScoreDef.h"\n\n#pragma optimize("s", on)')
b='}\n#pragma optimize("y", off)\n'; assert b in t
t=t.replace(b,'}\n#pragma optimize("", on)\nnamespace {\n// Scaffolding, not retail: the first user of the constructor. The copy of 0x007D10C0 in this object is written with this setting, as the home.\nvoid* ReferenceConstructor() { return new CPrizeScoreDef(); }\n}\n#pragma optimize("s", on)\n#pragma optimize("y", off)\n#pragma inline_depth(%s)   // resize has the constructor of CPrizeScoreDef in place and calls the one of CSubDefClassBase, 0x0044C0C0\n'%d)
open(L+'in/C_DEFTAB_6/src/004eda32.cpp','w').write(t)
