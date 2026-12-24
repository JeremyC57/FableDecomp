import os,subprocess
subprocess.run(['git','apply',os.environ['L']+'/cp2.patch'],check=True)
