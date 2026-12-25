// CNavigatorFlyer::Create(CNavigatorManager& manager, const CNavigatorExternalInterface& iface) -- allocate a flying navigator and register it with its manager's class factory
// Leaf: ?Create@CNavigatorFlyer@@SIPAV1@AAVCNavigatorManager@@ABVCNavigatorExternalInterface@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A18F70, 70 bytes, plain `ret` (static __fastcall: manager in ecx, iface in edx).
// Identity: Ego_r.pdb `?Create@CNavigatorFlyer@@SIPAV1@AAVCNavigatorManager@@ABVCNavigatorExternalInterface@@@Z`;
//   the vtable stored is CNavigatorFlyer's 0x0129CB54 (rtti-vtables.tsv).
// Callees: scalar operator new 0x00BFEA1A (0x30), CNavigatorBase::CNavigatorBase(manager, 4, iface) 0x00A47110, and
//   CClass::PostConstructionInit(CClassFactory&) 0x00A36F80 (see 0x00A1CBF0). Unlike CNavigatorAStar, the protected
//   CNavigatorFlyer constructor is inline (base call + vtable store; DestinationPos has a no-op constructor).
class CNavigatorExternalInterface;

#define FABLE_RETAIL_CCLASSFACTORY
#include "engine/CClassFactory.h"

// Types that the virtual functions below name (declarations only)
class C2DVector;
class C3DVector;
class CClassTypeInit;
enum ENavigatorReturn;
namespace std { template<class, class> class vector; template<class, class> struct pair; template<class> class allocator; }
class CNavigatorManager : public CClassFactory {
public:
    virtual void AddNewClassType(const CClassTypeInit&);

};

#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#include "engine/CClass.h"

#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CNAVIGATORBASE
#include "engine/CNavigatorBase.h"

#include "engine/C3DVector.h"

class CNavigatorFlyer : public CNavigatorBase {         // vtable 0x0129CB54, 0x30 bytes
public:
    virtual ENavigatorReturn MoveToPos(const C3DVector&, const C3DVector&, float, C3DVector&, bool, bool, bool, bool, bool, bool, float);
    virtual ENavigatorReturn MoveToPosProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float);
    virtual ENavigatorReturn MoveToNavLineOfSightProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float);
    virtual C3DVector GetRandomNavigablePos(const C3DVector&, float, bool) const;
    virtual C3DVector GetRandomNavigablePos(const C3DVector&, float, const C2DVector&, float) const;
    virtual bool GetNearestNavigablePosTo(const C3DVector&, float, C3DVector&) const;
    virtual bool CanNavigateToPos(const C3DVector&, const C3DVector&, float, bool) const;
    virtual bool IsNavLineOfSightClear(const C3DVector&, const C3DVector&) const;
    virtual bool IsNewDestinationGoingToCauseRestart(const C3DVector&, float) const;
    virtual const C3DVector& GetCurrentDestination() const;
    virtual void UpdateLastPosition(const C3DVector&);
    virtual void CalculateRouteFromTo(const C3DVector&, const C3DVector&, std::vector<std::pair<C2DVector,unsigned char>,std::allocator<std::pair<C2DVector,unsigned char> > >&);
    virtual void InitialiseFromPreCalculatedRoute(const C3DVector&, const std::vector<std::pair<C2DVector,unsigned char>,std::allocator<std::pair<C2DVector,unsigned char> > >&, const C3DVector&);

    C3DVector DestinationPos;                           // +0x24
    static CNavigatorFlyer* __fastcall Create(CNavigatorManager& manager, const CNavigatorExternalInterface& iface);
protected:
    CNavigatorFlyer(CNavigatorManager& manager, const CNavigatorExternalInterface& iface)
        : CNavigatorBase(manager, 4, iface)
    {
    }
};

CNavigatorFlyer* __fastcall CNavigatorFlyer::Create(CNavigatorManager& manager, const CNavigatorExternalInterface& iface)
{
    CNavigatorFlyer* navigator = new CNavigatorFlyer(manager, iface);
    navigator->PostConstructionInit(manager);
    return navigator;
}