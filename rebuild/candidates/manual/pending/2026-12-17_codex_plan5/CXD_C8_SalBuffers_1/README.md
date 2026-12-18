# CXD_C8_SalBuffers_1

Base: dc779457ef8143a689a7ec6f4e05d4f1bf804412

## Scope and checks

The 18 decisions cover CVtable_012b4f74, CVtable_012b5860, CVtable_012b4f84, CAIStateGroupBase_00c3c660, CSoundBuffer, CScriptDefinitionManagerBase and CSalBufferBase. The tracker showed ten split_unknown and eight standin targets. The three additional standin cleanup records 012142d0, 01214ec0 and 01214f40 inherit the parent names from 00c33120, 00c3c660 and 00c3cd00. The pending checker accepted all 18 names against 38 ledger lines with binder coverage. The decision reservation check returned RESERVED_OK. No header is claimed, and no decision was dropped.

## Why this return contains decisions only

The class has a derived vftable at 012b4f84. That datum and its destructor 00c331a0 belong to the lane B pilot for CScriptDefinitionManager. That destructor is also a binder of 00c33120 and 00c3c720. The deleting destructors at 00c33170 and 00c3c600 bind the two base destructors and are parked. The factory shares the global list at 0143bc00 with lane C. A class-wide change requires coordination across those addresses. This folder contains no staged files.

## Evidence

I compared the release objects in GameCODA 2.10 CODAApi.lib (SHA-256 a1068a241b4447465b21ff7dcefd1b949888baacde4a9b2af091479537abcca9) with Fable.exe (SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8). DECISIONS.tsv records the SDK symbol or descriptive basis and evidence per address. Each SDK-only name needs its vendor DESCRIPTIVE line at application.

The strongest anchors are the 98-byte Create, the 166-byte SetLocalDesc and the four-byte GetDesc. Their entire SDK sections match retail after accounting for the listed allocation and free relocations. The 18-byte SetData has the same remote test and tail dispatch with two different slot displacements. Retail has fewer virtual methods than the SDK. Its table entries read as follows.

| Address | Deleting destructor | Release | SetLocalDesc | SetRemoteDesc |
|---|---|---|---|---|
| 012b4f74 | 00c33170 | 00c3c450 | 00c3c4e0 | 00c3c4d0 |
| 012b4f84 | 00c33330 | 00c3c720 | 00c3c7a0 | 00c3c4d0 |

The other SDK placements rely on the calls, object member offsets, slot order and matching overloads in SalBufferBase.obj and SalBuffer.obj. The native fork has extra exception handlers and different checks on the backend. The two table rows above establish the slots only. The second table remains with its owner.

CCodaRefCountedObject is a descriptive name for the native combined base. The SDK constructs CCodaObject and CCodaRefCounter separately. Retail calls the single constructor at 00c3c590, which invokes CCodaObject at 00c4cf20 and then installs 012b5860 and clears the counter at +0ch. The virtual destructor at 00c3c5c0 resets the same table and transfers to 00c4cf40. Its count logic uses the same saturation test and error as the SDK IncRefCount. Keep the existing GetDesc offset +10h in engine/CSalBuffer.h when modeling the base.
