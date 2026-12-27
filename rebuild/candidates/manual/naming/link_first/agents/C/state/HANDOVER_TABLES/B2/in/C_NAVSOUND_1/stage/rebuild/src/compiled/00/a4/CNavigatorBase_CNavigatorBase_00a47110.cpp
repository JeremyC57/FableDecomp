// CNavigatorBase::CNavigatorBase(CNavigatorManager& manager, unsigned long type, const CNavigatorExternalInterface& iface) -- registers the navigator with its manager, copies the interface and makes the steering agent for it
// Leaf: ??0CNavigatorBase@@QAE@AAVCNavigatorManager@@KABVCNavigatorExternalInterface@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A47110, 99 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callers: at 0x00A18F51, 0x00A18F8D and 0x00A1CA82.
// Callees: CClass::CClass 0x00A372D0, CNavigatorExternalInterface::Clone (slot 24), operator new 0x00BFEA1A, CSteeringAgent::CSteeringAgent 0x00A1C700.
// Class table: 0x0129D4A4, 20 slots.
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#define FABLE_RETAIL_CSBIAGENTS_PROCESS_PASS28
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#include "rebuild_abi.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavigatorExternalInterface.h"
#include "engine/CSteeringAgent.h"
#include "engine/CNavigatorBase.h"

CNavigatorBase::CNavigatorBase(CNavigatorManager& manager, unsigned long type, const CNavigatorExternalInterface& iface)
    : CClass(manager, type, true), OnRoute(false), Interrupted(false), NavigationManager(&manager)
{
    PInterface = iface.Clone();
    SteeringAgent = new CSteeringAgent(PInterface, false);
}
