# t.sh STAGE ROWS : tests with the object of STAGE/on
cd $N; KEEP=$S/keep/ED7 FABLE_ROOT=$W FABLE_REPO=$W python3 -B $S/keep/ED6/U3/tests/tt7.py "$@" 2>&1 </dev/null | cut -c1-400
