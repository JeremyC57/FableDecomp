# mksrc.py : sources of the script-module rows on the shared headers (r/C_CAMTAB_1/e); comments of HEAD kept except lines on the local model
import re,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_h/'; C=S+'lanes/CB2/r/C_CAMTAB_1/'
fs={re.search(r'_([0-9a-f]{8})\.cpp$',l)[1]:l for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.splitlines() if re.search(r'_[0-9a-f]{8}\.cpp$',l)}
SW='#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS\n'; IP='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n'; K='CScriptModule'
def head(a):
    out=[]; skip=False
    for l in open(W+fs[a],encoding='latin-1').read().replace('\r\n','\n').split('\n'):
        if not l.startswith('//'): break
        if re.match(r"// Naming \(NF4(49|50) gen",l): skip=True; continue
        if skip and l.startswith('//   '): continue
        skip=False; out.append(l)
    return out
F={'NF':'x'}
B={}
def row(a,name,body,defs='',inc=None,leaf=None):
    h=head(a); inc=inc or f'engine/NCameraModes_{K}{name}.h'
    if leaf: h=[('// Leaf: '+leaf if l.startswith('// Leaf:') else l) for l in h]; 
    if leaf and not any(l.startswith('// Leaf:') for l in h): h.insert(1,'// Leaf: '+leaf)
    B[a]='\n'.join(h)+'\n'+IP+SW+defs+f'#include "{inc}"\n'+body
