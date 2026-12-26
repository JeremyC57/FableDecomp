"""listrows.py KIT.. : lines of a kit's lists whose address is no row of the kit (gate step 7d stops on HOME_CHANGE.tsv); reads the kit folder, else r/KIT + extra/KIT"""
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'
for K in sys.argv[1:]:
    X=S+'codex_review/kits/%s/'%K; b=os.path.exists(X+'rows.txt'); rows=set(open(X+'rows.txt' if b else L+'r/%s/in.txt'%K).read().split()); n=0
    for d in ([X] if b else [])+[L+'extra/%s/'%K]:
        for f in ('HOME_CHANGE.tsv','TO_STRONG.tsv','CATALOG_EDITS.tsv','VT_GONE.tsv','SELF_MULTI_OK.tsv'):
            if not os.path.exists(d+f): continue
            for l in open(d+f):
                a=l.split('\t')[0].strip()
                if len(a)==8 and all(c in '0123456789abcdef' for c in a) and a not in rows: print('LISTROWS',K,f,a,'no row of the kit'); n+=1
    print('LISTROWS',K,'built' if b else 'draft','stray lines',n)
