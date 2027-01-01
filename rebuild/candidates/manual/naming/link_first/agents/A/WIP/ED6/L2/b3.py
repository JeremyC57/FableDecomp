"""b2.py DIR : group B: the seven rows with the switch FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY of stlport/fable_map.h"""
import os,sys,glob,re
S=os.environ['S']; R=S+'/lanes/ED2/snap/'; D=sys.argv[1].rstrip('/')+'/'; rows='00d11930 00d2d930 00d4dea0 00d52e90 00d58490 00d5ae70 00d5e0c0'.split()
Z='FABLE_RETAIL_STLP_PAIR_SCRIPTEDTHINGBASE_DTOR_DECL_ONLY'
def w(p,t): os.makedirs(os.path.dirname(D+p),exist_ok=True); open(D+p,'w').write(t)
p='rebuild/include/engine/CScriptGameResourceObjectScriptedThingBase.h'; t=open(R+p).read(); i=t.index('class CScriptGameResourceObjectScriptedThingBase {'); i=t.rindex('\n#else',0,i)+1
new='''#ifdef %s
// Per-TU opt-in (rows 0x00D2D930 and 0x00D52E90, which call ~pair themselves): the element of the scripts' resource maps. Fable.exe has one
// ~pair, 0x00CD27B4 (19 bytes, size code, calls 0x007E74D0); with the implicit one in sight the rows write a 78-byte copy. Same members, the destructor only declared.
// The includer has std::pair (stlport/fable_containers.h) and CCharString before this header.
namespace std {
template<> struct pair<const CCharString,CScriptGameResourceObjectScriptedThingBase> {
    typedef const CCharString first_type;
    typedef CScriptGameResourceObjectScriptedThingBase second_type;
    const CCharString first;
    CScriptGameResourceObjectScriptedThingBase second;
    pair():first(CCharString()),second(CScriptGameResourceObjectScriptedThingBase()){}
    pair(const CCharString& a,const CScriptGameResourceObjectScriptedThingBase& b):first(a),second(b) { }
    pair(const pair& p):first(p.first),second(p.second) { }
    template<class U1,class U2> pair(const pair<U1,U2>& p):first(p.first),second(p.second){}
    ~pair();                                                                 // 0x00CD27B4
};
}
#endif
'''%Z
t=t[:i]+new+t[i:]; w(p,t)
C='// Used copies: the _M_erase of the map<CCharString,CScriptGameResourceObjectScriptedThingBase> is declared only; the row calls the one _M_erase of Fable.exe, 0x00CD344A, which calls ~pair 0x00CD27B4.\n'
for a in rows:
    q=glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(R):]; t=open(R+q).read(); k='#define FABLE_RETAIL_STLP_MAP\n'; assert t.count(k)==1,a; t=t.replace(k,C+k+'#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY\n'); 
    if a in('00d2d930','00d52e90'):
        k='#include "engine/CScriptGameResourceObjectScriptedThingBase.h"\n'; assert t.count(k)==1; c='#include "stlport/fable_containers.h"\n'; t=t.replace(k,('' if c in t[:t.index(k)] else c)+'#define %s\n'%Z+k)
    w(q,t)
open(D+'rows','w').write('\n'.join(rows)+'\n')
