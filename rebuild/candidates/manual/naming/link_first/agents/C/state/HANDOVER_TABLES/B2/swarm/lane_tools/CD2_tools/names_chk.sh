# names_chk.sh KIT: main's list of names that readers change (r2/names/mk.py chk) on the kit's new objects
source SCRATCH/lanes/CD2/ht.sh; python3 $S/r2/names/mk.py chk $L/b/$1/_work/obj/*.new.obj
