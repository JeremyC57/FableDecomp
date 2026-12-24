// CNetworkClient::~CNetworkClient() -- the compiler-generated destructor: Server (+0x08, its own destructor expanded to ~CInitBaseClass), then the base destructor
// Leaf: ??1CNetworkClient@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00419352, thiscall, plain tail jump into CInitBaseClass::~CInitBaseClass 0x0099A410; size-optimised TU.
// Identity: the landed ~CMainGameComponent 0x00418B7A binds this name here for its member Client; its other caller is the scalar deleting destructor 0x00419365, slot 0 of vtable 0x0122EDAC (RTTI .?AVCNetworkClient@@).
//   Ego_r.pdb and FableWin.pdb both list the destructor as compiler-generated (tpi_flags.py: [COMPGEN]). Retail stores no vftable of the class.
#define FABLE_RETAIL_CNETWORKCLIENT_UPDATE
#define FABLE_RETAIL_CNETWORKCLIENT_SERVER_MEMBER
#include "engine/CNetworkClient.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
// Fidelity: scaffolding, not retail: never called, makes the compiler emit the copy.
namespace {
void DestroyCNetworkClient(CNetworkClient* object)
{
    object->CNetworkClient::~CNetworkClient();
}
}
