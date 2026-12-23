# emsize.py SYMBOL REFOBJ ADDR.. : size of SYMBOL's copy in each landed row's object (compiled from hw), IDENT when equal to REFOBJ's copy (bytes and relocation names)
import sys,os,subprocess
exec(open('LANEROOT/p9_b7/tools/objdiff.py').read().split('(a,ua)')[0])
B='LANEROOT/p9_b7/'; O=B+'emobj/'; os.makedirs(O,exist_ok=True); s=sys.argv[1]; R,_=rd(sys.argv[2]); r=R[s]
for a in sys.argv[3:]:
    if not os.path.exists(O+a+'.obj'): subprocess.run(['bash','k30x/one.sh',a,O],cwd=B,env=dict(os.environ,HW=B+'hw/'),capture_output=True)
    H,_=rd(O+a+'.obj')
    if s not in H: print(a,'none'); continue
    print(a,len(H[s][1]),'IDENT' if H[s][1:]==r[1:] else '')
