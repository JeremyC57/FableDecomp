# CXD_D13_MeshFactoryAndSound_1

Base: 33016ed00552d43dd5f6f190f26f7c63841f03ee

## Scope and coordination

Seven decisions only. Shared row 00a2f2d0 binds the mesh resize operation. Lane A owns C3DMeshObject and lane C owns CClassFactory and CCompressorZlib. The remaining three CSoundManagerLH records are too small for an independent kit. No staged edits or claimed moves.

## Evidence

The mesh, compression and factory entries use the FableWin public names. The sound signatures are descriptive, compiled as VC7.1 probes from the slot declarations. The sound header port must preserve the two existing virtual slots and include the table emitter when required. Use FABLE_RETAIL_SOUND_METADATA_WRITE_PASS33 only with its writer form. Coordinate the existing CWideString binding at 0099af10. Keep the owner name AllocateSampleID and change the caller. The only physical caller supplies the ID stored by CSoundEmitterLH.

- 00a35580  C3DMeshStats::LoadBinary calls at 00a2f629 with MeshVolumes at +58 and forwards to the two-argument resize 00a35430 with a 16-byte pair. FableWin 031e8000.

- 00a35f70  006a7d5a and 006a7d7b use the same mesh for GetBoundingCentre and this radius. Retail and debug follow MeshInfo +4, multiply by Scale +74 and return a float. FableWin 031f9020.

- 00a37130  The class list is at retail +18. Both binaries loop from the front through slot zero deleting that class, with no explicit list erase. The protected PDB member replaces the local factory name. FableWin 03195140.

- 00a3a950  The four-argument overload reads packed header data from argument one, forwards the destination from argument four through slot 7 and pops 16 bytes in both builds. Slot 7 itself is 00a3abe0. FableWin 031fdca0.

- 00a3e420  Keep the owner spelling. Retire GetNextEmitterID at 00aac530. Both calls at 00aac569 and 00aac5d2 use the ID from the manager counter at +50.

- 00a3e4b0  The CSoundManagerLH table at 0129d2c4 has slot 17 at 0129d308. Retail consumes 24 stack bytes including a CWideString converted at 00a3e508. The base declaration fixes the gain and offset as floats.

- 00a3e800  The same table has slot 51 at 0129d390. Caller 00418c3b supplies the binary writer. Retail forwards this pointer and CWideString converted at 00a3e816 through slot 1.

## Unresolved

- 00a377a0  String destructor at +10 followed by unidentified list destruction. No direct or vtable caller resolves the containing class.

- 00a379c0  Both 0099eae0 and 00a376a0 are shared destroyers. No unique caller establishes the enclosing record with its string at +4.

- 00a3fd40  Two calls to 0099eae0 establish two strings but no unique type or owner.

- 00a3ff40  A 12-byte list sentinel and an unused stack argument do not distinguish list element types. No direct call or pointer reference.
