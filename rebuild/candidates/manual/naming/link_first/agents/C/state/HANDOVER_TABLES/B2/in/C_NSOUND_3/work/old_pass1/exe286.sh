# exe286.sh: all rows against Fable.exe with the two shared tools exe.py and retail.sh; names of this kit and of C_NSOUND_2 from their tables
S=SCRATCH;L=$S/lanes/CD2; cd $L/n3; rm -rf out/a; mkdir -p out/a/src out/a/obj; python3 exe286.py; A=$L/n3/out/a
python3 $S/swarm/tool/exe.py C_NSOUND_3 $A/src $A/obj $A/rows.txt $A/SELF.tsv $A/NAMES.tsv > out/exe.txt 2>&1; echo "exe.py rc $?" >> out/exe.txt
bash $S/swarm/tool/retail.sh C_NSOUND_3 $A/src $A/obj $A/rows.txt $A/SELF.tsv $A/NAMES.tsv > out/retail286.txt 2>&1; echo "retail.sh rc $?" >> out/retail286.txt; tail -n 2 out/exe.txt; tail -n 2 out/retail286.txt
python3 $S/swarm/namepairs.py $L/in/C_NSOUND_3 $L/tree > out/namepairs.txt; tail -1 out/namepairs.txt   # new names of homes that are no row of the kit
