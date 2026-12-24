"""mkinst.py HOME... : the text of stlport/fable_container_instances.h: one switch per home, declarations only. As a module: SW = {HOME: (switch, declaration)}, text(homes)"""
import os,sys,re,glob
sys.path.insert(0,os.environ['KEEP']); A_=sys.argv[1:]; sys.argv[1:]=[]
import tdecl as TD
W=os.environ['W']; SS={}; SHORT={'CCharString':'CCHARSTRING','CWideString':'CWIDESTRING','CIntelligentPointer<CThing>':'CTHINGPOINTER','long':'LONG','bool':'BOOL'}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t'); SS.setdefault(q[0].lower(),q[1])
def sym(h):
    if h in SS: return SS[h]
    for f in glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%h):
        m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read())
        if m: return m[1]
PDB={}
def pdb(n):
    if not PDB:
        for k,f in (('Ego_r.pdb','egor_pdb_names.tsv'),('FableWin.pdb','fablewin_pdb_names.tsv')): PDB[k]={l.rstrip('\n').split('\t')[1] for l in open(W+'/ghidra_out/'+f,errors='replace') if '\t' in l}
    return [k for k in PDB if n in PDB[k]]
def switch(h):
    d=TD.decl(sym(h)); m=re.search(r'std::(\w+)<(.*?), std::allocator<.*>::(~?\w+|operator\S+)(?:<.*>)?\(',d); n=None
    if m and m[1]=='vector' and m[2] in SHORT: n='VECTOR_%s_%s'%(SHORT[m[2]],m[3].strip('_').replace('_M_','').replace('M_','').replace('~','DTOR_').upper())
    if h=='00429f43': n='CACTION_COUNTEDPOINTER_DELETEDATA'
    if h=='004294e2': n='RB_GLOBAL_DECREMENT'
    if h=='004292c0': n='RB_GLOBAL_INCREMENT'
    if h=='0040f020': n='COMPONENTMAP_LOWERBOUND'
    if h=='004365b0': n='COMPONENTMAP_CONST_LOWERBOUND'
    if h=='0042d4d3': n='MAP_ULONG_CUISTATE_INSERT'
    if h=='00cd344a': n='TREE_CCHARSTRING_SCRIPTEDTHING_ERASE'
    if h=='00cd3d2e': n='MAP_CCHARSTRING_SCRIPTEDTHING_INDEX'
    return ('FABLE_RETAIL_INSTANCE_DECL_'+n if n else None),d
def basis(h):
    n=sym(h); p=pdb(n)
    if p: return ', '.join(p)
    k=re.match(r'(.*?@@)(?:[AIQMUE][AB]E|S[AI])',n); k=k and k[1]      # the PDBs are built with another STL: the same member with other iterator types
    q=[x for x in PDB if k and any(y.startswith(k) for y in PDB[x])]
    return ('%s%s the member; the iterator types are STLport 4.6\'s'%(', '.join(q),' name' if len(q)>1 else ' names')) if q else 'STLport 4.6 member that no PDB names; element type from the callers' if 'vector' in n else 'STLport 4.6 member that no PDB names'
def text(H):
    o='''#ifndef FABLE_STLPORT_CONTAINER_INSTANCES_H
#define FABLE_STLPORT_CONTAINER_INSTANCES_H
// Single template instances that Fable.exe calls at their landed homes. Each switch (off by default) declares the instance, so that the
// object of a row that expands the template with another optimize setting keeps no copy of it and calls the home. Declarations only.
// Include this header after the containers and the element types, before the first use of the instance.
'''
    for h in H:
        s,d=switch(h); assert s,h
        o+='#ifdef %s\n// 0x%s %s (%s)\n%s\n#endif\n'%(s,h.upper(),sym(h),basis(h),d)
    return o+'#endif\n'
if __name__=='__main__': print(text(A_))
