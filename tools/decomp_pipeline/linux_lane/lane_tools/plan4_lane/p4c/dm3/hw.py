import sys, os, subprocess
R=os.getcwd(); sys.path.insert(0, os.path.join(R,'tools','decomp_pipeline')); import verify_and_land as V
for p in sys.argv[1:]:
    new=open(p).read(); old=subprocess.run(['git','show','HEAD:'+p],capture_output=True,text=True).stdout
    w=lambda t:set(V.shared_header_redefinitions(t))
    a,b=w(old),w(new); print(os.path.basename(p), 'GAINED', sorted(b-a) or '-', 'LOST', sorted(a-b) or '-')
