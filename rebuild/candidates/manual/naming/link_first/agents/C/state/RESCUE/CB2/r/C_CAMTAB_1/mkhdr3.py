# mkhdr3.py : headers of the camera physics leaves (after mkhdr2.py)
S='/tmp/claude-0/s/912842151751/scratchpad/'; H=S+'wt_cb2_h/rebuild/include/engine/'; O=S+'lanes/CB2/r/C_CAMTAB_1/inc/engine/'
def rd(n): return open(H+n,encoding='latin-1',newline='').read()
def wr(n,t): open(O+n,'w',encoding='latin-1',newline='').write(t)
def rep(t,a,b):
    assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
SW='FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR'
AR='CBase& owner, const CGameCameraManager& camera_manager, CPhysicsState& state'
t=rd('NCameraModes_CPhysicsCoordRigid.h')
t=rep(t,'''class CPhysicsCoordModelBase {
public:
 virtual void FrameUpdate();
''',f'''class CPhysicsCoordModelBase {{
public:
#ifdef {SW}
 // Opt-in (kit C_CAMTAB_1, 2026-12-25): the constructor, expanded in the constructors of CPhysicsLeaf (0x00850580, 0x0085C950).
 CPhysicsCoordModelBase({AR}) : LinkedState(state), Owner(owner), CameraManager(camera_manager) {{}}
 virtual void FrameUpdate() = 0; // slot 0: _purecall in the class table 0x01275908
#else
 virtual void FrameUpdate();
#endif
''')
t=rep(t,'''public:virtual void FrameUpdate();
''',f'''public:virtual void FrameUpdate();
#ifdef {SW}
 CPhysicsCoordRigid({AR}) : CPhysicsCoordModelBase(owner, camera_manager, state) {{}}
#endif
''')
wr('NCameraModes_CPhysicsCoordRigid.h',t)
wr('NCameraModes_CPhysicsCoordCartesian.h',f'''#ifndef FABLE_ENGINE_NCAMERAMODES_CPHYSICSCOORDCARTESIAN_H
#define FABLE_ENGINE_NCAMERAMODES_CPHYSICSCOORDCARTESIAN_H
// Retail camera physics class (kit C_CAMTAB_1, 2026-12-25): Ego_r.pdb / FableWin.pdb class record, 16 bytes; class table 0x01275910.
// Needs {SW} (the base constructor).
#include "engine/NCameraModes_CPhysicsCoordRigid.h"
namespace NCameraModes {{
class CPhysicsCoordCartesian : public CPhysicsCoordModelBase {{
public:
    CPhysicsCoordCartesian({AR}) : CPhysicsCoordModelBase(owner, camera_manager, state) {{}}
    virtual void FrameUpdate();                                  // slot 0
}};
}}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CPhysicsCoordCartesian) == 16);
#endif
''')
for n,tab,sl in (('GotoOutsideSimple','0x01275950',['50','70','90','b0','d0','10']),('Rigid','0x01276AC8',['70','90','b0','d0','10','f0'])):
    ad=lambda i:{'GotoOutsideSimple':['0x008FCB50','0x008FCB70','0x008FCB90','0x008FCBB0','0x008FCBD0','0x008FCC10'],'Rigid':['0x008FCD70','0x008FCD90','0x008FCDB0','0x008FCDD0','0x008FCE10','0x008FCDF0']}[n][i]
    body=''.join(f'    virtual C3DVector {m}();{" "*(26-len(m))}// slot {i+2}, {ad(i)}\n' for i,m in enumerate(['DoThingEvasion','DoThemeEvasion','DoGroundEvasion','DoCreatureEvasion','DoAttractToPoint','DoVelocityDamping']))
    wr(f'NCameraModes_CPhysicsForceModel{n}.h',f'''#ifndef FABLE_ENGINE_NCAMERAMODES_CPHYSICSFORCEMODEL{n.upper()}_H
#define FABLE_ENGINE_NCAMERAMODES_CPHYSICSFORCEMODEL{n.upper()}_H
// Retail camera physics class (kit C_CAMTAB_1, 2026-12-25): every virtual function in the order of the Ego_r.pdb / FableWin.pdb class record;
// class table {tab}, 0xAC bytes, no member of its own. Needs FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_DECL_PASS30 (the base constructor).
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
namespace NCameraModes {{
class CPhysicsForceModel{n} : public CPhysicsForceModelBase {{
public:
    CPhysicsForceModel{n}({AR}) : CPhysicsForceModelBase(owner, camera_manager, state) {{}}
{body}}};
}}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CPhysicsForceModel{n}) == 0xac);
#endif
''')
t=rd('NCameraModes_CPhysicsLeaf.h')
t=rep(t,''' virtual ~CPhysicsLeaf();
private:
''',f'''#ifdef {SW}
 virtual ~CPhysicsLeaf() {{}}   // expanded in the deleting destructors 0x00850670 and 0x0085CA40
#else
 virtual ~CPhysicsLeaf();
#endif
private:
''')
t=rep(t,''' NCameraModes::CPhysicsState & GetPhysicsState();
''',f'''#ifdef {SW}
 NCameraModes::CPhysicsState & GetPhysicsState() {{ return GetOwner().GetGoToPhase(); }}
#else
 NCameraModes::CPhysicsState & GetPhysicsState();
#endif
''')
t=rep(t,''' CPhysicsTargetModelGoTo(NCameraModes::CBase & p0, const CGameCameraManager & p1);
''',f'''#ifdef {SW}
 CPhysicsTargetModelGoTo(NCameraModes::CBase & p0, const CGameCameraManager & p1) : CSubComponentBase(p0, p1) {{}}   // 0x0084FCF0, expanded in the leaves
#else
 CPhysicsTargetModelGoTo(NCameraModes::CBase & p0, const CGameCameraManager & p1);
#endif
''')
t=rep(t,''' NCameraModes::CBase & GetOwner();
''',f'''#ifdef {SW}
 NCameraModes::CBase & GetOwner() {{ return Owner; }}
#else
 NCameraModes::CBase & GetOwner();
#endif
''')
t=rep(t,''' boost::scoped_ptr<CPhysicsCoordModelBase> OurCoords;
}};
}}

#else
'''.replace('{{','{').replace('}}','}'),f''' boost::scoped_ptr<CPhysicsCoordModelBase> OurCoords;
}};
#ifdef {SW}
}}
namespace boost {{
// Fable.exe calls ~scoped_ptr<CPhysicsForceModelBase> (0x00850530) from the leaves' deleting destructors and expands reset (0x00850550) in their
// constructors: the destructor is declared only, reset keeps Boost's effect (store the new pointer, then delete the old one).
template<> scoped_ptr<NCameraModes::CPhysicsForceModelBase>::~scoped_ptr();
template<> inline void scoped_ptr<NCameraModes::CPhysicsForceModelBase>::reset(NCameraModes::CPhysicsForceModelBase* p)
{{
    NCameraModes::CPhysicsForceModelBase* old = ptr;
    ptr = p;
    checked_delete(old);
}}
}}
namespace NCameraModes {{
// Opt-in (kit C_CAMTAB_1, 2026-12-25): the constructor's body (0x00850580, 0x0085C950). Needs the complete CBase, force model and coordinate model.
template<class TTarget,class TForce,class TCoord>
CPhysicsLeaf<TTarget,TForce,TCoord>::CPhysicsLeaf(CBase& owner, const CGameCameraManager& camera_manager) : TTarget(owner, camera_manager)
{{
    CPhysicsState& state = this->GetPhysicsState();
    OurForce.reset(new TForce(owner, camera_manager, state));
    OurCoords.reset(new TCoord(owner, camera_manager, state));
}}
#endif
}}

#else
''')
wr('NCameraModes_CPhysicsLeaf.h',t)

t=rd('NCameraModes_CBase.h')
t=rep(t,''' NCameraModes::CPhysicsState & GetGoToPhase();
''',f'''#ifdef {SW}   // opt-in (kit C_CAMTAB_1): expanded in the constructors of CPhysicsLeaf
 NCameraModes::CPhysicsState & GetGoToPhase() {{ return GoTo; }}
#else
 NCameraModes::CPhysicsState & GetGoToPhase();
#endif
''')
wr('NCameraModes_CBase.h',t)
