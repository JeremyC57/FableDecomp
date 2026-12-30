# clsrec.py CLASS...: class record of FableWin.pdb (one PDB): bases, members with offsets, member functions in order with access and virtual kind
import sys,os,pickle; sys.path.insert(0,os.environ['L']+'/r2s/tools'); import pdbtypes
P=pdbtypes.T()
for c in sys.argv[1:]:
    r=P.cls(c)
    if not r: print('##',c,'none'); continue
    print('##',c,'bases',r[0])
    for m in r[1]: print('  ',m['access'][:4],m['prop'] or '-',m['slot'] if m['slot'] is not None else '','art' if m.get('artificial') else '',m['text'])
