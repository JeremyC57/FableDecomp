"""c3.py : one unit for CodaContext.cpp 0x00C3D090 .. 0x00C3DFD0 (in the text of 00c3dfd0), seven thin rows -> w/c3 (texts and the two headers)"""
import os,re
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/c3/'"))
U='00c3d090 00c3da00 00c3da60 00c3db80 00c3dcd0 00c3dde0 00c3df10 00c3dfd0'.split()
T={a:rd(a) for a in U}
def fn(a,start):
    t=T[a][1]; i=t.index(start); j=t.index('\n}\n',i)+3 if '\n}\n' in t[i:] else len(t.rstrip('\n'))
    return t[i:j].strip('\n')+'\n'
def notes(a,drop):
    o=[]
    for l in T[a][1].split('\n'):
        if l.startswith('#'): break
        if l.startswith('//') and not re.match(r'// (Flags|Grade):',l) and not re.match(r'//\s+\(CODA_Error 0x0143',l):
            if re.match('// Leaf:',l): continue
            o.append(l)
    return o
defs='''FABLE_RETAIL_CODA_OUTPUT_CONFIG
FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator new[] / delete[]
FABLE_RETAIL_PASS22_CCODA3D_CREATE
FABLE_RETAIL_CCODACONTEXT_PROCESS
FABLE_RETAIL_CCODACONTEXT_SETERROR
FABLE_RETAIL_CCODACONTEXT_SETERROR_CALL   // no body from the header: SetError is defined here
FABLE_RETAIL_CCODACONTEXT_CREATE2D
FABLE_RETAIL_CCODACONTEXT_CREATE3D
FABLE_RETAIL_CCODACONTEXT_LISTENERS
FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
FABLE_RETAIL_CCODACONTEXT_LIFETIME
FABLE_RETAIL_CCODAOBJECTLIST_API
FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
FABLE_RETAIL_CCODAOBJECT_CTOR
FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW   // the vector deleting destructors free the array with CodaFree 0x00C3C370
FABLE_RETAIL_CCODALISTENER_LIFETIME
FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
FABLE_RETAIL_CCODASOURCE_EAX
FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
FABLE_RETAIL_CCODA2DSOURCE_EFFECTIVEGAIN
FABLE_RETAIL_CCODA2DSOURCE_FILTERS
FABLE_RETAIL_CCODA2DSOURCE_ALLOCATEVOICE   // the slots of the class table
FABLE_RETAIL_CCODA3DSOURCE_IMPLICIT_CTOR
FABLE_RETAIL_CCODA3DSOURCE_EFFECTIVEGAIN
FABLE_RETAIL_CCODA3DSOURCE_FILTERS
FABLE_RETAIL_CCODA3DSOURCE_ALLOCATEVOICE   // the nine slots of the class table 0x012B5AB0
FABLE_RETAIL_CSALPLATFORM_REVERB_EAX
FABLE_RETAIL_CCODAEAX_LIFETIME'''.split('\n')
inc='CCodaContext CCodaObject CCoda2DSource CCoda3DSource CodaCaps CCodaListener CodaEnvironment CCodaEAX CSalPlatform'.split()
L={a:re.search('// Leaf: (.*)',T[a][1]).group(1) for a in U}; L['00c3d090']='?SetError@CCodaContext@@QAEXH@Z'
t='''// CCodaContext::Create [0x00C3DFD0] -- create the platform and each requested static source/listener/environment resource array.
// Leaf: %s
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3DFD0, 642 bytes, `ret 8`.
//
// Unit: the eight functions of GameCODA 2.10's CodaContext.cpp from 0x00C3D090 to 0x00C3E252, in the order of Fable.exe; the rows of the other seven include
// this file. Names: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj (one source).
// CCodaContext::SetError 0x00C3D090 is an ordinary function. The seven behind it expand it, because its body stands before them in the same file; the callers in
// the other files of the library call it.
'''%L['00c3dfd0']+''.join('#define %s\n'%d for d in defs)+''.join('#include "engine/%s.h"\n'%i for i in inc)+'''
FABLE_STATIC_ASSERT(sizeof(CCodaContext)==168);
FABLE_STATIC_ASSERT(sizeof(CCodaSource)==252);
FABLE_STATIC_ASSERT(sizeof(CCoda2DSource)==444);
FABLE_STATIC_ASSERT(sizeof(CCoda3DSource)==476);

// 0x00C3D090, 35 bytes: keep the first error of the library in CODA_Error 0x0143BB48 and hand it to the callback.
void CCodaContext::SetError(int error)
{
    if (CODA_Error == 0) {
        CODA_Error = error;
        if (m_pfnErrorCallback)
            m_pfnErrorCallback(error);
    }
}

// 0x00C3DA00
'''+fn('00c3da00','bool CCodaContext::SetOutput')+'\n// 0x00C3DA60\n'+fn('00c3da60','CCoda2DSource* CCodaContext::')+'\n// 0x00C3DB80\n'+fn('00c3db80','CCoda3DSource* CCodaContext::')\
 +'\n// 0x00C3DCD0\n'+fn('00c3dcd0','CCodaListener* CCodaContext::')+'\n// 0x00C3DDE0\n'+fn('00c3dde0','CCodaEnvironment* CCodaContext::')+'\n// 0x00C3DF10\n'+fn('00c3df10','CCodaEAX* CCodaContext::')\
 +'\n// 0x00C3DFD0; its arrays make the compiler write the vector deleting destructors 0x00C3D8B0 0x00C3D910 0x00C3D9A0 0x00C3D0F0.\n'+fn('00c3dfd0','bool CCodaContext::Create(')
