# CXD_C8_CodaListenerEnvironment_1

Base: dc779457ef8143a689a7ec6f4e05d4f1bf804412

Decisions only. The 17 names cover the listener and environment objects created by CCodaContext, their methods, the listener table and the environment commit flags. No file or header claims. No tracker moves are claimed.

## Identification

The 0x4c-byte object initialized by 00c3ce50 is CCodaListener. Its only virtual slot at 012b5a80 leads to the deleting destructor 00c3d9a0. The 0x80-byte object initialized by 00c3cea0 is CCodaEnvironment. Its 0x6c-byte parameter block at +0x0c contains the two pan vectors in CodaEnvironment.h. The earlier model names CListenerState and CListenerStateFactory are therefore misleading.

The SDK comparisons use the release objects in GameCODA 2.10 CODAApi.lib. The matched functions use equal lengths and equal bytes after masking their COFF relocations. The two calls with changed dispatch offsets and the three EH bodies are separately identified below.

| Address | Proposed symbol | Evidence |
| --- | --- | --- |
| 00c3cea0 | `??0CCodaEnvironment@@QAE@XZ` | CodaContext.obj matches all 25 bytes outside 2 COFF relocation fields. The CCodaContext storage initializer 00c3dfd0 uses this constructor for the 0x80-byte environment. |
| 00c3cec0 | `??1CCodaEnvironment@@UAE@XZ` | The 00c3dfd0 storage initializer pairs this destructor with the environment constructor 00c3cea0. Retail installs 012b5a84 and calls Release at 00c40800. Retail uses EH and differs from the SDK body. |
| 00c3dde0 | `?CreateEnvironment@CCodaContext@@QAEPAVCCodaEnvironment@@XZ` | The factory uses the pool at context offset +0x58 and calls CCodaEnvironment::Create at 00c40750. Its 00c52980 caller follows with SetParams and Commit. The SDK factory has a different EH layout. |
| 00c40750 | `?Create@CCodaEnvironment@@QAEHXZ` | CodaEnvironment.obj matches all 173 bytes outside 3 COFF relocation fields. The factory at 00c3dde0 calls this method for the 0x80-byte environment. |
| 00c40830 | `?SetParams@CCodaEnvironment@@QAEXABU_CENVIRONMENT@@@Z` | CodaEnvironment.obj matches all 45 bytes outside 2 COFF relocation fields. Copies the 0x6c-byte CENVIRONMENT parameter block and changes the source commit flags. |
| 00c40970 | `?SetReflectionsPan@CCodaEnvironment@@QAEXPBU_CVECTOR@@@Z` | CodaEnvironment.obj matches all 172 bytes outside 3 COFF relocation fields. The vector at +0x0c is vReflectionsPan in CodaEnvironment.h. |
| 00c40a70 | `?SetReverbPan@CCodaEnvironment@@QAEXPBU_CVECTOR@@@Z` | CodaEnvironment.obj matches all 172 bytes outside 3 COFF relocation fields. The vector at +0x18 is vReverbPan in CodaEnvironment.h. |
| 00c40d10 | `?Commit@CCodaEnvironment@@QAEXXZ` | The current self and 00c3d470 agree. CodaEnvironment.obj matches 271 of 272 bytes after masking four relocations. Dispatch offset +0x38 in the SDK is +0x14 in retail. |
| 00c40e20 | `?Process@CCodaEnvironment@@QAEXXZ` | The 00c3d470 binding identifies Process. Both bodies dispatch through the +0x7c object. Only the displacement differs, +0x18 in retail versus +0x3c in the SDK. |
| 0143bc28 | `?m_ffSourceCommit@CCodaEnvironment@@0IA` | The 00c40830 SetParams and 00c40800 Release bodies access this flag word. The 00c3d470 caller already binds m_ffSourceCommit at this address. |
| 00c40800 | `?Release@CCodaEnvironment@@UAEXXZ` | CodaEnvironment.obj matches all 41 bytes outside 3 COFF relocation fields. The 00c3cec0 destructor and 00c3d6a0 discard path release the same object. |
| 00c3ce50 | `??0CCodaListener@@QAE@XZ` | CodaContext.obj matches all 25 bytes outside 2 COFF relocation fields. The CCodaContext storage initializer 00c3dfd0 uses this constructor for the 0x4c-byte listener. |
| 00c3dcd0 | `?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ` | The factory uses the pool at context offset +0x44, installs the listener table at 012b5a80 and calls CCodaListener::Create at 00c40410. Its caller at 00c33810 supplies the context. The SDK factory has a different EH layout. |
| 00c40410 | `?Create@CCodaListener@@QAE_NXZ` | CodaListener.obj matches all 62 bytes. The 00c3dcd0 listener factory calls it. |
| 00c40450 | `?SetPosition@CCodaListener@@QAEXABVCCodaVector@@@Z` | CodaListener.obj matches all 75 bytes. The 00c338c0 caller sets the position with the supplied vector. |
| 00c40650 | `?SetParams@CCodaListener@@QAEXABU_CLISTENER@@@Z` | CodaListener.obj matches all 249 bytes outside 1 COFF relocation fields. The 0x4c-byte listener stores the parameter vectors. The SDK signature takes const _CLISTENER&. |
| 012b5a80 | `??_7CCodaListener@@6B@` | The CCodaListener constructor at 00c3ce50 and destructor at 00c3d7b0 install the same table. Its sole slot points to 00c3d9a0, the existing CCodaListener deleting destructor. |

## Dependencies

The pending check passed all 17 decisions against 37 ledger lines. The reservation check found all 27 source owners available. Pipeline5 routed five as R, three as A and nine as H.

The environment constructor and factory at 00c3cea0 and 00c3dde0 also bind 012b5a84. That table is assigned to lane B in PILOT_CGROUPS.part2.tsv. Porting those models to the SDK class changes its table spelling. The decision file therefore leaves that table to its owner. The listener constructor and the 00c3dcd0 factory would rename a table that vtgate2 cannot identify by RTTI. The retail file has neither class descriptor. No VT_ACCEPT is requested.

For the port, the CCodaContext declarations need to cover both factory signatures. Carry the 01214f60, 01215020 and 01215040 unwind owners with their parents. The shared models are CCodaContext.h, CCodaListener.h, CCodaObject.h, CCodaVector.h and CodaEnvironment.h.
