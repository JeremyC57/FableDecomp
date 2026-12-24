"""ccerr.py OUTDIR ROW: compile the new text and print every compiler message"""
import sys,os,subprocess
a=sys.argv[2]; sys.argv=sys.argv[:2]
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import cmpcopies as C
r=subprocess.run(['python3','-I',C.CC,'rebuild/src/compiled/'+C.ent[a]['Source'],C.O+'/x.obj']+C.fl(a),capture_output=True,text=True)
for l in (r.stdout+r.stderr).split('\n'): print(l.replace('\\','/').split('/')[-1][:220])
