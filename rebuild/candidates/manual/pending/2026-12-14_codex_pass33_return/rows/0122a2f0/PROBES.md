# Registered string destructor

Use the existing 0092A3F0 source as parent. The relative include is intentional and the parent source is unmodified. Do not add a separate copy of the 1,188-byte parent to the final link. The parent compiles the local destructor _$E2 and passes it to atexit. Its only operands are the address of the local interaction CCharString and the relative jump to the landed destructor. Both were checked by rebinding and comparing the full ten bytes. Six following INT3 bytes are padding. The lookup name DynamicInit_013bb6a4 describes the wrong phase of the lifetime.

The test enters the actual parent with a waiting second participant. A check registered before the parent runs after its destructor. The first assignment to the member checks the source pointer against the constructor's receiver, then requests normal CRT exit. The postcondition requires one empty-string construction, one copy from that address, and exactly one destructor on that same address. The test supplies isolated callee fixtures. 

The shared pointer table has one entry at 0123E7E0 followed by a null word. Its RTTI names the non-const AI creature specialization. The weak vector destructor reference binds to the equal scalar deleting destructor at 004D6931. The branch comparison includes nine other mapped helpers and the parent.

## Integrated fixture review

The isolated observers are now inline, with type-checked references for indirect dependencies. The other two builds use GFROR13, GFFloatRandom and the base pointer constructor from their original owners. The parent and the destructor agree on the address of the interaction object in each image. The tail branch goes to the observed destructor. All three executions recorded exactly one construction, assignment and destruction at the same address. The local parent is copied verbatim from the branch for relative compilation.
