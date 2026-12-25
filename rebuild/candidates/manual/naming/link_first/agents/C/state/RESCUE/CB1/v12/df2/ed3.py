import os,re
F=os.environ['L']+'/v12/df2/src/'
def cut(t,a,b,w=''):
    i=t.index(a); j=t.index(b,i)+len(b); return t[:i]+w+t[j:]
p=F+'009ec890.cpp'; t=open(p).read()
t=cut(t,'struct CCursorPos {','};\n'); t=cut(t,'class CStringParser : public','};\n'); t=cut(t,'class CParsedItem { public:','};\n')
t=t.replace('class CStringParserCommentBoundaries;\n','').replace('#include "engine/CBaseClass.h"','#define FABLE_RETAIL_CSTRINGPARSER                     // the constructor 0x00414E30 is declared only\n#include "engine/CBaseClass.h"',1)
t=t.replace('#include "engine/CArray.h"\n','#include "engine/CArray.h"\n#include "engine/CStringParser.h"\n',1)
for a in('extern "C" void* __cdecl malloc','extern "C" void __cdecl free','extern "C" void* __cdecl memset'): t=re.sub(r'(?m)^'+re.escape(a)+r'.*\n','',t)
t=t.replace('#pragma intrinsic(memset)\n','')
# list base switch must stand before the first container include
x='#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE\n'; assert x in t; y=re.search(r'(?m)^#define FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE.*\n',t)[0]
t=t.replace(x,'').replace(y,''); t=t.replace('#define FABLE_RETAIL_CCHARSTRING\n',x+y+'#define FABLE_RETAIL_CCHARSTRING\n',1)
open(p,'w').write(t)
p=F+'00501d30.cpp'; t=open(p).read()
i=t.index('namespace std {\ntemplate <class _Tp> class allocator'); j=t.index('} // namespace std',i); j=t.index('\n',j)+1; t=t[:i]+t[j:]
i=t.index('enum EParsedItemType'); j=t.index('class CWorldMap {'); t=t[:i]+'''#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30        // the constructor from text, expanded here; ~_List_base 0x004046B0 declared only
#include "engine/CStringParser.h"

'''+t[j:]
t=t.replace('#define FABLE_RETAIL_CCHARSTRING\n','#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL       // vector<CWideString>::resize 0x00412B70\n#define FABLE_RETAIL_CCHARSTRING\n',1)
for a in('extern "C" void* __cdecl malloc','extern "C" void __cdecl free','extern "C" void* __cdecl memset','extern "C" int __cdecl strcmp','extern "C" int __cdecl _stricmp','#pragma intrinsic(memset, strcmp)'): t=re.sub(r'(?m)^'+re.escape(a)+r'.*\n','',t)
open(p,'w').write(t)
