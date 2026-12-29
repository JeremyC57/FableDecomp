# lowload.sh : waits until the machine has room for a build or a gate (main's limits); no time limit, one line per 5 minutes. At least 2 GB of disk are free and
# (a) the load is under 16, or (b) main, 2026-12-29: the load is under 22, at least 4 GB of memory are available and at most 3 processes of normal priority (nice under 15) want a processor
# (mean of 5 looks). Preparation runs at nice 19 and gives way by itself; it kept gates waiting before.
busy(){ local t=0 i; for i in 1 2 3 4 5; do t=$((t+$(ps -eo ni,stat,comm --no-headers | awk '$2 ~ /^[RD]/ && $1+0 < 15 && $3!="ps" && $3!="awk"' | wc -l))); sleep 1; done; echo $((t/5)); }
n=0; while :; do l=$(cut -d. -f1 /proc/loadavg); f=$(df -BM --output=avail /tmp | tail -1 | tr -dc 0-9); m=$(awk '/MemAvailable/{print int($2/1024)}' /proc/meminfo)
if [ "$f" -ge 2048 ]; then [ "$l" -lt 16 ] && break; [ "$l" -lt 22 ] && [ "$m" -ge 4096 ] && b=$(busy) && [ "$b" -le 3 ] && { echo "LOWLOAD goes: load $l, normal priority $b, memory $m MB $(date +%T)"; break; }; fi
[ $((n%15)) = 0 ] && echo "LOWLOAD waits: load $l, normal priority ${b:-?}, memory $m MB, free ${f} MB $(date +%T)"; n=$((n+1)); sleep 20; done
