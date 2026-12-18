# CXD_C9_BufferQueue_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2. Five decisions, all free, with ten prospective owners. The pending check passed against 169 records. No staged files, shared-header claims or verified moves.

## Signature evidence

The release CodaBufferQueue.obj constructor in GameCODA 2.10 CODAApi.lib matches 00c44250 for 31 bytes. The release Coda2DSource.obj setters match 00c445f0, 00c44680 and 00c44880 for 142, 151 and 28 bytes respectively. These four comparisons have no relocation fields. The displacement 0x104 distinguishes SetReverbLevel from the same-length SetDirectLevel.

The release CodaSource.obj ReleaseQueue body calls SetNotPlaying, Flush, GetDesc and Release in order. Its Flush relocation matches the retail call at 00c43821 and gives the private CCodaBufferQueue member signature. The SDK Flush is 86 bytes and the retail implementation spans 83. The landed callers also include 00c437c0 and 00c44550.

## Application boundary

The constructor and release paths intersect pending CodaSystem at 00c42d60 and CodaSources at 00c43810. Apply them together with the queue methods in engine/CCodaBufferQueue.h. The source setters need the shared engine/CCoda2DSource.h and a coordinated binder change at 00c4ea30. The nearby retail calls at 00c35f6b, 00c35f9b and 00c3605b occur outside the current landed catalog. Pipeline5 classified the queue plus setter module as four A and one H. The setter subset has just three moves.

## Additional address references

- 00c443d0  `?Flush@CCodaBufferQueue@@AAEXXZ`  
  sdk:GameCODA 2.10 CODAApi.lib CodaBufferQueue.obj. Calls at 00c437d1, 00c43821 and 00c4455a identify the common queue flush. The CodaSource.obj release path names the private queue method. Retail releases each marked buffer in 83 bytes versus 86 in the SDK.
