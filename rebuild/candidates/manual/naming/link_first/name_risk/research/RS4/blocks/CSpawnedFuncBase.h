// Goes into rebuild/include/engine/CSpawnedFuncBase.h, in the FABLE_RETAIL_SUSPENDABLE_PROCESS part, directly before `class CSpawnedFuncBase`:
// retail's ~CSpawnedFuncBase 0x00CDD4C0 calls this destructor out of line; declared only, so every TU's implicit ~CSpawnedFuncBase is the landed one.
template <> CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer();   // 0x00CDD4F0 (Ego_r.pdb / FableWin.pdb)
