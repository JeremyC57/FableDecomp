# one.sh ROW : compile, compare with Fable.exe, names, copies
cd SCRATCH/lanes/CB3/ne1; for r in "$@"; do echo "== $r"; bash c.sh $r | cut -c1-700; echo $r > r1; bash retail.sh n r1 | cut -c1-700; python3 nm.py n $r 2>&1 | tail -12 | cut -c1-330; bash uk1.sh $r; done
