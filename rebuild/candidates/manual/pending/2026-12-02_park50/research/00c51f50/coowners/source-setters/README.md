# GameCODA setter and property-owner integration

This source-only packet extends the EAX property receipt. The eight source entries cover seven recovered owner addresses and the previously landed three-dimensional parameter unit. Seven tests include SetterFixture.inc from their test directory. Keep the existing test for 00C41C40 and its three vector companions. The two direct-level catalog files include the shared source at ../src/compiled/00/c4/CCoda3DSource_SetParams_00c41c40.cpp.

| Address | SDK member | Retail bytes | Scenarios |
| --- | --- | ---: | ---: |
| 00C40830 | CCodaEnvironment::SetParams | 45 | 512 |
| 00C415A0 | CCoda3DSource::SetDirect | 31 | 392 |
| 00C415C0 | CCoda3DSource::SetDirectHF | 31 | 392 |
| 00C41E40 | CCoda3DSource::SetEnvFxParams | 368 | 3,072 |
| 00C44860 | CCoda2DSource::SetDirectLevel | 28 | 392 |
| 00C44880 | CCoda2DSource::SetReverbLevel | 28 | 392 |
| 00C52980 | CCodaEAX::SetEAXParams | 134 | 80 |

## Physical ownership

The Microsoft and 32-bit GCC linked fixtures passed 5,232 scenarios. Both Microsoft link orders passed. A ten-row behavioral chain uses the real EAXSet dispatcher, both CCodaEAX property paths, all six production setters and the landed CCodaEnvironment::Commit. It passed 288 scenarios in each link order, observing the actual setters' dirty bits and the final virtual reverb callback. Its fixture is engine-path.cpp. The 00C41C40 shared source supplies both direct-level rows and the earlier three vector setters, so the behavior chain needs nine distinct translation units. The six physical manifests backed by 00C41C40 each passed their own native test against the same original source object.

The two new direct setter bodies agree byte-for-byte with the original Coda3DSource.obj selection and the retail spans. Giving the methods separate physical owners adds two native linker collisions beside the old 00C41C40 pick-anys. The shared implementation retains all original emitted instructions and relocations. It changes the two 31-byte methods to the SDK's strong COFF ownership. All other emitted functions, including the 498-byte SetParams and its three vector setters, retain their sizes and selections. The 49-object baseline and 47-object proposed closure have six equal pre-existing duplicate diagnostics in both link orders. The planted duplicate produced the expected new diagnostic.

## Header and registry inputs

Apply the two incremental headers here on top of the published property receipt. Use the central factory and hardware header additions for CCodaContext::CreateEnvironment and CSalPlatform::EAXSet. The 00C52980 source enables the same profiles as those two physical owners. The public method CCodaEAX::SetEAXParams takes a GUID pointer, signed integer ID, data pointer and signed integer size; both GameCODA libraries record this exact decorated signature. Its two references to the global CCodaContext are both based at 0143BB58, one with a four-byte member offset. Evidence/operands.tsv records all eight operands and both environment-global operands; the global environment dirty bits already bind to CCodaEnvironment::m_ffSourceCommit.

The raw live naming report still contains the old five callee labels of SetEAXParams in the pre-integration registry. The coordinated closure includes the separately reconstructed 00C3DDE0 factory, 00C3EB60 hardware method, 00C68F90 EAX4FXSlot and 00C51A20 ProcessChanges. Both older SetParams and Commit binder spellings at 00C52980 are superseded by the physical calls in this packet. The shared branch and manifest were not edited as part of this packet.
