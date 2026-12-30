cd SCRATCH/lanes/CD2/nt2; . ./env.sh
[ "$1" = h ] && { bash hobj.sh; ls obj/h/*.obj | wc -l; }
rm -f obj/n/*.obj; python3 all.py > out/all.txt 2>&1; grep -vc EQUAL out/all.txt; echo ALLDONE
