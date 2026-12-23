# whos.py FILE : per address the p7_inflight holder and the newest claim line (from origin's claims file)
import sys,re,glob,os,subprocess
own={}
for l in subprocess.run(['git','show','origin/FullDecomp:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'],capture_output=True,text=True,errors='replace').stdout.split('\n'):
    f=l.split('\t')
    if len(f)<5: continue
    for k in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b',f[2]): own[k.lower()]=(f[0],f[1],f[4],' '.join(f[5:])[:50])
inf={}
for p in glob.glob(os.environ['S_'] if 'S_' in os.environ else os.path.expandvars('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad')+'/p7_inflight/*.txt'):
    for l in open(p,errors='replace'):
        for k in re.findall(r'\b([0-9a-f]{8})\b',l): inf.setdefault(k,set()).add(os.path.basename(p)[:-4])
for a in open(sys.argv[1]).read().split(): print(a,','.join(sorted(inf.get(a,['-']))),own.get(a,'-'))
