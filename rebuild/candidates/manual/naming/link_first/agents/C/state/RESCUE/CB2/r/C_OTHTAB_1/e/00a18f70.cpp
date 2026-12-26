// CNavigatorFlyer::Create(CNavigatorManager& manager, const CNavigatorExternalInterface& iface) -- allocate a flying navigator and register it with its manager's class factory
// Leaf: ?Create@CNavigatorFlyer@@SIPAV1@AAVCNavigatorManager@@ABVCNavigatorExternalInterface@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A18F70, 70 bytes, plain `ret` (static __fastcall: manager in ecx, iface in edx).
// Identity: Ego_r.pdb `?Create@CNavigatorFlyer@@SIPAV1@AAVCNavigatorManager@@ABVCNavigatorExternalInterface@@@Z`;
//   the vtable stored is CNavigatorFlyer's 0x0129CB54 (rtti-vtables.tsv).
// Callees: scalar operator new 0x00BFEA1A (0x30), CNavigatorBase::CNavigatorBase(manager, 4, iface) 0x00A47110, and
//   CClass::PostConstructionInit(CClassFactory&) 0x00A36F80 (see 0x00A1CBF0). Unlike CNavigatorAStar, the protected
//   CNavigatorFlyer constructor is inline (base call + vtable store; DestinationPos has a no-op constructor).
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORFLYER
#define FABLE_RETAIL_CNAVIGATORFLYER_CREATE
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#include "fable_string.h"
#include "engine/CNavigatorFlyer.h"
#include "engine/CNavigatorManager.h"

CNavigatorFlyer* __fastcall CNavigatorFlyer::Create(CNavigatorManager& manager, const CNavigatorExternalInterface& external_interface)
{
    CNavigatorFlyer* navigator = new CNavigatorFlyer(manager, external_interface);
    navigator->PostConstructionInit(manager);
    return navigator;
}
