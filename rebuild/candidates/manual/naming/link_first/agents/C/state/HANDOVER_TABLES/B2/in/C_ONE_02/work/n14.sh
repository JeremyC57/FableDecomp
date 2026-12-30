source ./e2.sh; for a in 006f9560 00810f90 00877160 008d15b0 008e7e10; do (cd w/C_ONE_02.bk14 && find . -name "*_$a.cpp") | while read f; do cp w/C_ONE_02.bk14/$f w/C_ONE_02/rebuild/${f#./}; done; done
python3 -B n14.py && bash gow.sh 006f9560 00810f90 00877160 008d15b0 008e7e10
cp w/C_ONE_02.bk14/include/engine/CEnginePrimitiveAnimatingMesh.h w/C_ONE_02/rebuild/include/engine/   # go.sh runs hdrmin.py, which does not know the header of n11.py
