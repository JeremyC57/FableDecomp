source $L/ht.sh >/dev/null; export S=SCRATCH L=SCRATCH/lanes/CD2; export FABLE_EXE; cd $L/x24
python3 all.py > all.log 2>&1; grep -v ' EQUAL' all.log | cut -c1-200
bash run7.sh $(cat rows.txt) > rtall.log 2>&1; grep -c 'PASS$' rtall.log; grep -v 'PASS$' rtall.log | cut -c1-600; echo CUDONE
