// CVectorMap::Insert(const K& key, const V& value) -- (CVectorMap<long, CCountedPointer<NParticleEngine::CParticleEmitter>, CKeyPairCompareLess<...> >) append a {key, counted pointer} entry to the map's vector (unsorted) and mark the map dirty
// Leaf: ?Insert@?$CVectorMap@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@@QAEXABJABV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEA6F0, 133 bytes, thiscall `ret 8`; no direct callers (an emitted COMDAT).
// Identity (proven): CVectorMap<long, CCountedPointer<NParticleEngine::CParticleEmitter>, CKeyPairCompareLess<long, CCountedPointer<NParticleEngine::CParticleEmitter> > >::Insert(const long&, const CCountedPointer<NParticleEngine::CParticleEmitter>&); evidence: its _M_insert_overflow 0x00AEA440 is also called at 0x00AE8CCC by 0x00AE8C30, which news a CParticleEmitter (constructor 0x00AF0380), appends it to CParticleEmitterDatabase::Emitters and sorts it through 0x00AEA880 (H047); Ego_r.pdb / FableWin.pdb name ?Insert@?$CVectorMap@ for exactly the six H047 pair types (plus CCharString / CEntityScriptBindingBase and unsigned __int64 / CActiveEntityScriptBase, other shapes).
// Label: the manifest's "CAudioSoundList_PushSound" is propagated (family H051: six byte-identical bodies, each its own COMDAT; retail has
//   no identical-code folding, so each address is one map type).
// Callees: std::vector<pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> > >::_M_insert_overflow 0x00AEA440 and operator delete
//   0x00BFE9BC (the temporary's counted pointer released).
// Shape: landed CVectorMap<long, CSoundBankRecord>::Insert 0x009937D0 model: `Data.push_back(value_type(key, value));
//   Dirty = true;` -- the pair temporary in the frame (`inc [Info]`), push_back inlined (placement copy under its null
//   test; overflow with the __false_type tag homed on the dead key slot), the temporary destroyed and Dirty (+0xD) set.
//   Retail keeps key / Data / Info in ecx / edx / esi across the `inc [Info]` although the temporary's address goes to
//   _M_insert_overflow: that needs the overflow's STLport body (and the uninitialized-copy / fill helpers it
//   calls) defined in this TU, as retail emits them here (0x00AEA440); with the overflow only declared VC7.1 treats the
//   escaped temporary as aliased and reloads it after every reference-count write (166 v 133).
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
namespace NParticleEngine { class CParticleEmitter; }

template void CVectorMap<long, CCountedPointer<NParticleEngine::CParticleEmitter> >::Insert(const long&, const CCountedPointer<NParticleEngine::CParticleEmitter>&);
