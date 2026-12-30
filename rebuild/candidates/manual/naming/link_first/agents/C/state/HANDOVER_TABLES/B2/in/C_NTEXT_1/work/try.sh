# try.sh ROW [show] < lines "SWITCH SWITCH .." : each line = one set of extra switches (words with - in front are taken out), single trials
r=$1; i=0; while read -r c; do i=$((i+1)); mkdir -p x/$i; f=x/$i/$r.cpp; cp v/$r.cpp $f
python3 - "$f" $c <<'Q'
import sys
f=sys.argv[1]; t=open(f,encoding='latin1').read()
add=''
for s in sys.argv[2:]:
    if s[0]=='-': t=t.replace('#define FABLE_RETAIL_%s\n'%s[1:],'')
    else: add+='#define FABLE_RETAIL_%s\n'%s
i=t.index('#include'); open(f,'w',encoding='latin1').write(t[:i]+add+t[i:])
Q
echo "== $c"; X=$2 timeout 60 bash one.sh $f 2>&1 | bash flt.sh | grep -v 'leaf\|####' | cut -c1-120 | head ${H:--40}; done
