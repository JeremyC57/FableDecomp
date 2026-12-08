# nfiles.py <run>: nS-form files for a graded new-row run: SELF_SYMBOLS.tsv, NEWFILES.tsv, empty TABLE_CHANGES / EXPECTED_MOVES unless present (from payload.json)
import sys,os,json
R=sys.argv[1]; p=json.load(open(R+'/payload.json'))
ss=['address\tsymbol\tstatus\tleaf_given'];nf=['address\tpath']
for e in p['result']['authored']:
    a=e['address']; m=e['module'].replace('::','').replace('_',''); nm=e['name']
    ss.append(f"{a}\t{e['leaf']}\tRELOCATION_MATCH\t{e['leaf']}")
    nf.append(f'{a}\trebuild/src/compiled/{a[:2]}/{a[2:4]}/{m}_{nm}_{a}.cpp'); nf.append(f'{a}_test\trebuild/tests/{a[:2]}/{a[2:4]}/{m}_{nm}_{a}_test.cpp')
open(R+'/SELF_SYMBOLS.tsv','w').write('\n'.join(ss)+'\n'); open(R+'/NEWFILES.tsv','w').write('\n'.join(nf)+'\n')
for f,h in (('TABLE_CHANGES.tsv','action\tsymbol\ttarget\twitness\tnote'),('EXPECTED_MOVES.tsv','address\told\tnew')):
    if not os.path.exists(R+'/'+f): open(R+'/'+f,'w').write(h+'\n')
