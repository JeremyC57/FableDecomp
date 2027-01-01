# one.sh ROW GENSCRIPT FUNC : compile one text of w/12w and compare own function with HEAD's object, then chk
python3 $S/keep/ED6/w12/$2 && echo $1 > w/12w/t1 && python3 -B sample.py w/12w/t1 w/12w w/12w/ts | tail -12 | cut -c1-900
[ -f w/12w/th/obj/$1.obj ] || { echo $1 > w/12w/t2; python3 -B sample.py w/12w/t2 $W w/12w/th | tail -3; }
[ -f w/12w/ts/obj/$1.obj ] && bash $S/keep/ED6/dd.sh w/12w/th/obj/$1.obj w/12w/ts/obj/$1.obj $3 | head -${4:-60}
[ -f w/12w/ts/obj/$1.obj ] && CHKW=900 python3 -B chk.py w/12w $1 2>&1 | cut -c1-1500
