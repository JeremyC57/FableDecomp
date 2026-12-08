# pooltri.py: per pool row (beh_unlanded.tsv) with an isurvey vftable: slots whose target's tracker status is not agree_* / or unlanded
import os,json,sys
exec(open(os.environ['A']+'/tools/vtdiff.py').read().split('sv={')[0])
rec=json.load(open(os.environ['A']+'/trk/rec.json'))
sv={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(os.environ['A']+'/isurvey.tsv')}
for l in open(os.environ['S']+'/w23/beh_unlanded.tsv'):
    a,ln,c=l.rstrip('\n').split('\t')[:3]
    if a not in sv: print(a,c,'NOSURVEY'); continue
    r=sv[a]; s=vt(int(r[7],16)); bad=[]
    for k in range(1,len(s)):
        ad='%08x'%s[k]; st=rec.get(ad,{}).get('status','UNLANDED')
        if not st.startswith('agree') and st not in ('unmeasured',): bad.append(f'{k}:{ad}:{st}')
    print(a,c,len(s),len(bad),' '.join(bad))
