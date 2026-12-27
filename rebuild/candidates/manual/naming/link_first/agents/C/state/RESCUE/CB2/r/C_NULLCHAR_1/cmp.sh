norm() { sed -E 's/^ *[0-9a-f]+:? +//; s/(j[a-z]+|call) 0x[0-9a-f]+/\1/'; }
python3 $L/tools/objdis.py $R/e/$1.obj "$2" > $R/a.txt; python3 $L/tools/rdis.py $1 </dev/null > $R/b.txt; diff <(norm < $R/a.txt) <(norm < $R/b.txt)
