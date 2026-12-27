# first drafts of the nine texts, from HEAD's texts in wt_cb2_h
import glob,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; H=S+'wt_cb2_h/rebuild/src/compiled/'; R=S+'lanes/CB2/r/C_NULLCHAR_1/e/'
rd=lambda a: open(glob.glob(H+'*/*/*_%s.cpp'%a)[0],encoding='latin-1',newline='').read().replace('\r\n','\n')
def wr(a,t): open(R+a+'.cpp','w',encoding='latin-1').write(t)
def head(t): return ''.join(l+'\n' for l in t.split('\n')[:next(i for i,l in enumerate(t.split('\n')) if not l.startswith('//'))])
# 00404720
t=rd('00404720'); wr('00404720',head(t)+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#include "engine/CStringParser.h"

CStringParser::CStringParser(const CCharString& text, void (__fastcall* errorCallback)(const CCharString&), const CCharString& filename, long baseLineOffset)
{
    TempCharString = text;
    Init(text.GetAsCharArray(), errorCallback, filename, baseLineOffset);
}
''')
# 007020d0
t=rd('007020d0'); i=t.index('template<class T> class CArray'); j=t.index('class COpinionSet {')
wr('007020d0',t[:i]+'''#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CArray.h"

'''+t[j:].replace('stream.ReadBlock(GetData(OpinionValues), ','stream.ReadBlock(OpinionValues.GetAsCArray(), '))
# 00887830
t=rd('00887830'); i=t.index('template <class T> class CArray'); j=t.index('struct CIDrawEnvironmentTextureSet')
wr('00887830',t[:i]+'''#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CArray.h"
'''+t[j:])
# 00a63db0 00a64230
for a in ('00a63db0','00a64230'):
    t=rd(a); i=t.index('#include "fable_string.h"'); j=t.index('class CGenericVar {'); k=t.index('\nbool CGenericVar')
    b=t[k:].replace('item.Type==2','item.IsString()').replace('same=item.GetString()==text;','same=item.GetString().EqualsCaseInsensitive(text);')
    wr(a,t[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_ISSTRING
#include "engine/CStringParser.h"
'''+t[j:k]+b)
