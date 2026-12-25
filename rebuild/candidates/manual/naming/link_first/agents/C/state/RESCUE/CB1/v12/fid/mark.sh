# mark.sh FOLDER...: files with an anonymous-namespace helper and no "scaffolding, not retail" from one line before to two lines after the "namespace {"
for d in "$@"; do for f in $(find $d -name '*.cpp' | xargs grep -lE "^namespace *\{" 2>/dev/null); do python3 - $f <<'P'
import sys,re
b=open(sys.argv[1],encoding='latin1').read().split('\n')
for i,l in enumerate(b):
    if re.match(r'namespace *\{',l) and 'scaffolding, not retail' not in '\n'.join(b[max(0,i-1):i+3]): print(sys.argv[1]+': '+l.strip())
P
done; done
