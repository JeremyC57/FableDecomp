// `dynamic atexit destructor for 'LHNetworkLib::LSocketServer::ListOfSocketContainers'' (0x013BB664) -- destroys the static at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A230, 10 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb have `dynamic atexit destructor for 'LHNetworkLib::LSocketServer::ListOfSocketContainers'' (LServerSocket.obj); second source: the landed 0x0090AA40 ~LSocketServer removes the server from this list.
// Shape: the variable is defined in the row of its initializer 0x01221840; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/staticinit_glist013bb664_01221840.cpp"
