# mksrc2.py : sources of the camera-mode rows on the shared headers
import re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_h/'; C=S+'lanes/CB2/r/C_CAMTAB_1/'
fs={re.search(r'_([0-9a-f]{8})\.cpp$',l)[1]:l for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.splitlines() if re.search(r'_[0-9a-f]{8}\.cpp$',l)}
DEF='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
'''
def head(a):
    out=[]
    for l in open(W+fs[a],encoding='latin-1').read().replace('\r\n','\n').split('\n'):
        if not l.startswith('//'): break
        out.append(l)
    return out
B={}
CT='CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def'
def row(a,hdr,body,defs='',leaf=None):
    h=head(a)
    if leaf:
        h=[l for l in h if not l.startswith('// Leaf:')]; h.insert(1,'// Leaf: '+leaf)
    B[a]='\n'.join(h)+'\n'+DEF+defs+f'#include "engine/NCameraModes_{hdr}.h"\n'+body
P2='AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@'
row('0056e0e0','CBase','''
NCameraModes::CBase::~CBase()
{
}
''','#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL\n')
row('0056e2d0','CCameraPointModeBase','''
NCameraModes::CCameraPointModeBase::~CCameraPointModeBase()
{
}
''')
row('0056e2f0','CCameraPointModeBase',f'''
namespace {{
// Scaffolding, not retail: with this explicit call the compiler emits ~CCameraPointModeBase and expands it in the deleting destructor.
// The destructor is protected, so the call stands in a derived class. Internal to this file; never called.
struct CReference : NCameraModes::CCameraPointModeBase {{ static void ReferenceDestructor(CReference& a); }};
void CReference::ReferenceDestructor(CReference& a) {{ a.CCameraPointModeBase::~CCameraPointModeBase(); }}
}}
''','#define FABLE_RETAIL_NCAMERAMODES_CCAMERAPOINTMODEBASE_DTOR_INLINE\n')
for a,n in (('0056e3e0','CSnapToPoint'),('0069df50','CFixedDolly')):
    row(a,n,f'''
namespace {{
// Scaffolding, not retail: with this explicit call the compiler emits ~{n} and expands it in the deleting destructor.
// Internal to this file; never called.
void ReferenceDestructor(NCameraModes::{n}* a) {{ a->NCameraModes::{n}::~{n}(); }}
}}
''')
for a,n in (('0069de30','CStringAndCage'),('008733d0','CSACCombat')):
    row(a,n,f'''
NCameraModes::{n}::{n}({CT}, float string_length,
    float cage_radius, float height_offset, bool auto_go_behind, float auto_go_behind_time, float default_fov)
    : CStringAndCageBase(cam_man, cam_mode_def, string_length, cage_radius, height_offset), AutoGoBehind(auto_go_behind),
      AutoGoBehindTime(auto_go_behind_time)
{{
    DefaultFOV = default_fov;
}}
''',leaf=f'??0{n}@NCameraModes@@QAE@{P2}MMM_NMM@Z')
row('0069dfe0','CScriptedControl',f'''
namespace {{
// Scaffolding, not retail: Fable.exe has the constructor of the class body out of line here; this call, with inlining off, makes the compiler emit it.
// Internal to this file; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(CGameCameraManager& a0, const CDefPointer<const CCameraModeDef>& a1, CCountedPointer<NCameraModes::CScriptModuleBase>& a2)
{{
    return new NCameraModes::CScriptedControl(a0, a1, a2);
}}
#pragma inline_depth()
}}
''','#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR\n')
for a,n in (('00873200','CZTargetNew'),('008738f0','CFirstPerson')):
    row(a,n,f'''
NCameraModes::CBase* NCameraModes::{n}::{n}Init::Alloc({CT}) const
{{
    return new {n}(cam_man, cam_mode_def);
}}
''')
row('00873a10','CSimplePointBase',f'''
namespace {{
struct CSimplePoint : NCameraModes::CSimplePointBase {{
    CSimplePoint({CT}, const C3DVector& p, const C3DVector& l, bool a)
        : CSimplePointBase(cam_man, cam_mode_def, p, l, a) {{}}
    virtual NCameraModes::EMode GetModeType() const;
}};
#pragma inline_depth(0)
// Scaffolding, not retail: the class is abstract, so a derived class's constructor calls its constructor. Internal to this file; never called.
void* ReferenceConstructor({CT}, const C3DVector& p, const C3DVector& l, bool a)
{{
    return new CSimplePoint(cam_man, cam_mode_def, p, l, a);
}}
#pragma inline_depth()
}}
''','#define FABLE_RETAIL_NCAMERAMODES_CSIMPLEPOINTBASE_CTOR_INLINE\n')
row('00874e00','CPCMouseLook',f'''
NCameraModes::CPCMouseLook::CPCMouseLook({CT})
    : CBase(cam_man, cam_mode_def)
{{
    StateCurrent.RecentreTimer = -1;
}}
''')
row('00879620','CProjectileWeapon',f'''
NCameraModes::CProjectileWeapon::CProjectileWeapon({CT},
                                                   float max_zoom_in_fov, float min_zoom_in_fov)
    : CBase(cam_man, cam_mode_def), ShotFiredTimer(-1), Finished(false), MaxZoomInFOV(max_zoom_in_fov), MinZoomInFOV(min_zoom_in_fov)
{{
}}
''')
for a,t in B.items(): open(C+'e/%s.cpp'%a,'w',encoding='latin-1').write(t)
print(' '.join(B))
