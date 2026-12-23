"""inputs.py ROOT : E1_CLEAR_1.tsv, DESCRIPTIVE, LABELS, MANIFEST_RELABEL, EXPECTED_MOVES from basis.json, B's descriptive lines and the texts in ROOT"""
import os,re,json,glob,sys
K=os.environ['KEEP']+'/CLEAR_1/'; root=sys.argv[1]; B=json.load(open(K+'basis.json')); rows=open(K+'rows.txt').read().split(); man={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t'); man[q[0]]=(q[1],q[2])
bd={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(K+'O2_CLEAR_descriptive.tsv')}
have={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace')}
T=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; D=['action\taddress\tsymbol\tbasis\tnote']; L=['address\tname\tevidence']; M=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']; E=['address\tfrom\tto']
for a in rows:
    if a in('007ae3d0','006096e0'): continue
    leaf=re.search(r'// Leaf: (\S+)',open(glob.glob(root+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],errors='replace').read())[1]; kind=re.match(r'\?clear@\?\$(\w+)@',leaf)[1]
    T.append('\t'.join((a,'ED1','self','self','hand_port',leaf,a,'')))
    if a in B:
        why,e=B[a][4],B[a][5]; D.append('\t'.join(('replace' if a in have else 'add',a,leaf,'one-source:callee-tree','%s::clear over the landed _M_erase 0x%s. %s No PDB set lists this STLport instance.'%(kind,e.upper(),why)))); E.append(a+('\tgenerated_linkonly' if a=='004ab570' else '\tstandin')+'\tagree_descriptive'); ev='callee 0x'+e.upper()
    else:
        q=bd[a]; assert q[2]==leaf,a; assert a in have,a; D.append('\t'.join(('replace',a,leaf,q[3],q[4]))); ev='pair order corrected 2026-12-23'
    L.append('\t'.join((a,'std::%s::clear'%kind,'descriptive (STLport instance): '+ev)))
    if man[a]!=('clear','std::'+kind): M.append('\t'.join((a,'std::'+kind,'clear',man[a][0],man[a][1])))
D=[l if not l.startswith('replace') else '\t'.join(l.split('\t')[:4]+['%s; was:%s'%(l.split('\t')[4],have[l.split('\t')[1]])]) for l in D]
for f,x in (('E1_CLEAR_1',T),('DESCRIPTIVE',D),('LABELS',L),('MANIFEST_RELABEL',M)): open(K+f+'.tsv','w').write('\n'.join(x)+'\n'); print(f,len(x)-1)
