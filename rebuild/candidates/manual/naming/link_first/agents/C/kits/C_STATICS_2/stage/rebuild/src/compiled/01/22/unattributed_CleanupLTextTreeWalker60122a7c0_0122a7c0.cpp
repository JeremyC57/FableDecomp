// `dynamic atexit destructor for 'NProfileTimer::ProfilingInfo'' (0x013CA86C) -- destroys the static at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A7C0, 84 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb have `dynamic atexit destructor for 'ProfilingInfo'' (lib_profile_timer.obj) and the variable as ?ProfilingInfo@NProfileTimer@@3V...; second source: its neighbour 0x013CA878 is the log file of the same object, and the 0x28 bytes of a node fit CProfilingInfo.
// Shape: the variable is defined in the row of its initializer 0x012240C0; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/staticinit_gtree013ca86c_012240c0.cpp"
