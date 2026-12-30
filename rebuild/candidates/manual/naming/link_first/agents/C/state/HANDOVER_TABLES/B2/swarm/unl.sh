S=SCRATCH; cd $S
nice -n 10 python3 swarm/unlinkpending.py wt_cd2_t
for w in wt_cd2_t wt_census; do echo "$w linked left $(find $w/rebuild/candidates/manual/pending -type f -links +1 | wc -l)"; git -C $w update-index -q --really-refresh; echo "$w status $(git -C $w status --porcelain -uno | wc -l)"
( cd $w; git ls-files -s rebuild/candidates/manual/pending | sed 's/^[0-9]* \([0-9a-f]*\) [0-9]\t/\1\t/' > ../swarm/idx_$w; cut -f2 ../swarm/idx_$w | git hash-object --no-filters --stdin-paths > ../swarm/hsh_$w; cut -f1 ../swarm/idx_$w | paste - ../swarm/hsh_$w ../swarm/idx_$w | awk -F'\t' '$1!=$2{n++; if(n<4)print} END{print "content differs from the index:",n+0,"of",NR}' ); rm swarm/idx_$w swarm/hsh_$w; done; df -m / | tail -1; echo UNLDONE
