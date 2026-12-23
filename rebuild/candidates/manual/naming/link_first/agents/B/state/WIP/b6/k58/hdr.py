"""hdr.py TREE : B_PRIMHANDLE_4's header edit: two add-only opt-ins (off by default), from hdr/1.patch and 2.patch; stops when a hunk does not apply cleanly"""
import sys,os,subprocess
D=os.path.dirname(os.path.abspath(__file__))
for i in (1,2): subprocess.run(['patch','-p1','-s','-F0','--no-backup-if-mismatch','-i',f'{D}/hdr/{i}.patch'],cwd=sys.argv[1],check=True)
