# mkhdr.py : shared headers of the script camera modules (from wt_cb2_h's headers + the switch FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS)
import os
S='/tmp/claude-0/s/912842151751/scratchpad/'; H=S+'wt_cb2_h/rebuild/include/engine/'; O=S+'lanes/CB2/r/C_CAMTAB_1/inc/engine/'
rd=lambda n:open(H+n,encoding='latin-1',newline='').read()
def wr(n,t): open(O+n,'w',encoding='latin-1',newline='').write(t)
def rep(t,a,b):
    assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
SW='FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS'
b=rd('NCameraModes_CScriptModuleBase.h')
b=rep(b,'''    virtual ~CScriptModuleBase();                                 // slot 0
''',f'''#ifdef {SW}
    // Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a class table of the script camera modules): the constructor, out of line at
    // 0x005ED070, and the destructor with its body, as the pick-any home 0x005ED120 has it (Ego_r.pdb, FableWin.pdb: both user-written).
    CScriptModuleBase();                                          // 0x005ED070
    virtual ~CScriptModuleBase() {{ POwner = 0; PCameraManager = 0; }}   // slot 0, 0x005ED120
    void SetCutOutOverride(bool cut_out) {{ CutOutOverride = cut_out; }}   // both FableWin.pdb, inline in retail (0x00715A70)
    void SetFOVOverride(float fov) {{ FOVOverride = fov; }}
#else
    virtual ~CScriptModuleBase();                                 // slot 0
#endif
''')
b=rep(b,'''class CScriptModuleSelfTerminateBase : public CScriptModuleBase {
public:
''',f'''class CScriptModuleSelfTerminateBase : public CScriptModuleBase {{
public:
#ifdef {SW}
    CScriptModuleSelfTerminateBase(long duration);                // 0x00852490
#endif
''')
b=rep(b,'''    virtual ~CScriptModuleSpline();
''',f'''#ifndef {SW}   // compiler-generated in both PDBs
    virtual ~CScriptModuleSpline();
#endif
''')
wr('NCameraModes_CScriptModuleBase.h',b)
for n,m in (('OpenChest','chest'),('UseLamp','lamp')):
    t=rd(f'NCameraModes_CScriptModule{n}.h')
    t=rep(t,f'''class CScriptModule{n} : public CScriptModuleSelfTerminateBase {{
public:
''',f'''class CScriptModule{n} : public CScriptModuleSelfTerminateBase {{
public:
#ifdef {SW}
    CScriptModule{n}(const CThing& creature, const CThing& {m}, long duration);   // {'0x008530B0' if n=='OpenChest' else '0x00853120'}
#endif
'''); wr(f'NCameraModes_CScriptModule{n}.h',t)
t=rd('NCameraModes_CScriptModuleOpenGate.h')
t=rep(t,'''class CScriptModuleOpenGate : public CScriptModuleSelfTerminateBase {
protected:
''',f'''class CScriptModuleOpenGate : public CScriptModuleSelfTerminateBase {{
#ifdef {SW}
public:
    CScriptModuleOpenGate(const CThing& gate, long duration);     // 0x00853190
    virtual void Update();                                        // slot 1, 0x008531E0
    virtual bool IsShortenOnOcclusion() const;                    // slot 3, 0x00854570
#endif
protected:
'''); wr('NCameraModes_CScriptModuleOpenGate.h',t)
def new(n,doc,body,size,base='CScriptModuleBase',inc='NCameraModes_CScriptModuleBase.h'):
    g='FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULE'+n.upper()+'_H'
    wr(f'NCameraModes_CScriptModule{n}.h',f'''#ifndef {g}
#define {g}
// NCameraModes::CScriptModule{n} (kit C_CAMTAB_1, new header): members, access and offsets from the class record of Ego_r.pdb
// (size {hex(size)}); {doc}
#include "engine/{inc}"
namespace NCameraModes {{
class CScriptModule{n} : public {base} {{
{body}    friend struct CScriptModule{n}Layout;
}};
struct CScriptModule{n}Layout {{
    FABLE_STATIC_ASSERT(sizeof(CScriptModule{n}) == {hex(size)});
}};
}}
#endif
''')
new('GoToLookInDirection','class table 0x01255F9C.','''public:
    CScriptModuleGoToLookInDirection(const C3DVector& go_to, const C3DVector& look_direction);   // 0x005ED190
    virtual void Update();                                        // slot 1, 0x00851E70
private:
    C3DVector GoTo;                                               // +0x4C
    C3DVector LookDirection;                                      // +0x58
''',0x64)
new('TavernGame','class table 0x01255FC4.','''public:
    CScriptModuleTavernGame(const C3DVector& go_to, const C3DVector& look_direction);   // 0x005ED240
    virtual bool GetModuleFOV(float& fov) const;                  // slot 5, 0x005ED260
''',0x64,'CScriptModuleGoToLookInDirection','NCameraModes_CScriptModuleGoToLookInDirection.h')
new('GoToLookAt','class table 0x012657D8.','''public:
    CScriptModuleGoToLookAt(const C3DVector& go_to, const CThing& thing);        // 0x00852D10
    CScriptModuleGoToLookAt(const C3DVector& go_to, const C3DVector& look_at) : GoTo(go_to), LookAt(look_at) {}   // 0x007187C0; in the class: FableWin.pdb has it in tc_scripted_control.obj
    virtual void Update();                                        // slot 1, 0x008534F0
private:
    CIntelligentPointer<const CThing> PThing;                     // +0x4C
    C3DVector                         GoTo;                       // +0x54
    C3DVector                         LookAt;                     // +0x60
''',0x6c)
new('TransitionBetweenPoints','class table 0x012759F4.','''public:
    CScriptModuleTransitionBetweenPoints(const CThing& thing, const C3DVector& start_look_at, const C3DVector& end_look_at, long frames,
                                         float fov);              // 0x00852D90
    CScriptModuleTransitionBetweenPoints(const C3DVector& start_pos, const C3DVector& end_pos, const C3DVector& start_look_at,
                                         const C3DVector& end_look_at, long frames, float fov);   // 0x00852510
    CScriptModuleTransitionBetweenPoints(const C3DVector& pos, const C3DVector& start_look_at, const C3DVector& end_look_at, long frames,
                                         float fov);              // 0x008524C0
    virtual void Update();                                        // slot 1, 0x00853580
    virtual bool IsFinished() const;                              // slot 2, 0x00852090
    virtual bool GetModuleFOV(float& fov) const;                  // slot 5, 0x00854340
protected:
    virtual void OnInitLeaf();                                    // slot 8, 0x00852040
private:
    void SetUpTransitionCamera(const C3DVector& start_pos, const C3DVector& end_pos, const C3DVector& start_look_at,
                               const C3DVector& end_look_at, long frames, float fov);   // 0x00851ED0
    CIntelligentPointer<const CThing> PThing;                     // +0x4C
    C3DVector                         Increment;                  // +0x54
    C3DVector                         LookAtIncrement;            // +0x60
    C3DVector                         LookAtPos;                  // +0x6C
    C3DVector                         StartPos;                   // +0x78
    long                              EndFrame;                   // +0x84
    float                             FOV;                        // +0x88
    bool                              PreventSelfTermination;     // +0x8C
''',0x90)
new('FullTransition','class table 0x01275A44.','''public:
    CScriptModuleFullTransition(const C3DVector& start_look_at, const C3DVector& start_pos, const C3DVector& end_look_at,
                                const C3DVector& end_pos, long frames);   // 0x008525F0
    virtual void Update();                                        // slot 1, 0x00852220
    virtual void OnInitLeaf();                                    // slot 8, 0x008521E0 (public in both PDBs)
private:
    C3DVector IncrementForLookAtPoints;                           // +0x4C
    C3DVector Increment;                                          // +0x58
    C3DVector LookAtPos;                                          // +0x64
    C3DVector StartPos;                                           // +0x70
    long      EndFrame;                                           // +0x7C
''',0x80)
new('Dolly','class table 0x01278160.','''public:
    CScriptModuleDolly(const C3DVector& pos_around, const C3DVector& dolly_vector, float& time_for_360_turn)
        : PosAround(pos_around), DollyVector(dolly_vector), TimeFor360Turn(time_for_360_turn) {}   // 0x008AAE80; in the class: FableWin.pdb has it in game_script_interface_actions.obj
    virtual void Update();                                        // slot 1, 0x008522B0
private:
    C3DVector PosAround;                                          // +0x4C
    C3DVector DollyVector;                                        // +0x58
    float     TimeFor360Turn;                                     // +0x64
''',0x68)
new('DollyThing','class table 0x01278188.','''public:
    CScriptModuleDollyThing(CThing* thing, const C3DVector& dolly_vector, float& time_for_360_turn)
        : RotThing(thing), DollyVector(dolly_vector), TimeFor360Turn(time_for_360_turn) {}   // 0x008AAEF0; in the class: FableWin.pdb has it in game_script_interface_actions.obj
    virtual void Update();                                        // slot 1, 0x00852350
private:
    CThing*   RotThing;                                           // +0x4C
    C3DVector DollyVector;                                        // +0x50
    float     TimeFor360Turn;                                     // +0x5C
''',0x60)
new('CameraOnAStick','class table 0x0126CF04.','''public:
    CScriptModuleCameraOnAStick(CThing* thing, const C3DVector& local_rel, const C3DVector& rel_vector);   // 0x007AB450
    virtual void Update();                                        // slot 1, 0x00852400
    virtual bool ResetCameraOnEnd() const;                        // slot 7, 0x007AB4A0
private:
    CThing*   Thing;                                              // +0x4C
    C3DVector LocalRel;                                           // +0x50
    C3DVector RelVector;                                          // +0x5C
''',0x68)
