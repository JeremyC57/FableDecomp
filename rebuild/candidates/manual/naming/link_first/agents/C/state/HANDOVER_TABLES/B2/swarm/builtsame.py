"""builtsame.py KIT TRIALKITDIR : TABLE_CHANGES.tsv and EXPECTED_MOVES.tsv of the BUILT kit against those of the trial pre-check (the checks before the build judged the trial's tables). Every difference is a thing no check has seen: look at each before the full check. Last line BUILTSAME n."""
import sys
S='SCRATCH/'; K=S+'codex_review/kits/%s/'%sys.argv[1]; T=sys.argv[2].rstrip('/')+'/'; n=0
rd=lambda p,c:{tuple(l.split('\t')[:c]) for l in open(p,encoding='latin1').read().replace('\r','').split('\n') if l}
for f,c in(('TABLE_CHANGES.tsv',3),('EXPECTED_MOVES.tsv',3),('NOHOME_BOOK.tsv',2)):
    try: a,b=rd(K+f,c),rd(T+f,c)
    except FileNotFoundError as e: print('no',e.filename); continue
    for x in sorted(a-b): n+=1; print(f,'only built',*x)
    for x in sorted(b-a): n+=1; print(f,'only trial',*x)
print('BUILTSAME',n)
