from hx import *
N={l.split('\t')[0]:l.split('\t')[2] for l in open('ADDR_ADD.tsv') if l.count('\t')>2}
# two more CVectorMap::Sort instances of FableWin.pdb, twins of the landed 0x006BF700 (they stood under the propagated label CGuiVarTransferBool::TransferToGui)
def S(a,own,callee,elem,tail,inc,pre=''):
    put(a,'// %s::Sort() -- sorts the pairs by key and clears the dirty flag\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s. Callee: std::sort of the pair range 0x%s, which fixes the element type.\n// Name: FableWin.pdb lists this instance. The older text called it CGuiVarTransferBool::TransferToGui, a propagated label.\n// Layout: %s; vector +0x00, Compare +0x0C, Dirty +0x0D.\n%s%s\n%stemplate void %s::Sort();\n'%(own,N[a],a.upper(),callee.upper(),elem,tail,inc,pre,own))
S('005e3d50','CVectorMap<unsigned long, CAnimationEntry>','005e3cd0','the {unsigned long, CAnimationEntry} pairs',d('CVECTORMAP_SORT STLP_SORT_FASTCALL CDEFSTRINGTABLE CCHARSTRING ANIMCOMPONENT DEF_CLASS_BASE CIVCOUNTEDPOINTER'),i('stlport/fable_containers.h CAnimationEntry CVectorMap'))
S('006a3f80','CVectorMap<long, CIntelligentPointer<CThing> >','006a3f20','the {long, CIntelligentPointer<CThing>} pairs',d('CVECTORMAP_SORT STLP_SORT_FASTCALL CINTELLIGENTPOINTER CINTELLIGENTPOINTER_COPY CINTELLIGENTPOINTER_ASSIGN'),i('stlport/fable_containers.h CIntelligentPointer CVectorMap'),'class CThing;\n')
