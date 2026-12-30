# homename.sh NAMES.tsv OBJDIR ROWS: slot-0 homes of the class tables in the objects whose own row has another name (HOME_NAME lines of vtgate2; the kit's names count)
source SCRATCH/lanes/CD2/ht.sh; export FABLE_EXE VTG_HEAD_BINDINGS=$W/rebuild/oracles/reloc_bindings.tsv VTG_EXTRA=$1
for r in $(cat $3); do python3 -B $LT/coordinator/vtgate2.py $2/$r.obj 2>&1 | grep -a "HOME_NAME" | sed "s/^/$r /"; done | awk '{r=$1; $1=""; a[$0]=a[$0]" "r} END{for(k in a) print k" |"a[k]}' | sort | cut -c1-330
