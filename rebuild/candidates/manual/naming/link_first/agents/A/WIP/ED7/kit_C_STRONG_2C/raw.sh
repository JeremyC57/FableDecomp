# raw.sh VARIANT OBJNAME FLAGS.. : the same file with exactly these flags (the base /O2 /Oy /W3 is NOT added)
V=$1; O=$2; shift 2; (cd $W; FABLE_ROOT=$W FABLE_REPO=$W timeout -k 2 40 nice -n 10 python3 -I -B $OLDPWD/ccraw.py $OLDPWD/o/dfm_$V.cpp $OLDPWD/o/$O.obj "$@" 2>&1 | head -5); python3 order.py o/$O.obj
