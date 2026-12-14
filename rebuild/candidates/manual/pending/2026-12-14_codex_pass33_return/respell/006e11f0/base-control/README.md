# Additional control with the combined 0099a300 object

These earlier links used the noncopyable base destructor object from the
tree in place of 0099a2e0, with its real 0099a300 call in the physics path.
They predate the simpler direct Reset instantiation. Both tests passed.
The base-class vtable in reverse order selected the existing alternate
scalar deleting destructor that inlines ~CBaseClass. BASE_SLOT.tsv shows
the difference at 004371f0. It occurs outside the six corrected owners.
The grouped proof one level up uses 0099a2e0 and 0099a2d0 which each
supply the exact same 004371f0 body, and fixtures the 0099a300 physics
cleanup call. The original alternate copy remains a tree issue.
