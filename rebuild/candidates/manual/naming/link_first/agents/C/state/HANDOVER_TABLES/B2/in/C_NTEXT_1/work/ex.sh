# ex.sh HEADER [n]: smallest landed sources that include it, preamble only
cd SCRATCH/wt_cb3_t/rebuild/src/compiled; grep -rlE "include \"$1\"" . | xargs ls -S -r | head -${2:-2} | while read f; do echo "-- $f"; grep -E '^ *#(define|include|pragma)' $f | cut -c1-110; done
