"""pdbmem.py CLASS..: data members of a class with offset, access and full type (const kept) from FableWin.pdb"""
import sys,os,struct; sys.path.insert(0,os.environ['L']+'/r2s/tools'); import pdbtypes
P=pdbtypes.T(); u4=lambda b,o:struct.unpack_from('<I',b,o)[0]
for c in sys.argv[1:]:
    print('##',c)
    if c not in P.full: print('   none'); continue
    k,b=P.t[P.full[c]]
    for f in P.fields(u4(b,4)):
        if f[0]=='member': print('   +0x%02x %s %s'%(f[2],{1:'priv',2:'prot',3:'publ'}.get(f[4]),P.ty(f[3],f[1])))
