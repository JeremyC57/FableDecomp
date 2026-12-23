"""hdr.py TREE : one opt-out in engine/CTCObjectAugmentations.h (off by default)"""
import sys
p=sys.argv[1]+'/rebuild/include/engine/CTCObjectAugmentations.h'; b=open(p,'rb').read(); nl=b'\r\n' if b'\r\n' in b else b'\n'; t=b.replace(b'\r\n',b'\n').decode('utf-8')
a='template __declspec(noinline) std::vector<ParticleAndEndPoints>::~vector();\n'; assert t.count(a)==1 and 'PARTICLE_VECTOR_DTOR_EXPANDED' not in t
t=t.replace(a,'''#ifndef FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_PARTICLE_VECTOR_DTOR_EXPANDED
'''+a+'''#endif  // per-TU opt-out (row 0x00768210): retail 0x0076BD70 expands this destructor in the range destruction of vector<vector<ParticleAndEndPoints> >
''')
open(p,'wb').write(t.encode('utf-8').replace(b'\n',nl))
