# cc.sh NAME ADDR REGEX : one function of v/NAME.obj against Fable.exe
norm() { sed -E 's/^ *[0-9a-f]+:? +//; s/(j[a-z]+|call) 0x[0-9a-f]+/\1/'; }
python3 $L/tools/objdis.py $R/v/$1.obj "$3" </dev/null 2>/dev/null > $R/a.txt; python3 $L/tools/rdis.py $2 </dev/null > $R/b.txt; echo "$1 $2 $3 $(diff <(norm < $R/a.txt|sed 1d) <(norm < $R/b.txt|sed 1d) | grep -c '^[<>]')"
