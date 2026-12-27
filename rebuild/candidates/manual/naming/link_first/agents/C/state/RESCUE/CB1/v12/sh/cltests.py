"""cltests.py: the eleven GetClassTypeName tests of C_SHOTTAB_1: the row's object now holds StatGetClassTypeName itself (the shared header has its body), so the test supplies the text constructor instead of that function"""
import os,re,glob,difflib
L=os.environ['L']; W=os.environ['S']+'/wt_coord/'
for a in '004d548a 004d54ca 004d5519 004d558d 004db18b 004dc9c2 004dca52 004dca81 004dcaa9 004dcad9 004dcb01'.split():
    p=glob.glob(f'{W}rebuild/tests/{a[:2]}/{a[2:4]}/*_{a}_test.cpp'); assert len(p)==1; t=open(p[0],newline='').read(); t0=t
    c=re.search(r'class (CTCShotDefinition\w+)',t)[1]
    def r(x,y,n=1):
        global t
        assert t.count(x)==n,(a,x,t.count(x)); t=t.replace(x,y)
    i=t.index('class CCharString'); t='''// Behaviour test for 0x%s NThingShot::%s::GetClassTypeName: links the row's object, which holds StatGetClassTypeName too, and supplies the constructor
// CCharString(const char*, long). It is called once, with the class name and the default length -1, straight on the caller's hidden return slot.
#include <stdio.h>
#include <string.h>

static int g_calls = 0;
static long g_length = 0;
static const void* g_slot = 0;

'''%(a.upper(),c)+t[i:]
    x=re.search(r'    CCharString\(const char\* text\)[^\n]*\n',t); assert x,a
    t=t.replace(x[0],'    CCharString(const char* text, long length);             // user constructor: returned through a hidden slot, as in the row\n')
    x=re.search(r'\nCCharString __fastcall NThingShot::\w+::StatGetClassTypeName\(\)\n\{.*?\n\}\n',t,re.S); assert x,a
    t=t.replace(x[0],'''
CCharString::CCharString(const char* text, long length)
{
    ++g_calls;
    g_length = length;
    g_slot = this;
    m_text = text;
}
''')
    r('if (g_calls != 1 || ','if (g_calls != 1 || g_length != -1 || ')
    t=re.sub(r'\n    static CCharString __fastcall StatGetClassTypeName\(\);[^\n]*','',t)
    open(f'{L}/v12/sh/test/{a}.cpp','w',newline='').write(t)
print('ok')
