# ev.py ADDR... : EVIDENCE_ALL row fields, non-empty, one per line
import csv,sys
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
ev={r['address'].lower():r for r in csv.DictReader(open(S+'/research/pilot/EVIDENCE_ALL.tsv'),delimiter='\t')}
for a in sys.argv[1:]:
    r=ev.get(a.lower())
    print('=====',a)
    if not r: print('none'); continue
    for k,v in r.items():
        if v: print(f'  {k}: {v[:400]}')
