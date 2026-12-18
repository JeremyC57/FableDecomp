# CXD_C9_AmbientCube_1

Base: 3fdab94f5526af1e5fe08b7206902af35131a240. Eight proposed names. The pending check passed eight decisions against 257 ledger lines. All sixteen prospective owners and includers were clear in reserved.py. No staged files, shared-header claims or verified moves.

## Caller and type evidence

The newly landed CGridBeginVisitor and CGridEndVisitor at 00c36c90 and 00c36ca0 still call the zone with provisional declarations. The shared CAmbientEvent.h fixes the three consecutive offsets of DistanceRange, Cube and GainScale at 44h, 4ch and 160h. The existing UpdateLevel at 00c36430 and UpdateEmitters at 00c36340 supply the zone receiver for these two cell operations. The origin is the centre vector consumed by SetCentre. A transfer of its address through a four-byte field accounts for the provisional long.

The shared CSoundPosition.h models CQuadHolder::Distance and Fade at 14h and 1ch as CFloatPair. These are the two receivers of 00c1bda0 at 00c34440. The third is CAmbientZone::DistanceRange, also CFloatPair. CDistanceFalloff is a local stand-in at 00c34440. Use the shared pair for this getter and the two cube operations. Its Y getter at 00c1bd50 is already selected in PooledResources. This preserves the far bound used to seed each minimum distance before the cell visits. The surviving values become attenuations at the end of the cell.

## Application boundary

The grid methods need shared declarations for CAmbientZone, and the pair getter needs a shared declaration plus the 00c34440 CQuadHolder conversion in PooledResources. Apply the cube getter alongside the 00c44dc0 emitter change in AmbientSourceVisitors. Apply the cube constructor binder with the proposed 00c364a0 constructor and its two unwind slices 0121446d and 01214475 in ResourceMaps. That same receiver has several roles recorded in ResourceMaps. The established zone model is used here for the cube methods only. The retained SetCentre and GetLevel signatures are already spelled by 00c45f30 and 00c61f60 respectively. No duplicate decisions on the shared callers.

## Individual decisions

| Address | Symbol | Evidence |
|---|---|---|
| 00c1bda0 | `?GetAttenuation@CFloatPair@@QBEMM@Z` | 00c34440 calls this const getter on Distance and Fade at +0x14 and +0x1c. 00c458a0 calls it on DistanceRange at +0x44. All three are CFloatPair fields. The result falls from one to zero across X and Y. |
| 00c361f0 | `?BeginCell@CAmbientZone@@QAEXABVC3DVector@@@Z` | CGridBeginVisitor::Visit at 00c36c90 forwards the cell origin. On Cube at +0x4c this resets the apex distances from DistanceRange at +0x44, then calls SetCentre at 00c458d0 with the same origin. |
| 00c36210 | `?EndCell@CAmbientZone@@QAEXXZ` | CGridEndVisitor::Visit at 00c36ca0 supplies the zone only. Cube at +0x4c receives DistanceRange from +0x44 in the final call to ApplyFalloff at 00c458a0. The callee and visitor both return void. |
| 00c457e0 | `?ResetDistances@CAmbientCube@@QAEXABUCFloatPair@@@Z` | 00c361f0 supplies the zone distance range. Eight calls to CFloatPair::GetY at 00c1bd50 initialize each apex minimum distance at +0x18 with the far bound, advancing by 0x1c. |
| 00c458a0 | `?ApplyFalloff@CAmbientCube@@QAEXABUCFloatPair@@@Z` | 00c36210 supplies the zone distance range. For eight apexes, this replaces the minimum distance at +0x18 with GetAttenuation at 00c1bda0, advancing by 0x1c. |
| 00c458d0 | `?SetCentre@CAmbientCube@@QAEXABVC3DVector@@@Z` | Keep the header declaration and the matching 00c45f30 binder. The origin supplied by 00c361f0 is added to each apex offset and stored in the corresponding position. |
| 00c45940 | `?GetLevel@CAmbientCube@@QBEMXZ` | Keep the registered const getter on the ramp at cube +0xe0. 00c44dc0 uses its float return in the emitter gain product. 00c61f60 already binds that signature. |
| 00c45f30 | `??0CAmbientCube@@QAE@M@Z` | The constructor initializes eight apexes and the ramped level. Its float edge length sets up the offsets before SetCentre at 00c458d0. The call at 00c36524 constructs the cube at +0x4c. |
