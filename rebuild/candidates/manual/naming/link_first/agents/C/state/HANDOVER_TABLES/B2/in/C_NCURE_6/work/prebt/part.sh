grep -q ', 0 clashes,' $L/$K.sd.txt || echo "STOP step 6b: clashes not 0 (brief point 10)"
if [ ! -e $L/in/$K/DIFFCOPY_OK.txt ]; then grep -q ' 0 pre-existing outside copies listed' $L/$K.sd.txt || echo "STOP step 6b: outside copies not 0 (brief point 11)"
else python3 - $L/in/$K/DIFFCOPY_OK.txt $L/$K.sd.txt $L/st4b_$K <<'P' && cp $L/in/$K/DIFFCOPY_OK.txt $KITS/$K/ || echo "STOP step 6b: outside copies are not exactly those of DIFFCOPY_OK.txt (brief point 11)"
# the reviewed list of the kit's input: one line "- home 0xHOME SYMBOL: 0xROW, N bytes" for each unreferenced copy that is the row's own at HEAD; nothing else passes
import re,sys
ok,sd,st=sys.argv[1:]; bad=[]; have=[]; rd=lambda p:open(p,encoding='utf-8').read()
want=[l for l in rd(ok).split('\n') if l.startswith('-')]
n=re.findall(r' (\d+) pre-existing outside copies listed',rd(sd)); lines=[l for l in rd(st+'/OUTSIDE_COPIES.txt').split('\n') if l]
if n!=[str(len(lines))]: bad.append('6b counts %s, OUTSIDE_COPIES.txt has %d lines'%(n,len(lines)))
for l in lines:
    m=re.fullmatch(r"OUTSIDE\t0x(\w{8}) new self \(pickany\) v 0x(\w{8}) \(pickany\): (\S+) \[comdat_cmp DIFFERENT from the home; IDENTICAL to 0x(\w{8})'s own copy at HEAD: pre-existing, listed; unreferenced\]",l)
    if not m or m[2]!=m[4]: bad.append('not an unreferenced copy of HEAD: '+l[:200]); continue
    c=rd('%s/COMDAT_CMP_head_%s_%s.txt'%(st,m[1].lower(),m[2].lower())); z=re.search(r'^size\t(\d+)\t\1\tsame$',c,re.M)
    if not z or c.split()[-1]!='IDENTICAL' or re.search(r'\tDIFF$',c,re.M): bad.append('comparison with HEAD: '+l[:200]); continue
    have.append('- home 0x%s %s: 0x%s, %s bytes'%(m[1],m[3],m[2],z[1]))
bad+=['listed, not there: '+x for x in sorted(want) if want.count(x)>have.count(x)]+['there, not listed: '+x for x in have if have.count(x)>want.count(x)]
print('6b outside copies: %d, listed %d, %d not right'%(len(lines),len(want),len(bad)),*bad[:12],sep='\n  '); sys.exit(bool(bad))
P
fi
