# psadd.py <shadow> <run>: (BEH56) give the shadow's rebuild/build_candidates.ps1 a [pscustomobject] entry per NEWFILES row (witness sim only)
import sys,os,json
SH,R=sys.argv[1:3]; p=SH+'/rebuild/build_candidates.ps1'
nf={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(R+'/NEWFILES.tsv').read().splitlines()[1:]}
mod={e['address'].lower().replace('0x',''):e['module'] for e in json.load(open(R+'/new_payload.json'))['result']['authored']}
s=open(p,encoding='utf-8-sig').read(); os.remove(p)
blk=''
for a in [x for x in nf if not x.endswith('_test')]:
    src=nf[a].replace('rebuild/src/compiled/',''); tst=nf.get(a+'_test','').replace('rebuild/tests/','')
    blk+=f"    [pscustomobject]@{{\n        Address = '{a}'\n        Module = '{mod[a]}'\n        Source = '{src}'\n        TestSource = '{tst}'\n        PassPattern = '{a}_TEST PASS'\n    }}\n"
i=s.index('    [pscustomobject]@{'); open(p,'w',encoding='utf-8').write(s[:i]+blk+s[i:]); print('psadd',len(blk.split('Address'))-1)
# catalog lines (address name length bytes) for the new rows, from CATADD (an oracle file outside the run dir: it carries bytes)
if os.environ.get('CATADD'):
    c=SH+'/rebuild/oracles/auto-re-candidates.tsv'; t=open(c).read(); os.remove(c)
    add=[l for l in open(os.environ['CATADD']).read().splitlines()[1:] if l.split('\t')[0] in nf]
    open(c,'w').write(t+''.join(x+'\n' for x in add)); print('catadd',len(add))
