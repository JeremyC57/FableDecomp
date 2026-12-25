# after_note.py KIT : r/KIT/checks_note.tsv (text in the README line, text to put behind it) into both README files, once
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; f=S+'lanes/CB2/r/%s/checks_note.tsv'%K
if os.path.exists(f):
    for p in (S+'codex_review/kits/%s/README.md'%K,S+'lanes/CB2/extra/%s/README.md'%K):
        t=open(p).read()
        for l in open(f):
            a,b=l.rstrip('\n').split('\t'); assert t.count(a)==1,(a,t.count(a)); t=t if b in t else t.replace(a,a+' '+b)
        open(p,'w').write(t); print('note in',p.split('/')[-2])
