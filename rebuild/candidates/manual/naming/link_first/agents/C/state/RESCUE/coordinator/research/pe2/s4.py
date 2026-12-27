import os,struct
S=os.environ["S"]
exec(open(S+"/research/pe2/pushstr.py").read().split("\nfor a in")[0])
print(hex(struct.unpack("<I",rd(0x12B29F8+68,4))[0]))
