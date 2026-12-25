#ifndef FABLE_ENGINE_NCAMERAMODES_CPHYSICSLEAF_H
#define FABLE_ENGINE_NCAMERAMODES_CPHYSICSLEAF_H
#ifdef FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#include "rebuild_abi.h"
#define FABLE_RETAIL_SCOPED_PTR
#include "boost/scoped_ptr.h"
class CGameCameraManager;
namespace NCameraModes {
class CBase; class CPhysicsState; class CTools; class CPhysicsForceModelBase; class CPhysicsCoordModelBase; class CPhysicsForceModelRigid; class CPhysicsCoordRigid; enum ESubComponentType;
class CSubComponentBase {
public:
 virtual void FrameUpdate() = 0;
 virtual void Reset();
 virtual NCameraModes::ESubComponentType GetType() const = 0;
 CSubComponentBase(const NCameraModes::CSubComponentBase & p0);
#ifdef FABLE_RETAIL_NCAMERAMODES_SUBCOMPONENT_INLINE
 CSubComponentBase(NCameraModes::CBase & p0, const CGameCameraManager & p1) : Owner(p0), CameraManager(p1) {}   // inline in retail (0x0084FCF0 stores Owner / CameraManager in place)
#else
 CSubComponentBase(NCameraModes::CBase & p0, const CGameCameraManager & p1);
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_SUBCOMPONENT_INLINE   // MC3 opt-in (rows 0x0084FCF0 / 0x008500B0; with the inline constructor above): retail's ??_G copies (0x0084FC20, 0x008500B0) store the CSubComponentBase vptr and call no destructor: both destructors are inline and empty (Ego_r / FableWin ??1CSubComponentBase@NCameraModes@@UAE@XZ, ??1CPhysicsTargetModelGoTo@NCameraModes@@UAE@XZ)
 virtual ~CSubComponentBase() {}
#else
 virtual ~CSubComponentBase();
#endif
protected:
 const NCameraModes::CBase & GetOwner() const;
#ifdef FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR
 NCameraModes::CBase & GetOwner() { return Owner; }
#else
 NCameraModes::CBase & GetOwner();
#endif
 const NCameraModes::CTools & GetCameraTools() const;
 const CGameCameraManager & GetCameraManager() const;
private:
 NCameraModes::CBase & Owner;
 const CGameCameraManager & CameraManager;
};
class CPhysicsTargetModelGoTo : public CSubComponentBase {
public:
 CPhysicsTargetModelGoTo(const NCameraModes::CPhysicsTargetModelGoTo & p0);
#ifdef FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR
 CPhysicsTargetModelGoTo(NCameraModes::CBase & p0, const CGameCameraManager & p1) : CSubComponentBase(p0, p1) {}   // 0x0084FCF0, expanded in the leaves
#else
 CPhysicsTargetModelGoTo(NCameraModes::CBase & p0, const CGameCameraManager & p1);
#endif
 static NCameraModes::ESubComponentType FABLE_FASTCALL StatGetType();
 virtual NCameraModes::ESubComponentType GetType() const;
 virtual void Reset() = 0;
#ifdef FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR
 NCameraModes::CPhysicsState & GetPhysicsState() { return GetOwner().GetGoToPhase(); }
#else
 NCameraModes::CPhysicsState & GetPhysicsState();
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_SUBCOMPONENT_INLINE
 virtual ~CPhysicsTargetModelGoTo() {}
#else
 virtual ~CPhysicsTargetModelGoTo();
#endif
};
template<class TTarget,class TForce,class TCoord> class CPhysicsLeaf : public TTarget {
public:
 CPhysicsLeaf(CBase&,const CGameCameraManager&);
 virtual void FrameUpdate();
 virtual void Reset();
#ifdef FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR
 virtual ~CPhysicsLeaf() {}   // expanded in the deleting destructors 0x00850670 and 0x0085CA40
#else
 virtual ~CPhysicsLeaf();
#endif
private:
 boost::scoped_ptr<CPhysicsForceModelBase> OurForce;
 boost::scoped_ptr<CPhysicsCoordModelBase> OurCoords;
};
#ifdef FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR
}
namespace boost {
// Fable.exe calls ~scoped_ptr<CPhysicsForceModelBase> (0x00850530) from the leaves' deleting destructors and expands reset (0x00850550) in their
// constructors: the destructor is declared only, reset keeps Boost's effect (store the new pointer, then delete the old one).
template<> scoped_ptr<NCameraModes::CPhysicsForceModelBase>::~scoped_ptr();
template<> inline void scoped_ptr<NCameraModes::CPhysicsForceModelBase>::reset(NCameraModes::CPhysicsForceModelBase* p)
{
    NCameraModes::CPhysicsForceModelBase* old = ptr;
    ptr = p;
    checked_delete(old);
}
}
namespace NCameraModes {
// Opt-in (kit C_CAMTAB_1, 2026-12-25): the constructor's body (0x00850580, 0x0085C950). Needs the complete CBase, force model and coordinate model.
template<class TTarget,class TForce,class TCoord>
CPhysicsLeaf<TTarget,TForce,TCoord>::CPhysicsLeaf(CBase& owner, const CGameCameraManager& camera_manager) : TTarget(owner, camera_manager)
{
    CPhysicsState& state = this->GetPhysicsState();
    OurForce.reset(new TForce(owner, camera_manager, state));
    OurCoords.reset(new TCoord(owner, camera_manager, state));
}
#endif
}

