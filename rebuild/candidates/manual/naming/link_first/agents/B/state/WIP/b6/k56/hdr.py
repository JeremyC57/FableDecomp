"""hdr.py TREE : B_PRIMHOMES_1's header edits: add-only opt-ins (off by default) in four headers, from hdr/1.patch; stops when a hunk does not apply cleanly"""
import sys,os,subprocess
D=os.path.dirname(os.path.abspath(__file__))
for i in (1,): subprocess.run(['patch','-p1','-s','-F0','--no-backup-if-mismatch','-i',f'{D}/hdr/{i}.patch'],cwd=sys.argv[1],check=True)
