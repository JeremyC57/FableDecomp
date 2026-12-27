# queue_kit.py KIT [hold]: (PLAN5) QK_DIR / QK_TAG / QK_PLAN pick the kit folder, e.g. QK_DIR=rebuild/candidates/manual/pending/2026-12-17_codex_plan5 QK_TAG=cx for Codex kits. Read the kit README's landing block from wt_coord and append (or hold) its queue line.
import re,sys,os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_coord'
KD=os.environ.get('QK_DIR','rebuild/candidates/manual/pending/2026-12-15_plan3'); TG=os.environ.get('QK_TAG','p3'); PL=os.environ.get('QK_PLAN','PLAN5')
K=sys.argv[1]; r=open(W+'/'+KD+'/%s/README.md'%K).read()
_m=re.search(r"[Qq]ueue subject:?\**:?\s*`([^`]*)`",r) or re.search(r"[Qq]ueue subject:?\**:?\s*(land:[^\n]*)",r)
if not _m: _m=re.search(r"[Qq]ueue subject:?\**:?\s*([^`\n]+)",r)
if not _m: sys.exit('NOT QUEUED: no "Queue subject" line in the README of '+K)
subj=_m.group(1).strip()
if not subj.startswith('land:'): subj='land: '+subj
body=''
m=re.search(r"- \**Body:?\**:?\s*`([^`]*)`[ \t]*(?:\n|$)",r) or re.search(r"- \**Body:?\**:?[ \t]*(\S[^\n]*)",r)   # a text that only begins with a quoted word is taken whole
if m: body=m.group(1).replace('`','')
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
subj=re.sub(r'\s*\((PLAN\d )?kit %s\)$'%K,'',subj)+' (%s kit %s)'%(PL,K)
line='\t'.join([K,subj,body,KD,TG,PL+', kit '+K])+'\n'
dst=S+('/hold_%s.txt'%K if len(sys.argv)>2 else '/landq.txt')
open(dst,'w' if len(sys.argv)>2 else 'a').write(line); print(subj); print('body chars',len(body),'->',dst)
