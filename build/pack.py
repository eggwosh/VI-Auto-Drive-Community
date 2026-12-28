"""Rebuild the user-supplied 1.1.0 only. No game executables are edited."""
import sys, struct, hashlib, subprocess, re
from pathlib import Path
original, work, output = map(Path,sys.argv[1:])
data=bytearray(original.read_bytes())
if hashlib.sha256(data).hexdigest()!='baab6564fbe0908198356bad6517feda1301213574f1d212e2b0892a417a70cd':
    sys.exit("Wrong source. Supply the unmodified 1.1.0 ASI.")
if original.resolve()==output.resolve() or output.exists():
    sys.exit("Choose an unused output path.")
code=bytearray((work/'code').read_bytes())
symbols={}
functions=[]
for line in (work/'map').read_text().splitlines():
    fields=line.split()
    if len(fields)!=4:continue
    pos,size,kind,name=fields
    addr=int(pos,16)-0x100000
    symbols[name]=addr
    functions.append((addr,addr+int(size,16)))
def put(offset,fmt,*args):struct.pack_into('<'+fmt,data,offset,*args)
def dword(n):return struct.pack('<i',n)
def patch(start,end,b):
    if len(b)>end-start:raise ValueError(hex(start))
    data[start-0xc00:end-0xc00]=b.ljust(end-start,b'\x90')
def rel(start,op,target):
    b=bytes.fromhex(op)
    return b+dword(target-start-len(b)-4)
def call(start,name):return rel(start,'e8',symbols[name])
hx=bytes.fromhex
# The original 1.1.0 prologue prepares rbp and the stack for either reader.
# Route selection now calls it only for missions. GPS uses the same two native IDs.
patch(0x10f9,0x1103,rel(0x10f9,'e9',0x1158))
patch(0x358e,0x35a9,call(0x358e,'setup')+hx('4885c0')+rel(0x3596,'0f84',0x3836))
patch(0x35b3,0x35c1,b'')
# selectRoute zeroes the point. Reuse the redundant zeroing for a decline branch.
saves=bytes(data[0x1b60-0xc00:0x1b72-0xc00])
patch(0x1b5d,0x1b7c,saves+call(0x1b6f,'activate')+hx('85c0')+rel(0x1b76,'0f88',0x1ea4))
patch(0x1653,0x1658,call(0x1653,'selectRoute'))
patch(0x14e2,0x14ea,rel(0x14e2,'f30f1005',0x35010))
patch(0x3167,0x316f,rel(0x3167,'f20f580d',0x35018))
patch(0x16b0,0x16b7,rel(0x16b0,'0f2f05',0x35004))
patch(0x1720,0x1725,call(0x1720,'removed'))
patch(0x1c51,0x1c56,call(0x1c51,'traffic'))
# Compact the modifier checks to fit a configurable key in both paths.
def short_branch(pos,op,target):
    return bytes([op])+struct.pack('b',target-pos-2)
def modifier(pos,key,branch,target):
    return bytes([0x31,0xc9,0xb1,key])+rel(pos+4,'ff15',0x172c0)+hx('84e4')+short_branch(pos+12,branch,target)
b=rel(0x2e06,'3b1d',0x35000)+short_branch(0x2e0c,0x75,0x2e57)
for slot in (0x58,0x50):
    b+=bytes([0x83,0x7c,0x24,slot,0])
    b+=rel(0x2e06+len(b),'0f85',0x2eb0)
b+=modifier(0x2e06+len(b),16,0x79,0x2e85)
b+=modifier(0x2e06+len(b),17,0x78,0x2e85)
patch(0x2e06,0x2e41,b)
b=modifier(0x2e85,17,0x78,0x2eb0)+modifier(0x2e93,16,0x78,0x2eb0)
b+=rel(0x2ea1,'3b1d',0x35000)+short_branch(0x2ea7,0x75,0x2eb0)
patch(0x2e85,0x2eaa,b)
def message(start,end,s):
    v=s.encode()+b'\0'
    if len(v)>end-start:raise ValueError(s)
    data[start-0xc00:end-0xc00]=v.ljust(end-start,b'\0')
message(0x17720,0x17768,'VI Auto Drive: one or both stoplight fixes off. Native AI unchanged.')
message(0x177a8,0x177e0,'VI Auto Drive: no usable route. Cruising.')
message(0x17768,0x177a8,'VI Auto Drive (HURRY): no usable route. Cruising.')
message(0x17900,0x17928,'VI Auto Drive: route reader detected')
message(0x17928,0x17968,'VI Auto Drive: mission reader unavailable. Check build.')
message(0x179a0,0x17a10,'INI key toggles driving. Shift + key toggles Hurry. Controller: RB + d-pad down / up.')
message(0x17558,0x17578,"OFF (unavailable)")
message(0x17ac0,0x17ae0,"VI Auto Drive on / off")
message(0x17b70,0x17b90,"Hurry on / off")
# Encode unwind info for GCC's push/sub prologues. Reject unexpected frame shapes.
listing=subprocess.check_output(['objdump','-d','--no-show-raw-insn','-Mintel',work/'linked'],text=True)
ins={}
for line in listing.splitlines():
    m=re.match(r'\s*([a-f0-9]+):\s+(.+)',line)
    if m:ins[int(m[1],16)-0x100000]=m[2].strip()
regs='rax rcx rdx rbx rsp rbp rsi rdi r8 r9 r10 r11 r12 r13 r14 r15'.split()
length=0x1494
xdata=bytearray()
for start,end in sorted(functions):
    records=[]
    pcs=[p for p in ins if start<=p<end]+[end]
    for p,nxt in zip(pcs,pcs[1:]):
        line=ins[p]
        if line.startswith('push '):
            records.append(bytes([nxt-start,regs.index(line.split()[1])<<4]))
        elif re.match('sub +rsp,0x',line):
            n=int(line.split(',')[1],16)
            assert n%8==0
            records.append(bytes([nxt-start,2+(n//8-1)*16]) if n<=128 else struct.pack('<BBH',nxt-start,1,n//8))
        elif re.search(r'\bxmm(?:[6-9]|1[0-5])\b|^(enter|leave)|^(mov|lea|and) +rsp,',line):
            raise ValueError(line)
    if not records:continue
    xdata+=bytes(-len(xdata)%4)
    put(0x22800+length,'III',start,end,0x22774+len(xdata))
    length+=12
    slots=b''.join(reversed(records))
    xdata+=bytes([1,slots[0],len(slots)//2,0])+slots
xdata+=bytes(-len(xdata)%4)
assert len(xdata)<=0x8c
data[0x21b74:0x21b74+len(xdata)]=xdata
put(0x208+40+8,'I',0xb774+len(xdata))
assert length<=0x1600 and len(code)<0x4000
put(0x118+112+3*8+4,'I',length)
put(0x208+40*3+8,'I',length)
raw=(len(code)+511)&~511
put(0x106,'H',8)
put(0x118+4,'I',0x16000+raw)
put(0x118+12,'I',0x3000)
put(0x118+56,'I',0x38000)
for i,name,vsize,rva,size,offset,flags in [
 (6,b'.via',0x4000,0x31000,raw,len(data),0x60000020),
 (7,b'.options',0x3000,0x35000,0,0,0xc0000080)]:
    put(0x208+i*40,'8sIIIIIIHHI',name,vsize,rva,size,offset,0,0,0,0,flags)
data+=code.ljust(raw,b'\0')
with output.open('xb') as f:f.write(data)
print(hashlib.sha256(data).hexdigest(),output)
