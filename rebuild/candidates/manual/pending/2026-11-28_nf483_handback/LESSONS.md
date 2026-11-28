# NF483 lessons
- A self flip is decided by the BASE header's slot list, not by the row: clang's MS-ABI `-fdump-vtable-layouts` on a two-line TU
  (`struct Z : X {}; void z(Z* p) { delete p; }`) under the landed includer's define block gives the slot of every method cheaply;
  it matched the pool's retail slot for 326 rows and caught 4 real mismatches. It needs a virtual destructor (no dump otherwise).
- clang `-fdump-record-layouts` only dumps records whose layout is computed; append `int probe = sizeof(C);` to a probe copy.
- The pad between the base and the first kept field must be measured on the new TU, not computed as first - sizeof(base): with MI
  the secondary base sits in between (c1's port_inv482 only had single inheritance).
- Some rows already `#include` the base header without its polymorphic opt-in (default flattened model); a define inserted after the
  include does nothing (include guard). Put the opt-in define before the existing include (0x00780D20; pilot p1 caught it: objgate
  saw the self still QAE).
- Header-chain redefinitions (the base header pulls fable_string.h / ETCInterfaceType.h / CDefPointeeBase.h that the row models
  locally) are the main failure of route B outside CTCBase; CTCBase.h is self-contained (forward declarations), which is why its
  family generates cleanly.
- objgate NOT_EQ after a clean layout (causes INFERRED from section keys, not diagnosed) seems to mean the polymorphic base changed code generation: an EH state (.xdata$x ASSOC) appears
  because the base now has a virtual destructor, or an inline accessor from the header differs from the stub's.
- Kill only your own PIDs: killing the launching bash leaves `timeout python3 defobj.py` running; find its PID with
  `ps -eo pid,ppid,cmd` (not pgrep -f) and kill those.
