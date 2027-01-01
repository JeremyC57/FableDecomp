"""model.py : lines of the kit inputs of C_ONE_LEFT1 that mkkit.py does not know (repeatable)"""
import os
S=os.environ['S']; X=S+'/lanes/ED2/kit_C_ONE_LEFT1/extra/'; W=S+'/wt_ed2/rebuild/oracles/descriptive_names.tsv'
p=X+'MODEL_TESTS.tsv'; L=open(p).read().split('\n')
R={'00ad92e0':'text as at HEAD; only the included row 0x00AD9F10 changes; the test holds its own copy of the function','00ad9f10':'own function as at HEAD; one header switch of the row goes, so that reserve is STLport\'s own again; the test holds its own copy of the function'}
for a in ('00af7b00','00af7c10','00af7c50'): R[a]='the function is as at HEAD, its text stands in the unit that the row includes now; the test holds its own copy of the function'
for i,l in enumerate(L):
    q=l.split('\t')
    if q[0] in R: L[i]='\t'.join((q[0],'HEAD',R[q[0]]))
open(p,'w').write('\n'.join(L))
p=X+'CATALOG_EDITS.tsv'; t=open(p).read(); l='0041cfb2\tCompilerFlags\t-\t/O2 /Oy /W3 /O1 /Oy-\n'; open(p,'w').write(t if l in t else t.rstrip('\n')+'\n'+l)
H={q[0]:q for q in (l.rstrip('\n').split('\t') for l in open(W,encoding='latin1')) if len(q)>2}
N={'01238020':'no row binds a name here any more; the value is a literal of the text (360.0f in DegreesToRadians of 0x00B314E0)','01253d40':'no row binds a name here any more; the value is a literal of the text (51.0f in 0x005BEB57)',
 '01272580':'the name is _PRISON_MINIMAP_CHANGE_Z, a file static of mini_map_display.cpp in all three PDBs','01272584':'the name is _HEADSMANS_HILL_MINIMAP_CHANGE_Y, a file static of mini_map_display.cpp in all three PDBs'}
p=X+'DESCRIPTIVE.tsv'; L=[l for l in open(p).read().rstrip('\n').split('\n') if l.split('\t')[1] not in N]
for a,w in sorted(N.items()): L.append('\t'.join(('delete',a,H[a][1],'proven-name' if a[:5]=='01272' else 'no name',w+' was:'+H[a][1])))
open(p,'w').write('\n'.join(L)+'\n'); print('model.py ok',len(L)-1,'descriptive lines')
