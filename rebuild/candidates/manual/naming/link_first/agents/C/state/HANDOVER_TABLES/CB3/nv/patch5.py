"""patch5.py ROW...: takes hand sources checked with nv/xx.sh (nv/x9.tsv keeps only the last call: give the collected lines in nv/x9_all.tsv) into the run tt/t5: out/src, out/try.tsv, REPORT.txt"""
import sys,shutil,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/'; O=L+'tt/t5/out/'
x={l.split('\t')[0]:l.rstrip('\n') for l in open(L+'nv/x9_all.tsv')}
for r in sys.argv[1:]:
    c=x[r].split('\t'); assert c[1] in('SAME','NAMES') and 'BAD' not in c[2],(r,c[:4])
    shutil.copy(L+f'tt/t5/handsrc/{r}.cpp',O+f'src/{r}.cpp')
    t=[l for l in open(O+'try.tsv').read().splitlines() if not l.startswith(r)]+['\t'.join([*c[:3],'',*c[4:]])]; open(O+'try.tsv','w').write('\n'.join(t)+'\n')
    q=[l for l in open(O+'REPORT.txt').read().splitlines() if not re.match(r+' ',l)]; q.append(f'{r} OK hand'); open(O+'REPORT.txt','w').write('\n'.join(q)+'\n'); print(r,'taken in',c[1],c[3][:200])