#else
// NCameraModes::CPhysicsLeaf<TTarget, TForce, TCoord> (new, chunk 767) and the camera physics bases it needs.
// RTTI .?AV?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModelGotoOutsideSimple@2@VCPhysicsCoordCartesian@2@@NCameraModes@@
// (vtable 0x01275974) and the ...CPhysicsForceModelRigid / CPhysicsCoordRigid instance (vtable 0x01276AEC), each : TTarget
// (CPhysicsTargetModelGoTo) : CSubComponentBase. Vtable slots: 0 ??_E, 1 Reset (0x00850630 / 0x0085CA00), 2 GetType
// (CPhysicsTargetModelGoTo, shared 0x0084FD10), 3 FrameUpdate. Ego_r.pdb struct_layouts_egor.tsv: CSubComponentBase { vptr, Owner +4,
// CameraManager +8 } (12 bytes); CPhysicsLeaf adds scoped_ptr<CPhysicsForceModelBase> OurForce +0x0C and
// scoped_ptr<CPhysicsCoordModelBase> OurCoords +0x10 (20 bytes). CPhysicsForceModelBase: slot 0 ~, slot 1 Reset (Ego_r.pdb donor order
// Reset 0x0091F750, FrameUpdate 0x0091F7F0). Only the virtuals rows use are declared.
#define FABLE_RETAIL_SCOPED_PTR
#include "rebuild_abi.h"
#include "boost/scoped_ptr.h"
class CGameCameraManager;
namespace NCameraModes {
class CBase;
class CPhysicsCoordModelBase;
class CPhysicsForceModelGotoOutsideSimple;
class CPhysicsForceModelRigid;
class CPhysicsCoordCartesian;
class CPhysicsCoordRigid;
class CSubComponentBase {
public:
    virtual ~CSubComponentBase();                        // slot 0
    virtual void Reset();                                // slot 1 ?Reset@CSubComponentBase@NCameraModes@@UAEXXZ
    CBase*              Owner;                           // +0x04
    CGameCameraManager* CameraManager;                   // +0x08
};
class CPhysicsTargetModelGoTo : public CSubComponentBase {
public:
    virtual ~CPhysicsTargetModelGoTo();                  // ??1CPhysicsTargetModelGoTo@NCameraModes@@UAE@XZ
};
class CPhysicsForceModelBase {
public:
    virtual ~CPhysicsForceModelBase();                   // slot 0
    virtual void Reset();                                // slot 1 ?Reset@CPhysicsForceModelBase@NCameraModes@@UAEXXZ
};
template <class TTarget, class TForce, class TCoord>
class CPhysicsLeaf : public TTarget {
public:
    virtual ~CPhysicsLeaf();                             // slot 0
    virtual void Reset();                                // slot 1
protected:
    boost::scoped_ptr<CPhysicsForceModelBase> OurForce;  // +0x0c
    boost::scoped_ptr<CPhysicsCoordModelBase> OurCoords; // +0x10
};
} // namespace NCameraModes
#endif // FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#endif // FABLE_ENGINE_NCAMERAMODES_CPHYSICSLEAF_H
