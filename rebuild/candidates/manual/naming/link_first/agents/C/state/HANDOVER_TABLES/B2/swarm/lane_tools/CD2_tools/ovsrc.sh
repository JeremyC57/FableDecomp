# ovsrc.sh DIR: DIR/src laid over the trial tree DIR/t. t/rebuild/src gets a folder of its own: links down to the family folders, real copies of the families that are written. Never writes through a link.
S=SCRATCH; L=$S/lanes/CD2; W=$L/tree/rebuild; T=$1/t/rebuild
if [ -L $T/src ]; then rm $T/src; mkdir -p $T/src/compiled; for x in $W/src/*; do [ $(basename $x) = compiled ] || ln -s $x $T/src/; done
  for h in $W/src/compiled/*; do ln -s $h $T/src/compiled/; done; fi
for f in $1/src/*.cpp; do r=$(basename $f .cpp); h=${r:0:2}; m=${r:2:2}
  if [ -L $T/src/compiled/$h ]; then rm $T/src/compiled/$h; mkdir $T/src/compiled/$h; for x in $W/src/compiled/$h/*; do ln -s $x $T/src/compiled/$h/; done; fi
  if [ -L $T/src/compiled/$h/$m ]; then rm $T/src/compiled/$h/$m; cp -r $W/src/compiled/$h/$m $T/src/compiled/$h/$m; fi
  d=$(ls $T/src/compiled/$h/$m/*_$r.cpp); [ "$(realpath $d)" = "$(realpath $1)/t/rebuild/src/compiled/$h/$m/$(basename $d)" ] || { echo "STOP $d stands outside the trial tree"; exit 1; }
  rm $d; cp $f $d; done
