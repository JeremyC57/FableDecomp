#!/bin/bash
# kitlogs.sh KIT: main, 2026-12-28 (logs/control was missing in the stored C_CARDVEC_1): copies the kit's own logs (k/KIT/kitlogs, k/KIT/harm/logs) with their folders into the kit's
# logs/, then every name under logs/ that README.md or DIFFCOPY_OK.txt gives must be a file or folder of the kit, and every *.py / *.txt / *.log name of DIFFCOPY_OK.txt must be in it. Exit 1 on a miss.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; D=$KITS/$K; [ -d $D ] || { echo "KITLOGS STOP: no kit folder $D"; exit 1; }
mkdir -p $D/logs; for s in $L/k/$K/kitlogs $L/k/$K/harm/logs; do [ -d $s ] && cp -r $s/. $D/logs/; done
python3 - $D <<'E2'
import re,os,sys
D=sys.argv[1]; have={os.path.relpath(os.path.join(p,f),D) for p,_,fs in os.walk(D) for f in fs}; base={os.path.basename(f) for f in have}; miss=[]
for n in ('README.md','DIFFCOPY_OK.txt'):
    p=D+'/'+n
    if not os.path.exists(p): continue
    t=open(p,errors='replace').read()
    for m in set(re.findall(r'(?<![\w/])logs/[\w./-]*\w',t)):
        if m not in have and not os.path.isdir(D+'/'+m): miss.append((n,m))
    if n!='README.md':
        for m in set(re.findall(r'[\w-]+\.(?:py|txt|log)\b',t)):
            if m not in base and not os.path.exists(os.environ['S']+'/wt_coord/rebuild/oracles/'+m): miss.append((n,m))
for x in miss: print('KITLOGS STOP: %s names %s, not in the kit folder'%x)
print('kitlogs %d files under logs/, %d named files missing'%(sum(f.startswith('logs/') for f in have),len(miss))); sys.exit(bool(miss))
E2
