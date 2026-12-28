from s8 import *
C=[(k,'i') for k in('constr','itinc','itdec','crnode','insert','iu1','iu2','mfind1')]
M=['STLP_LESS_CCHARSTRING_SIZE_BODY','STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27','CCHARSTRING_FORCEINLINE_LESS','CCHARSTRING_LESS_INLINE','STLP_CUISTATE_MAP_OWNERS_PASS28','STLP_TREE_BOUNDS_OUTOFLINE']
if __name__=='__main__':
    b=add(M); D='#pragma optimize("s", on)\ntemplate<> inline CCountedPointer<NUISystem::CComponent>::~CCountedPointer() { ReleaseData(); }\n#pragma optimize("", on)\n'
    ok,d,l=q2([('mfind','n')]+C,b); show(d)
    b2=b.replace('using namespace NUISystem;',D+'using namespace NUISystem;'); ok,d,l=q2([('mfind','n')]+C,b2); show(d)
    b3='#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N\n'+b2; ok,d,l=q2([('mfind','n')]+C,b3); show(d)
    b4='#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL\n'+b2; ok,d,l=q2([('mfind','n')]+C,b4); show(d)
    CS='''namespace NUISystem {
#pragma optimize("y",off)
#pragma optimize("s",on)
inline CUIState::CUIState(const CUIState& other)
    : StateChangeFlag(other.StateChangeFlag), StateChangeType(other.StateChangeType), Position(other.Position),
      Zoom(other.Zoom), Colour(other.Colour), UpdateTime(other.UpdateTime), LinearChange(other.LinearChange)
{
}
#pragma optimize("",on)
}
'''
    b5=b2.replace('#define FABLE_RETAIL_CUISTATE_IMPLICIT_COPY\n','').replace(D,CS+D); ok,d,l=q2([('mfind','n')]+C,b5); show(d)
