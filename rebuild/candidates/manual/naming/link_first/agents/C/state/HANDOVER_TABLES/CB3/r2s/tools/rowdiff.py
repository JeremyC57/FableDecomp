"""lists the renamed rows that are not deleting destructors"""
import ren
db,tr,slf,fin,lines,d,tabs=ren.load()
for a,(l,p,s) in d.items():
    if not p.startswith('??_G'): print(a,l,'->',p,len(tabs[a]))
