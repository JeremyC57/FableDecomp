i=0
while IFS= read -r body; do i=$((i+1))
python3 - "$R" "$body" <<'P'
import sys
R,b=sys.argv[1:]; t=open(R+'/base5dcf.cpp').read(); a=t.index('    for (TAnimMap'); open(R+'/e/005dcf70.cpp','w').write(t[:a]+'    '+b+'\n}\n')
P
timeout 50 bash $L/r/trn.sh $K tv.out 005dcf70; echo "$i $(head -1 $R/tv.out | cut -c1-14) $(python3 $L/tools/objdis.py $R/e/005dcf70.obj '^\?Remove@CAnimationSet' 2>/dev/null | sed -n 1p | grep -o '[0-9]*$') $body"
done
