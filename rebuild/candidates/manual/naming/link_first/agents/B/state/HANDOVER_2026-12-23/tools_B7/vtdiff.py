# vtdiff.py KIT:ADDR.. : vtgate2 lines of the HEAD object v the prepared one, table by table (for VT_QUESTION.md)
import sys,subprocess,os,re
W=os.environ['W']; B='LANEROOT/p9_b7/'
def V(o):
    t=subprocess.run(['python3',W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py',o],capture_output=True,text=True,cwd=W).stdout; T={}; cur=None
    for l in t.split('\n'):
        l=re.sub(r'^[0-9a-z.]*\.obj ','',l)
        if l.startswith('??_7'):
            cur=l.split()[0]; m=re.search(r'retail (\w+) slots (\d+)',l); T[cur]=(m[1] if m else '-',m[2] if m else '-',[] if (' OK ' in l or ' slots ' in l) else [l])
        elif cur and l.startswith('  ') and not re.match(r'\s*\d+ OK ',l): T[cur][2].append(l.strip())
    return T
sub=ex=0
print('| Row | Class table | Slots HEAD -> now | Wrong lines at HEAD | Wrong lines now | New lines |\n|---|---|---|---|---|---|')
for q in sys.argv[1:]:
    k,a=q.split(':'); h,n=V(B+k+'/hh/%s.obj'%a),V(B+k+'/no/%s.obj'%a); new=0
    for t in sorted(set(h)|set(n)):
        H,N=h.get(t),n.get(t); hb=H[2] if H else []; nb=N[2] if N else []
        if not hb and not nb: continue
        x=[l for l in nb if l not in hb]; new+=len(x); print('| %s | %s `%s` | %s -> %s | %d | %d | %s |'%(a,(N or H)[0],t,H[1] if H else 'none',N[1] if N else 'none',len(hb),len(nb),'; '.join(x)[:260].replace('|','/') or '-'))
    sub+=new==0; ex+=new>0
print('\nrows whose wrong lines all stand at HEAD: %d; rows with a new line: %d'%(sub,ex))
