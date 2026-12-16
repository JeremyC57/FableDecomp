# queue_kit.py KIT [hold]: read the kit README's landing block from wt_coord and append (or hold) its queue line.
import re,sys,os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_coord'
K=sys.argv[1]; r=open(W+'/rebuild/candidates/manual/pending/2026-12-15_plan3/%s/README.md'%K).read()
subj=re.search(r"[Qq]ueue subject:?\**:?\s*`([^`]*)`",r).group(1)
body=''
m=re.search(r"- \**Body:?\**:?\s*`([^`]*)`",r)
if m: body=m.group(1)
else:
    tail=re.split(r"\bBody:",r,1)
    if len(tail)>1:
        lines=[]
        for l in tail[1].split('\n'):
            t=l.strip()
            if not t and lines: break
            if t.startswith('#'): break
            if t.startswith('> '): t=t[2:]
            if t: lines.append(t)
        body=' '.join(lines)
subj=re.sub(r'\s*\((PLAN\d )?kit %s\)$'%K,'',subj)+' (PLAN4 kit %s)'%K
line='\t'.join([K,subj,body,'rebuild/candidates/manual/pending/2026-12-15_plan3','p3','PLAN4, kit '+K])+'\n'
dst=S+('/hold_%s.txt'%K if len(sys.argv)>2 else '/landq.txt')
open(dst,'w' if len(sys.argv)>2 else 'a').write(line); print(subj); print('body chars',len(body),'->',dst)
