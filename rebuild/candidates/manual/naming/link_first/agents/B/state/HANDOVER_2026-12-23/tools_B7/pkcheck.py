# pkcheck.py KDIR.. : every PK_DEBT.tsv line against the builder's own pk_debt_check conditions that read the row (note on the // Pick-any: line, copy unreferenced), and every NEW NEQ copy of neq.txt has a line
import sys,re,os
sys.path.insert(0,'LANEROOT/p9_b7/wt2/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import importlib.util
sp=importlib.util.spec_from_file_location('rb','LANEROOT/p9_b7/wt2/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py'); rb=importlib.util.module_from_spec(sp); sp.loader.exec_module(rb)
B='LANEROOT/p9_b7/'
for k in sys.argv[1:]:
    K=os.path.join(B,k)+'/'; n=bad=0; P=set()   # absolute KDIR allowed
    for l in (open(K+'PK_DEBT.tsv').read().split('\n')[1:] if os.path.exists(K+'PK_DEBT.tsv') else []):
        q=l.split('\t')
        if len(q)<3: continue
        n+=1; P.add((q[0],q[1])); s=open(K+'p/%s.cpp'%q[0],errors='replace').read()
        if not re.search(r'^\s*//\s*Pick-any:.*'+re.escape(q[1]),s,re.M): bad+=1; print(k,q[0],'NO NOTE',q[1][:100])
        o=K+'no/%s.obj'%q[0]
        if os.path.exists(o) and not rb.unreferenced_copy(o,q[1]): bad+=1; print(k,q[0],'REFERENCED',q[1][:100])
    H={(l.split('\t')[1]) for l in (open(K+'HAND.tsv').read().split('\n')[1:] if os.path.exists(K+'HAND.tsv') else []) if l.count('\t')>2 and l.split('\t')[1]!=l.split('\t')[2]}
    for l in (open(K+'neq.txt') if os.path.exists(K+'neq.txt') else []):
        q=l.split()
        if len(q)>8 and q[7]=='NEW' and (q[0],q[8]) not in P: print(k,q[0],'NEW COPY WITHOUT LINE' if q[8] not in H else 'new copy of a retired name (excused by the builder)',q[2],q[6],q[8][:90])
    print('pkcheck',k,n,'lines',bad,'bad')
