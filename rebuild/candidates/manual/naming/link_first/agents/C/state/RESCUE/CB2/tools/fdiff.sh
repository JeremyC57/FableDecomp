# fdiff.sh OBJ REGEX ADDR : one function of an object against Fable.exe, addresses of calls and jumps left out; the text behind the function's end in Fable.exe is cut at the object's length
f() { sed -E 's/^ *([0-9a-f]+) /\1 /; s/(j[a-z]+|call) 0x[0-9a-f]+/\1/; s/^[0-9a-f]+ //'; }
python3 $L/tools/objdis.py $1 "$2" </dev/null 2>/dev/null | sed 1d > $L/tmp/fd.a; n=$(grep -c . $L/tmp/fd.a); diff <(f < $L/tmp/fd.a) <(python3 $L/tools/rdis.py $3 </dev/null | sed 1d | head -$n | f) && echo "FDIFF $3 same ($n instructions)"
