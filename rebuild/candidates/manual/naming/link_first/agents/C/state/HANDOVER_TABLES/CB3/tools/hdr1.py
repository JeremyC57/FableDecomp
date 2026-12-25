p='rebuild/include/engine/CSpawnedFuncBase.h'; t=open(p,newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
k='namespace NScript { class CPredicateBase; }'+nl+'class CSpawnedFuncBase : public'
assert t.count(k)==1
b='''// Retail's ~CSpawnedFuncBase 0x00CDD4C0 calls this destructor out of line. Declared only, so that the implicit ~CSpawnedFuncBase of every
// file that includes this header is the landed one (it called an inlined copy before). Name: Ego_r.pdb and FableWin.pdb.
template <> CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer();   // 0x00CDD4F0
'''.replace('\n',nl)
t=t.replace(k,k.split(nl)[0]+nl+b+k.split(nl)[1]); open(p,'w',newline='').write(t)
