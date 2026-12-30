# n.sh: writes all hand texts again; n9.py works on the snapshot w/pre9 (the texts after n8.py)
source ./e8.sh; rm -rf w/C_ONE_08/rebuild/src; for r in $(cat w/C_ONE_08/rows); do for f in $(cd texts; ls rebuild/src/compiled/*/*/*_$r.cpp 2>/dev/null); do mkdir -p w/C_ONE_08/$(dirname $f); cp texts/$f w/C_ONE_08/$f; done; done; for x in n1.py n2.py n3.py n4.py n5.py n6.py n7.py n8.py; do [ -f $x ] && { python3 -B $x || echo "FAIL $x"; }; done
for r in 005959ab 0064b6da 00655bc4 0086d980 0086d9d0; do f=$(cd texts; ls rebuild/src/compiled/*/*/*_$r.cpp); cp texts/$f w/C_ONE_08/$f; done
rm -rf w/pre9; mkdir -p w/pre9/rebuild; cp -r w/C_ONE_08/rebuild/src w/pre9/rebuild/
for x in n9.py n10.py n11.py n12.py n13.py n14.py n15.py n16.py n17.py; do [ -f $x ] && { python3 -B $x || echo "FAIL $x"; }; done
for r in $(cat kits/leave.txt); do rm -f w/C_ONE_08/rebuild/src/compiled/*/*/*_$r.cpp w/C_ONE_08/rebuild/tests/*/*/*_${r}_test.cpp; done   # rows of C_NHARD_4
true
