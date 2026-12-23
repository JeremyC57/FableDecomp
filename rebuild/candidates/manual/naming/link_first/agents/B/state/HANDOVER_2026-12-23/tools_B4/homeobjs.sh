# homeobjs.sh KDIR.. : HEAD objects of the kits' homes that copies.py needs (k10/g/<a>_h)
cd LANEROOT/p9_b4; source ../p9_b4.env; export S LT FABLE_EXE=/opt/fable_retail/Fable.exe
for k in "$@"; do M=$(for h in $(cat $k/homes.txt); do [ -f k10/g/${h}_h/$h.obj ] || [ -f lh/w/${h}_H/$h.obj ] || echo $h; done); [ -n "$M" ] && python3 tools/headobj.py $M; N=$(for h in $(cat $k/homes.txt); do [ -f k10/g/${h}_h/$h.obj ] || [ -f lh/w/${h}_H/$h.obj ] || echo $h; done); echo "HOMEOBJS_END $k missing: $N"; done
