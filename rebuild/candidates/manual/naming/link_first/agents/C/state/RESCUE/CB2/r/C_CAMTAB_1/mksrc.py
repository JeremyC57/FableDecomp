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
namespace {
// Scaffolding, not retail: Fable.exe has the constructor of the class body out of line here; this call, with inlining off, makes the compiler emit it.
// Internal to this file; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(const C3DVector& a0, const C3DVector& a1) { return new NCameraModes::CScriptModuleGoToLookAt(a0, a1); }
#pragma inline_depth()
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
''','#define FABLE_RETAIL_CTHING\n#include "engine/CThing.h"\n#include "engine/CWorld.h"\n')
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
''','#define FABLE_RETAIL_CTHING\n#include "engine/CThing.h"\n#include "engine/CWorld.h"\n')
row('00852710','Spline','''
NCameraModes::CScriptModuleSpline::CScriptModuleSpline(long node_to_start_on, long node_to_end_on)
    : Index(0.0f), CurrentSplineFOV(0.2f), CurrentSplineRollAngle(0.0f), ReallyFinished(false), FinishedSpline(false),
      NodeToStartOn(node_to_start_on), NodeToEndOn(node_to_end_on)
{
}
''','#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULESPLINE\n','engine/NCameraModes_CScriptModuleBase.h')
row('008530b0','OpenChest','''
// One file, as in both PDBs (cm_scripting_controls.obj): the base's constructor and the three that expand it.
NCameraModes::CScriptModuleSelfTerminateBase::CScriptModuleSelfTerminateBase(long duration)   // 0x00852490
    : WFDuration(duration)
{
    EndFrame = CWorld::GetFrame() + WFDuration;
}

NCameraModes::CScriptModuleOpenChest::CScriptModuleOpenChest(const CThing& creature, const CThing& chest, long duration)   // 0x008530B0
    : CScriptModuleSelfTerminateBase(duration), PCreature(&creature), PChest(&chest)
{
}

NCameraModes::CScriptModuleUseLamp::CScriptModuleUseLamp(const CThing& creature, const CThing& lamp, long duration)   // 0x00853120
    : CScriptModuleSelfTerminateBase(duration), PCreature(&creature), PLamp(&lamp)
{
}

NCameraModes::CScriptModuleOpenGate::CScriptModuleOpenGate(const CThing& gate, long duration)   // 0x00853190
    : CScriptModuleSelfTerminateBase(duration), PGate(&gate)
{
}
''','''#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CWorld.h"
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULEOPENGATE_PASS26
#include "engine/NCameraModes_CScriptModuleUseLamp.h"
#include "engine/NCameraModes_CScriptModuleOpenGate.h"
''')
row('007ab450','CameraOnAStick','''
NCameraModes::CScriptModuleCameraOnAStick::CScriptModuleCameraOnAStick(CThing* thing, const C3DVector& local_rel, const C3DVector& rel_vector)
    : Thing(thing), LocalRel(local_rel), RelVector(rel_vector)
{
}
''')
row('008aae80','Dolly','''
namespace {
// Scaffolding, not retail: Fable.exe has the constructor of the class body out of line here; this call, with inlining off, makes the compiler emit it.
// Internal to this file; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(const C3DVector& a0, const C3DVector& a1, float& a2) { return new NCameraModes::CScriptModuleDolly(a0, a1, a2); }
#pragma inline_depth()
}
''')
row('008aaef0','DollyThing','''
namespace {
// Scaffolding, not retail: Fable.exe has the constructor of the class body out of line here; this call, with inlining off, makes the compiler emit it.
// Internal to this file; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(CThing* a0, const C3DVector& a1, float& a2) { return new NCameraModes::CScriptModuleDollyThing(a0, a1, a2); }
#pragma inline_depth()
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