wr(T['00c3dfd0'][0],t)
H={'00c3d090':['''// CCodaContext::SetError(int error) -- keep the first error of the sound library in CODA_Error 0x0143BB48 and hand it to the error callback (+0x7c)''','''// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D090, 35 bytes, thiscall, `ret 4`.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj (one source); every caller passes CODA 0x0143BB58 and an error number.'''],
'00c3da00':['// CCodaContext::SetOutputConfig(COUTPUTCONFIG config, int speakerSeparation) -- set the speaker layout of the platform and mark the context for an update','// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3DA00, 86 bytes, thiscall, `ret 8`.'],
'00c3da60':['// CCodaContext::Create2DSource(unsigned int) -- take a 2D source from the pool or allocate one','// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3DA60, 282 bytes, thiscall, `ret 4`.']}
for a in U[:-1]:
    if a in H: h=H[a]
    else:
        n=notes(a,0); h=[n[0],'\n'.join(n[1:])]
    wr(T[a][0],h[0]+'\n// Leaf: '+L[a]+'\n// Flags: /EHsc\n'+h[1]+'\n// Option S thin row: the unit is the row of CCodaContext::Create 0x00C3DFD0.\n#include "../src/compiled/00/c3/%s"\n'%T['00c3dfd0'][0].split('/')[-1])
open(D+'rows','w').write('00c3dfd0\n')
# the two headers: both groups of switches may now be on in one file
I='rebuild/include/engine/'; os.makedirs(D+I,exist_ok=True); RD=lambda h:open(R+'include/engine/'+h,encoding='latin1').read()
def cut(t,a,b): assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
o='#ifdef FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE\n'
t=cut(RD('CCodaListener.h'),o,'#if defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) && !defined(FABLE_RETAIL_CCODALISTENER_LIFETIME)   // the unit of CodaContext.cpp, row 0x00C3DFD0, has both\n'); open(D+I+'CCodaListener.h','w',encoding='latin1').write(t)
t=cut(RD('CodaEnvironment.h'),o,'#if defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) && !defined(FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME)   // the unit of CodaContext.cpp, row 0x00C3DFD0, has both\n')
t=cut(t,''' void Commit();
#endif
private:
 static unsigned int m_ffSourceCommit;
public:
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_PROCESS
''',''' void Commit();
private:
 static unsigned int m_ffSourceCommit;
public:
#endif
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_PROCESS
'''); open(D+I+'CodaEnvironment.h','w',encoding='latin1').write(t)
