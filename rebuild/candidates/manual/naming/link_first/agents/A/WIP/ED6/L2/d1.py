"""d1.py DIR : group D: CBasicString<char>::operator==(const char*) 0x004115A0 in its speed form (005a04f7+0059b79a, 0065a075); shared fable_string.h in 00475026 0047550f"""
import os,sys,glob
S=os.environ['S']; R=S+'/lanes/ED2/snap/'; D=sys.argv[1].rstrip('/')+'/'
def w(p,t): os.makedirs(os.path.dirname(D+p),exist_ok=True); open(D+p,'w').write(t)
rp=lambda a:glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(R):]
def one(t,a,b): assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
EQ='''template <> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
bool CBasicString<char>::operator==(const char* text) const { return Compare(PData, text) == 0; }   // 0x004115A0, speed code as the home
'''
p=rp('005a04f7'); t=open(R+p).read()
a='''#ifdef _MSC_VER
#pragma optimize("", on)
#pragma optimize("s", on)
#endif
template <class T> bool CBasicString<T>::operator==(const T* text) const
{
    return Compare(PData, text) == 0;
}
'''
NI='''template <> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
long __fastcall CBasicString<char>::Compare('''; CI='template <> inline\nlong __fastcall CBasicString<char>::Compare('
t=one(one(t,a,EQ+a[:a.index('template')]),NI,CI)
i=t.index('#ifdef _MSC_VER\n#pragma optimize("ty", on)'); j=t.index('// Same-TU body (defined earlier'); B=t[i:j]; t=t[:i]+t[j:]; t=one(t,'#pragma auto_inline(off)\n',B+'#pragma auto_inline(off)\n'); w(p,t)
w(rp('0059b79a'),open(R+rp('0059b79a')).read())
p=rp('0065a075'); t=open(R+p).read(); a='''        ++a;
        ++b;
    }
}
'''; w(p,one(one(t,a,a+EQ),NI,CI))
for x in('00475026','0047550f'):
    p=rp(x); t=open(R+p).read(); i=t.index('#pragma pack(push, 1)\nstruct CBasicStringChar {'); j=t.index('struct CBase { virtual ~CBase(); };')
    t=t[:i]+'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ\n#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO\n#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27\n#include "fable_string.h"\n'+t[j:]; w(p,t)
open(D+'rows','w').write('005a04f7\n0059b79a\n0065a075\n00475026\n0047550f\n')
