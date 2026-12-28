# heads.py : the comment lines of the 7 rows (exec'd by mk.py; HD[address])
_P='CStringParser& parser, error_handler, use_defaults, pdef_manager, psymbols, pstring_to_clear'
X={
'009badd0':('CPersistContext('+_P+') -- a context that loads from text: Init with the same parameters','??0CPersistContext@@QAE@AAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV2@@Z',6,8),
'009ba9d0':('Init('+_P+') -- set the context up to load from text','?Init@CPersistContext@@QAEXAAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV3@@Z',33,44),
'009bb0d0':('CleanOutLine(start, end) -- blanks over the letters from start to end of the string to clean, line ends stay','?CleanOutLine@CPersistContext@@IAEXJJ@Z',196,208),
'009bb110':('TransferVectorLoadText(name, vec) -- carry out every command of the vector `name` in the text: .Add(value); .resize(n); .clear(); [i] value; -- and blank it out','?TransferVectorLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableVectorGenericType@@@Z',230,388),
'009bba40':('TransferObjectLoadText(name, comp) -- read the value behind every place of `name` in the text up to its semicolon and blank it out','?TransferObjectLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z',405,427),
'009bbcc0':('TransferSubComponentLoadText(name, comp) -- load every `name.<text>;` through a context of its own and blank it out; without one the component takes its defaults from an empty text','?TransferSubComponentLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableSubComponentGenericType@@@Z',441,495),
'009bc120':('TransferVectorOfSubComponentsLoadText(name, comp) -- carry out `name.resize(n);` and `name[i].<text>;`, the text of an element through a context of its own, and blank them out','?TransferVectorOfSubComponentsLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableVectorOfSubComponentsGenericType@@@Z',500,584)}
W_='''// They stand in one file because the loaders expand CleanOutLine, and two of them the constructor, which Fable.exe has at addresses
// of their own as well.
'''
HD={}
for a,(d,s,x,y) in X.items():
    h='// CPersistContext::%s\n// Leaf: %s\n// Retail: Fable.exe @ 0x%s; lib_persist_context.cpp lines %d to %d (FableWin.pdb).\n'%(d,s,a.upper(),x,y)
    if a=='009badd0': h+='// This file holds %d functions of lib_persist_context.cpp in the order of their source lines:\n'%len(X)+''.join('//   0x%s lines %d to %d CPersistContext::%s\n'%(q.upper(),v[2],v[3],v[0].split(' -- ')[0]) for q,v in sorted(X.items(),key=lambda i:i[1][2]))+W_
    HD[a]=h
