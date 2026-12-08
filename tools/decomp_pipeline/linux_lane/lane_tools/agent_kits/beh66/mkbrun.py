# mkbrun.py <batchdir> <rundir> <tag>: nS1-form run files from a graded batch (rows/, tests/, rows.txt, rows.tsv, payload.json, SELF_SYMBOLS.tsv,
# NEWFILES.tsv (catalog-style paths), spec.tsv (address module length self relocsyms), empty TABLE_CHANGES / EXPECTED_MOVES unless present)
import sys,os,json,re,shutil,subprocess,glob
B,R,tag=sys.argv[1:4]; os.makedirs(R+'/rows',exist_ok=True); os.makedirs(R+'/tests',exist_ok=True); os.makedirs(R+'/logs',exist_ok=True)
p=json.load(open(B+'/payload.json')); L=os.environ.get('LVW','')
shutil.copy(B+'/payload.json',R); shutil.copy(B+'/rows.tsv',R)
rows=[];ss=['address\tsymbol\tstatus\tleaf_given'];nf=['address\tpath'];spec=[]
for e in p['result']['authored']:
    a=e['address']; rows.append(a)
    open(f'{R}/rows/{a}.cpp','w').write(e['source_cpp']); open(f'{R}/tests/{a}_test.cpp','w').write(e['test_cpp'])
    ss.append(f"{a}\t{e['leaf']}\tRELOCATION_MATCH\t{e['leaf']}")
    m=e['module'].replace('::','').replace('_',''); nm=e['name']
    nf.append(f'{a}\trebuild/src/compiled/{a[:2]}/{a[2:4]}/{m}_{nm}_{a}.cpp'); nf.append(f'{a}_test\trebuild/tests/{a[:2]}/{a[2:4]}/{m}_{nm}_{a}_test.cpp')
    o=glob.glob(f'{L}/*/*/{a}/{a}.obj')
    rs=[]
    if o:
        out=subprocess.run(['llvm-objdump','-dr','--disassemble-symbols='+e['leaf'],o[0]],capture_output=True,text=True).stdout
        for x in re.findall(r'IMAGE_REL_I386_\w+\s+(\S+)',out):
            if x not in rs and not x.startswith('$'): rs.append(x)
    ln=[l.rstrip('\n').split('\t')[3] for l in open(B+'/rows.tsv') if l.startswith(a)][0]
    spec.append(f"{a}\t{e['module']}\t{ln}\t{e['leaf']}\t{';'.join(rs+[e['leaf']])}")
open(R+'/rows.txt','w').write('\n'.join(rows)+'\n'); open(R+'/SELF_SYMBOLS.tsv','w').write('\n'.join(ss)+'\n')
open(R+'/NEWFILES.tsv','w').write('\n'.join(nf)+'\n'); open(R+'/spec.tsv','w').write('\n'.join(spec)+'\n')
for f,h in (('TABLE_CHANGES.tsv','action\tsymbol\ttarget\twitness\tnote'),('EXPECTED_MOVES.tsv','address\told\tnew')):
    if not os.path.exists(R+'/'+f): open(R+'/'+f,'w').write(h+'\n')
print(len(rows),'rows ->',R)
