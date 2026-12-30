# r8.sh: rows whose head comment changed: compile again and compare the objects (time stamp left out), then fill in/
. ./env.sh; R="006aeb60 006b15c0 0066f060 006d5af0 007e62d0 007cc4d0 006b6180 0069c380 00ae6c70 006f2200"
mkdir -p out/o8; for r in $R; do cp obj/n/$r.obj out/o8/; done; python3 all.py $R
python3 - $R <<'P'
import sys
for r in sys.argv[1:]:
    a=bytearray(open(f'out/o8/{r}.obj','rb').read());b=bytearray(open(f'obj/n/{r}.obj','rb').read());a[4:8]=b[4:8];print(r,'same object' if a==b else 'OTHER OBJECT')
P
rm -r out/o8; bash fill.sh > logs/fill.log 2>&1; diff -rq src ../in/C_NTEXT_2/src; echo R8DONE
