# 004502eb

The stock owner T::Init takes two integer stand-ins. The actual CheckAnyBanditsKilled caller passes its allocator and a null element pointer to the end-of-storage proxy. STLport 4.6.2 declares that proxy as _STLP_alloc_proxy<_Value, _Tp, _MaybeReboundAlloc>. Its shared instantiation emits the physical constructor. Both null and non-null element pointers passed the real-object test.

VC7.1 RTM produced 11 matching bytes on the current shared headers. The standalone and separately linked /Od fixtures passed. The linked map names the production object under selected-object.txt. The stock packed binding table maps no competing helper emitted here. EMITTED_SYMBOLS.tsv includes every emitted function, including unmapped template copies. The object emits no vtable. The stock registry contains no descriptive entry for this address.
