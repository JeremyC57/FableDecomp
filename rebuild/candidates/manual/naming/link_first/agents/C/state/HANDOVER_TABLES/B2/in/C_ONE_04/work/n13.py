"""n13.py : 007ea2f0 and 007ea490 (tc_targeted.cpp, defined once in the unit of 007ea580) as thin rows; CSmallVector::Clear protected in 006fcb30 as in the PDBs"""
from n10h import *
L={'007ea2f0':None,'007ea490':'?GetTargetPoint@CTCTargeted@@QBE?AVC3DVector@@JM@Z'}
for a,leaf in L.items():
    h=rd(W+'rebuild/src/compiled/'+ent[a]['Source']); c=[]
    for l in h.split('\n'):
        if l.startswith('//'): c.append(l)
        elif l.strip() and not l.startswith('//'): break
    if leaf: c=['// Leaf: '+leaf if l.startswith('// Leaf:') else l for l in c]
    wr(p(a),'\n'.join(c)+'\n// TU: tc_targeted.cpp (FableWin.pdb). GetAllTargetPoints 0x007EA580 of the same file needs this body in sight; the unit of that row defines both,\n//   and is included below with no code of its own (Option S).\n#include "../src/compiled/%s"\n'%ent['007ea580']['Source'])
ed('006fcb30',('    void Clear()\n    {\n        delete[] Start;\n        Start = 0;\n        Size = 0;\n    }\n','protected:\n    void Clear()\n    {\n        delete[] Start;\n        Start = 0;\n        Size = 0;\n    }\npublic:\n'))
