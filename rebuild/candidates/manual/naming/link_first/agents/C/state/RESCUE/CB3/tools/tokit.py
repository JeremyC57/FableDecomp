"""tokit.py FOLDER KIT TABLES.tsv: puts the rows of the table tool's run that came out right (all rows of their table) into in/KIT (src, hdr, NEW, rows.txt, MODEL.tsv, KIT.tsv).
Rows of tables that are not wholly right are left out and written to in/KIT/LEFT_TOOL.txt with the reason."""
import os,re,sys,shutil
L=(os.environ.get('LANE') or '/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3').rstrip('/')+'/'; F,K,T=sys.argv[1:4]; F=os.path.abspath(F); I=L+'in/'+K+'/'
rep={}
for l in open(F+'/out/REPORT.txt'):
    m=re.match(r'([0-9a-f]{8}) (OK|NO) (.*)',l)
    if m: rep[m[1]]=(m[2],m[3])
tb=[l.rstrip('\n').split('\t') for l in open(T)]; bad={r for t in tb for r in t[3].split(',') if any(rep.get(x,('NO',))[0]!='OK' for x in t[3].split(','))}
g=1
while g:                                        # a row out takes all tables that it holds with it
    g=0
    for t in tb:
        q=t[3].split(',')
        if any(r in bad for r in q) and not all(r in bad for r in q): bad|=set(q); g=1
ok=sorted({r for t in tb for r in t[3].split(',')}-bad)
for d in('src','hdr','tests'): shutil.rmtree(I+d,ignore_errors=True)
os.makedirs(I+'src'); H='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/ht/rebuild/include/engine/'; need=set()
for r in ok: shutil.copy(F+f'/out/src/{r}.cpp',I+'src/')
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/r2s/tools'); import prune; need=prune.keep([I+f'src/{r}.cpp' for r in ok],F+'/out/hdr/engine',H)
new=[h for h in sorted(need) if not os.path.exists(H+h)]
if need: os.makedirs(I+'hdr')
for h in need: shutil.copy(F+'/out/hdr/engine/'+h,I+'hdr/')
if new: open(I+'NEW','w').write('\n'.join('rebuild/include/engine/'+h for h in new)+'\n')
open(I+'rows.txt','w').write('\n'.join(ok)+'\n'); open(I+'MODEL.tsv','w').write('row\n'+'\n'.join(ok)+'\n')
open(I+'KIT.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
pr=[l for l in open(F+'/out/PAIRS.tsv') if l.split('\t')[0] in ok] if os.path.exists(F+'/out/PAIRS.tsv') else []
open(I+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join(dict.fromkeys(pr)))
open(I+'LEFT_TOOL.txt','w').write(''.join(f'{r} {" ".join(rep.get(r,("NO","not in the report")))}\n' for r in sorted(bad)))
print(K,len(ok),'rows',len(need),'headers, new:',new,'left',len(bad))
