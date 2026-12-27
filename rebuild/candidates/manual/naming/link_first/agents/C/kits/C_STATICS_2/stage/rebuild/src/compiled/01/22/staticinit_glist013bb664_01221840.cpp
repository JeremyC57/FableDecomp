// `dynamic initializer for 'LHNetworkLib::LSocketServer::ListOfSocketContainers'' (0x013BB664) -- builds the empty STLport list; registers the exit destructor 0x0122A230 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01221840, 31 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb have `dynamic initializer for 'LHNetworkLib::LSocketServer::ListOfSocketContainers'' (LServerSocket.obj); second source: the landed 0x0090AA40 ~LSocketServer removes the server from this list.
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"

namespace LHNetworkLib {
class LSocketServer {
private:
    static std::list<LSocketServer*> ListOfSocketContainers;    // 0x013BB664 (private in Ego_r.pdb, FableWin.pdb and Ego_d.pdb)
};
std::list<LSocketServer*> LSocketServer::ListOfSocketContainers;
}
