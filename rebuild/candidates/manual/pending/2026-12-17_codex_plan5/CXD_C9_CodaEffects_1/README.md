# CXD_C9_CodaEffects_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2. Thirteen decisions only, one deferred parent cleanup. All proposed addresses were free. The pending check covered all 31 prospective owners against 177 records. No staged edits, header claims or verified moves.

## Context and voice allocation

The release SalContext.obj in GameCODA 2.10 CODAApi.lib resolves the four allocation names and the shared private helper. The first two methods match the retail bodies outside relocation fields. The software methods differ in length. Their list positions and the branches in CCodaSource and ReleaseVoice establish the two roles.

| Voice type | List offset | Allocation | Call from 00c43b30 |
|---|---|---|---|
| Hardware 2D | 0x04 | 00c4d440 | 00c43c28 |
| Hardware 3D | 0x18 | 00c4d4b0 | 00c43bdd |
| Software 2D | 0x2c | 00c4d520 | 00c43cc4 |
| Software 3D | 0x40 | 00c4d5f0 | 00c43cb5 |

## OpenAL and EAX

SalBuffer.obj supplies the release and create calls on the embedded CSalOpenALBuffer. The constructor matches all 24 bytes without relocations. The release body uses inline OpenAL lookups and differs from the SDK. CodaContext.obj supplies the bool constructor signature for CCodaEAX. The retail cleanup in 00c4e2d0 is inferred as a nonvirtual Release because 012b87f4 has a single deleting slot at 00c4f200 followed by text. The SDK Release is a one-byte virtual no-op. Reconcile the conflicting CBankFile spelling on the table before changing any virtual declarations.

## Application boundary

Pipeline5 classified 11 proposals H and two A. The caller set intersects parked 00c3e330 and 00c3e380 and producer rows 00c3f380 and 00c44170. Those remain outside this handback. Apply the callbacks with the CodaApi, SalBuffers and CodaSources names. Grade 012160a0 with its parent.

## Additional address references

- 00c3e2a0  `??1CSalContext@@UAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib SalContext.obj. The destructor installs 012b5b80 and calls Release at 00c4d1f0 before the four voice lists unwind. The platform at 00c3f380 destroys this base and 00c3e380 calls it as the deleting destructor.
- 00c4d070  `?ReleaseVoice@CSalContext@@QAEXPAVCSalVoice@@@Z`  
  sdk:GameCODA 2.10 CODAApi.lib SalContext.obj. The CCodaSource paths call this to stop and return a CSalVoice to one of four pools. The hardware and 3D flags select the same pools as the four allocation methods.
- 00c4d240  `?AllocateVoice@CSalContext@@AAEHPBVCCodaSource@@AAVCCodaObjectList@@AAH2W4SAL_VOICETYPE@@PAPAVCSalVoice@@@Z`  
  sdk:GameCODA 2.10 CODAApi.lib SalContext.obj. 00c4d440 and 00c4d4b0 both call this private six-parameter helper. The library relocations identify CCodaObjectList::GetFree, RemoveFree and Add and the switch chooses one of four SAL_VOICETYPE factories.
- 00c4d340  `?Create@CSalContext@@SAHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@PAPAVCSalPlatform@@@Z`  
  sdk:GameCODA 2.10 CODAApi.lib SalContext.obj. The landed caller 00c3dfd0 already uses this exact static binding. Both retail and SDK allocate CSalPlatform, call its constructor and Create and restore default caps on failure.
- 00c4d850  `??0CSalOpenALBuffer@@QAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib SalOpenALBuffer.obj. All 24 bytes match the SDK constructor without relocations. The CSalBuffer constructor at 00c3c660 constructs this subobject.
- 00c4d9b0  `?Release@CSalOpenALBuffer@@QAEXXZ`  
  sdk:GameCODA 2.10 CODAApi.lib SalOpenALBuffer.obj. The direct call at 00c3c746 corresponds to the CSalBuffer::Release relocation for this embedded buffer. The native body inlines the alDeleteBuffers lookup and call also present at 00c4d8c0.
- 00c4dc40  `?Create@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z`  
  sdk:GameCODA 2.10 CODAApi.lib SalOpenALBuffer.obj. The CSalBuffer::Create call at 00c3c6f7 matches the SDK relocation with a const _CBUFFERDESC reference. SetLocalDesc at 00c4e1b0 reuses it.
- 00c4e2a0  `??0CCodaEAX@@QAE@_N@Z`  
  sdk:GameCODA 2.10 CODAApi.lib CodaEAX.obj. CreateEAX at 00c3df10 allocates 0xf0 bytes and passes the boolean from HasEAXHardwareSupport. The SDK caller relocates the same constructor. Retail sets the flag at +0xe8 before Create at 00c52840.
