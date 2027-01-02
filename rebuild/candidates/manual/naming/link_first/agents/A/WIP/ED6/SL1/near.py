import glob,sys; W=__import__('os').environ['W']+'/rebuild/'; V=sys.argv[1]
for a in ('0089a510','0089a880'):
    f=glob.glob(W+'src/compiled/00/89/*_%s.cpp'%a)[0]; s=__import__('subprocess').run(['git','-C',W,'show','HEAD:./'+f[len(W):]],capture_output=True,text=True).stdout
    i=s.index("class CScriptThing : public CBaseClass"); j=s.index("template <class T> FABLE_FORCEINLINE void _Destroy("); k=s.index('#include "engine/CBaseClass.h"')
    s=s[:k]+"""#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_EQUAL         // operator== (0x008AAE20) in place: the call of slot 78 IsEqualTo
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() { }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() { }
// NF326 one-definition respell: the body in the shape of the self row 0x004AA980 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
inline const C3DVector& CScriptThing::GetPos() const { CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
"""+s[j:]
    s=s.replace("#define FABLE_RETAIL_NSCRIPT\n#include \"engine/CGameScriptInterface.h\"","#include \"engine/CGameScriptInterface.h\"")
    L=[l for l in s.split('\n') if 'CScriptThing* fromItem = from.PImp.Data;' in l and not l.startswith('//')]; assert len(L)==1
    if V=='eq': s=s.replace(L[0]+'\n','').replace('!thing.PImp.Data->IsSameThing(fromItem)','!(thing == from)')
    if V=='ref': s=s.replace(L[0],L[0].replace('CScriptThing* fromItem = from.PImp.Data;','const CScriptThing& fromItem = from;')).replace('!thing.PImp.Data->IsSameThing(fromItem)','!(thing == fromItem)')
    if V=='ne': s=s.replace(L[0]+'\n','').replace('!thing.PImp.Data->IsSameThing(fromItem)','thing != from')
    open(f,'w').write(s)
