import re
_I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_R2PLAIN_2/'
_R=open(_I+'rows.txt').read().split(); C=[]
for _r in _R:
    _t=open(_I+'src/'+_r+'.cpp').read()
    _m=re.search(r'//\n// -{4} shared retail model for the C3DMeshFile\*Chunk family.*?disagreeing header\.\n',_t,re.S)
    if _m and re.search(r'#include "engine/C3DMeshFile\w+Chunk\.h"',_t): C.append((_r,_m[0],''))
    for _a,_b in (('// std::_Push_heap(std::pair','// std::__push_heap(std::pair'),(' (catalog `_Push_heap`)',''),('// std::sort_heap(SPersistPair* first, SPersistPair* last,','// std::sort_heap(pair* first, pair* last,'),('// std::sort_heap(SDefClassInfoEntry* first, SDefClassInfoEntry* last,','// std::sort_heap(pair* first, pair* last,'),
      ('Identity: the catalog label `_Sort_heap<pair<unsigned long,C3DHelperPoint>*,...>` is propagated over the\n// byte-identical skeleton. The callee','Identity: the callee'),
      ('Identity: the catalog label `_Sort_heap<pair<unsigned long,C3DHelperPoint>*,...>` is propagated over the\n// byte-identical skeleton. Stride','Identity: stride'),
      ("the callee 0x009B8770 (manifest `_Pop_heap<CTestQuest*,\n// ...>`, also propagated) sits","the callee __pop_heap 0x009B8770 sits"),('0x009B77B0 _Push_heap,\n// 0x009B8220 _Adjust_heap','0x009B77B0 __push_heap,\n// 0x009B8220 __adjust_heap'),
      ('(thiscall, key by address;\n// the catalog label names the identical CVectorMap<long, CIntelligentPointer<CThing> > body)','(thiscall, key by address)'),
      ('// Leaf: std::','// std::'),('<SElement24*, Compare>(24-byte elements)',' of '+('pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>' if _r.startswith('00cb') else 'pair<unsigned long, CDefinitionManager::CDefClassInfo>')+' (24 bytes)'),(' (label\n//   "CGameJoystickManager" is wrong)','')):
        if _a!=_b and _a in _t: C.append((_r,_a,_b))
