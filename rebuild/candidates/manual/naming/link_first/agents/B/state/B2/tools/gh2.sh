#!/bin/bash
# gh.sh SELF "DEFINES" "INCLUDES" : candidate = fcdefs + given defines + rebuild_abi + fable_containers + includes + explicit instantiation of the bound spelling; grade + pa vs binders
source $S/p9_b2.env; T=$S/p9_b2/tools; a=$1
awk -F'\t' -v a=$a '$2==a' $S/p9_b2/bind.tsv | head -1 | while IFS=$'\t' read sp t rows; do
  c=${OUTD:-$S/p9_b2/k74/src}/g_$a.cpp; mkdir -p $(dirname $c); : > $c.tmp
  for d in $2; do echo "#define $d" >> $c.tmp; done
  echo "#include \"rebuild_abi.h\"" >> $c.tmp; echo "#include \"stlport/fable_containers.h\"" >> $c.tmp; for i in $3; do echo "#include \"$i\"" >> $c.tmp; done
  echo "template $(python3 -c "
import re,subprocess,sys
d=subprocess.run(['llvm-undname',sys.argv[1]],capture_output=True,text=True).stdout.strip().splitlines()[-1]
for k in ('public: ','private: ','protected: ','static ','virtual ','__thiscall '): d=d.replace(k,'')
d=re.sub(r'\b(class|struct|union|enum) ','',d)
while '>>' in d: d=d.replace('>>','> >')
print(d)" "$sp");" >> $c.tmp
  mv $c.tmp $c; python3 $T/fcdefs.py "$sp" $c; sed -i "1i // Leaf: $sp" $c
  echo "$a $(bash $T/cand.sh $c $a $rows | tr '\n' ' ')"
done