row('005ed070','Base','''
NCameraModes::CScriptModuleBase::CScriptModuleBase()
    : CoordOrigin(0.0f, 0.0f, 0.0f), CoordAxis(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(1.0f, 0.0f, 0.0f)),
      POwner(0), PCameraManager(0), SelfTerminate(false), ShortenOnCollision(false), CutOutOverride(-1), FOVOverride(-1.0f)
{
}
''','#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_CRIGHTHANDEDSET\n#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE\n')
row('005ed190','GoToLookInDirection','''
NCameraModes::CScriptModuleGoToLookInDirection::CScriptModuleGoToLookInDirection(const C3DVector& go_to, const C3DVector& look_direction)
    : GoTo(go_to), LookDirection(look_direction)
{
    LookDirection /= LookDirection.GetMagnitude();
}
''','#define FABLE_RETAIL_C3DVECTOR\n')
row('005ed240','TavernGame','''
NCameraModes::CScriptModuleTavernGame::CScriptModuleTavernGame(const C3DVector& go_to, const C3DVector& look_direction)
    : CScriptModuleGoToLookInDirection(go_to, look_direction)
{
}
''')
row('007187c0','GoToLookAt','''
NCameraModes::CScriptModuleGoToLookAt::CScriptModuleGoToLookAt(const C3DVector& go_to, const C3DVector& look_at)
    : GoTo(go_to), LookAt(look_at)
{
}
''')
row('00852d10','GoToLookAt','''
NCameraModes::CScriptModuleGoToLookAt::CScriptModuleGoToLookAt(const C3DVector& go_to, const CThing& thing)
    : PThing(&thing), GoTo(go_to)
{
    const CThing* target = PThing.Get();
    C3DVector focal = target->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
    LookAt = focal;
}
''','#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS\n#include "engine/CThing.h"\n#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"\n')
row('00852d90','TransitionBetweenPoints','''
NCameraModes::CScriptModuleTransitionBetweenPoints::CScriptModuleTransitionBetweenPoints(const CThing& thing, const C3DVector& start_look_at,
                                                                                         const C3DVector& end_look_at, long frames, float fov)
    : PThing(&thing)
{
    const CThing* target = PThing.Get();
    C3DVector focal = target->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
    SetUpTransitionCamera(focal, focal, start_look_at, end_look_at, frames, fov);
}
''','#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS\n#include "engine/CThing.h"\n#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"\n')
row('008524c0','TransitionBetweenPoints','''
NCameraModes::CScriptModuleTransitionBetweenPoints::CScriptModuleTransitionBetweenPoints(const C3DVector& pos, const C3DVector& start_look_at,
                                                                                         const C3DVector& end_look_at, long frames, float fov)
{
    SetUpTransitionCamera(pos, pos, start_look_at, end_look_at, frames, fov);
}
''')
row('00852510','TransitionBetweenPoints','''
NCameraModes::CScriptModuleTransitionBetweenPoints::CScriptModuleTransitionBetweenPoints(const C3DVector& start_pos, const C3DVector& end_pos,
                                                                                         const C3DVector& start_look_at,
                                                                                         const C3DVector& end_look_at, long frames, float fov)
{
    SetUpTransitionCamera(start_pos, end_pos, start_look_at, end_look_at, frames, fov);
}
''')
row('00852560','FOVZoom','''
NCameraModes::CScriptModuleFOVZoom::CScriptModuleFOVZoom(const C3DVector& look_at_pos, const C3DVector& start_pos, const C3DVector& end_pos,
                                                         float fraction_of_fov_to_reach, long world_frames, bool shortenonocclusion)
    : LookAtPos(look_at_pos), FOVFraction(fraction_of_fov_to_reach), StartPos(start_pos), ShortenOnOcclusion(shortenonocclusion),
      ResetCamera(true)
{
    WorldFrames = world_frames ? world_frames : 15;
    CalculateIncrementVector(start_pos, end_pos, WorldFrames);
    EndFrame = CWorld::GetFrame() + world_frames;
}
''')
row('008525f0','FullTransition','''
NCameraModes::CScriptModuleFullTransition::CScriptModuleFullTransition(const C3DVector& start_look_at, const C3DVector& start_pos,
                                                                       const C3DVector& end_look_at, const C3DVector& end_pos, long frames)
    : LookAtPos(start_look_at), StartPos(start_pos)
{
    long count = frames ? frames : 15;
    Increment = (end_pos - start_pos) / (float)count;
    IncrementForLookAtPoints = (end_look_at - start_look_at) / (float)count;
    EndFrame = CWorld::GetFrame() + frames;
}
''')
row('00852710','Spline','''
NCameraModes::CScriptModuleSpline::CScriptModuleSpline(long node_to_start_on, long node_to_end_on)
    : Index(0.0f), CurrentSplineFOV(0.2f), CurrentSplineRollAngle(0.0f), ReallyFinished(false), FinishedSpline(false),
      NodeToStartOn(node_to_start_on), NodeToEndOn(node_to_end_on)
{
}
''','#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULESPLINE\n','engine/NCameraModes_CScriptModuleBase.h')
row('008530b0','OpenChest','''
NCameraModes::CScriptModuleOpenChest::CScriptModuleOpenChest(const CThing& creature, const CThing& chest, long duration)
    : CScriptModuleSelfTerminateBase(duration), PCreature(&creature), PChest(&chest)
{
}
''','#define FABLE_RETAIL_CTHING\n#include "engine/CThing.h"\n')
row('00853120','UseLamp','''
NCameraModes::CScriptModuleUseLamp::CScriptModuleUseLamp(const CThing& creature, const CThing& lamp, long duration)
    : CScriptModuleSelfTerminateBase(duration), PCreature(&creature), PLamp(&lamp)
{
}
''','#define FABLE_RETAIL_CTHING\n#include "engine/CThing.h"\n')
row('00853190','OpenGate','''
NCameraModes::CScriptModuleOpenGate::CScriptModuleOpenGate(const CThing& gate, long duration)
    : CScriptModuleSelfTerminateBase(duration), PGate(&gate)
{
}
''','#define FABLE_RETAIL_CTHING\n#include "engine/CThing.h"\n#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULEOPENGATE_PASS26\n')
row('007ab450','CameraOnAStick','''
NCameraModes::CScriptModuleCameraOnAStick::CScriptModuleCameraOnAStick(CThing* thing, const C3DVector& local_rel, const C3DVector& rel_vector)
    : Thing(thing), LocalRel(local_rel), RelVector(rel_vector)
{
}
''')
row('008aae80','Dolly','''
NCameraModes::CScriptModuleDolly::CScriptModuleDolly(const C3DVector& pos_around, const C3DVector& dolly_vector, float& time_for_360_turn)
    : PosAround(pos_around), DollyVector(dolly_vector), TimeFor360Turn(time_for_360_turn)
{
}
''')
row('008aaef0','DollyThing','''
NCameraModes::CScriptModuleDollyThing::CScriptModuleDollyThing(CThing* thing, const C3DVector& dolly_vector, float& time_for_360_turn)
    : RotThing(thing), DollyVector(dolly_vector), TimeFor360Turn(time_for_360_turn)
{
}
''')
for a,n in (('005ed070','Base'),('005ed190','GoToLookInDirection'),('00852560','FOVZoom')):
    B[a]+=f'''
namespace {{
// Scaffolding, not retail: with this explicit call the compiler emits ~{K}{n} and expands it in the deleting destructor, as Fable.exe has both.
// Internal to this file; never called.
void ReferenceDestructor(NCameraModes::{K}{n}& a) {{ a.NCameraModes::{K}{n}::~{K}{n}(); }}
}}
'''
for a,t in B.items():
    if os.path.exists(C+'keep/%s'%a): continue
    open(C+'e/%s.cpp'%a,'w',encoding='latin-1').write(t)
print(' '.join(B))
