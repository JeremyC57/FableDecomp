# adiff.sh KIT ROW SIZE 'SYMPAT' : side-by-side assembler diff, Fable.exe (left) against the trial object (right), addresses blanked
. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; O=$L/r/$1/e/$2.obj
python3 $L/tools/disas.py 0x$2:$3 | sed 1d | awk '{$1="";print}' | sed -E 's/0x[0-9a-f]{6,8}.*/ADDR/;s/ptr //g;s/ +$//;s/^ //;s/, /,/g' | sed -E 's/^(j[a-z]+) .*/\1/' > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/ad.l
objdump -dr -M intel --no-show-raw-insn $O | awk -v p="$4" '/^[0-9a-f]+ </&&!/<\$L/{on=index($0,p)>0} on&&/^ +[0-9a-f]+:\t/' | grep -v "IMAGE_REL\|dir32\|DISP32" | sed -E 's/^ +[0-9a-f]+:\t//;s/ +/ /g;s/ptr |PTR //g;s/ *<.*//;s/DWORD/dword/g;s/BYTE/byte/g;s/ds://;s/dword 0x0$/dword [ADDR/' | sed -E 's/^(j[a-z]+) .*/\1/;s/ +$//;s/,/,/g' > $L/ad.r
python3 - $L/ad.l $L/ad.r <<'P'
import sys,difflib,re
n=lambda l: re.sub(r'\b0x([0-9a-f]+)\b',lambda m:str(int(m[1],16)),re.sub(r'\s*([+*-])\s*',r'\1',l.strip()))
a,b=[[re.sub(r'call .*','call',re.sub(r'(\[?ADDR.*|\[0\]$)','M',n(x))) if not re.match('call dword',x) else n(x) for x in open(f)] for f in sys.argv[1:3]]
for l in difflib.unified_diff(a,b,lineterm='',n=2): print(l)
P
