# go.sh ROW..: record; shows the logs or what is wrong (a crash is run again with the log written as it goes)
cd SCRATCH/lanes/CB3/nc6/tst; W=${WID:-700}; for r in "$@"; do WID=60000 timeout 100 nice -n 19 bash env.sh python3 tg.py record $r </dev/null > rec/$r.out 2>&1
if grep -q "Unhandled" rec/$r.out; then ECHO=1 WID=60000 timeout 100 nice -n 19 bash env.sh python3 tg.py record $r </dev/null > rec/$r.out 2>&1; python3 - $r <<'P'
import sys,re
t=open('rec/%s.out'%sys.argv[1]).read();i=min([j for j in (t.find(x) for x in ('Unhandled','Modules:','Register dump','process  tid','Threads:')) if j>=0]);i=max(i,0);a=t[:i];print('==',sys.argv[1],'CRASH after case',a.count('@@log'),a[-900:],re.sub(r'\n[\s\S]*','',t[i:])[:200])
P
else tail -${LN:-40} rec/$r.out | cut -c1-$W; fi; done
