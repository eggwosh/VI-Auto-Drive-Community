"""Check the patched PE without loading the original add-on."""
import sys,struct,subprocess,hashlib
from pathlib import Path
a,b=(Path(x).read_bytes() for x in sys.argv[1:3])
assert hashlib.sha256(a).hexdigest()=='baab6564fbe0908198356bad6517feda1301213574f1d212e2b0892a417a70cd'
assert len(b)%512==0 and b[0x106]==8
assert a[0x118+16:0x118+20]==b[0x118+16:0x118+20]
assert b[0x118+112:0x118+112+24]==a[0x118+112:0x118+112+24]
assert a[0x21090:0x21b72]==b[0x21090:0x21b72]
assert a[0x21c00:0x23c94]==b[0x21c00:0x23c94]
assert a[0x23e00:]==b[0x23e00:len(a)]
def raw(start,end):return b[start-0xc00:end-0xc00]
# Whitelist all changed intervals in executable section, protect the rest.
allowed=[(0x10f9,0x1103),(0x14e2,0x14ea),(0x1653,0x1658),(0x16b0,0x16b7),
 (0x1720,0x1725),(0x1b5d,0x1b7c),(0x1c51,0x1c56),(0x2e06,0x2e41),
 (0x2e85,0x2eaa),(0x3167,0x316f),(0x358e,0x35a9),(0x35b3,0x35c1)]
for i in range(0x400,0x16400):
 if a[i]!=b[i]:assert any(l<=i+0xc00<h for l,h in allowed)
assert raw(0x173c0,0x17438)==a[0x167c0:0x16838]
expected=[(3,0x199003,256,1),(4,0x199003,256,1),(3,0x44180014,80,0),
 (4,0x199003,256,1),(3,0x110003,120,0),(1,0x110003,120,0)]
assert [struct.unpack_from('<IIfI',b,0x167c0+i*40+j) for i in range(3) for j in (8,24)]==expected
def target(end):return end+struct.unpack('<i',raw(end-4,end))[0]
for site in (0x358e,0x1b6f,0x1653,0x1720,0x1c51):
 assert raw(site,site+1)==bytes([232]) and 0x31000<=target(site+5)<0x31000+len(b)-len(a)
for end,dst in [(0x10fe,0x1158),(0x359c,0x3836),(0x1b7c,0x1ea4),(0x16b7,0x35004),
 (0x14ea,0x35010),(0x316f,0x35018),(0x2e0c,0x35000),(0x2ea7,0x35000),
 (0x2e19,0x2eb0),(0x2e24,0x2eb0),(0x2e2e,0x172c0),(0x2e3c,0x172c0),
 (0x2e8f,0x172c0),(0x2e9d,0x172c0)]:assert target(end)==dst
for end,dst in [(0x2e0e,0x2e57),(0x2e32,0x2e85),(0x2e40,0x2e85),
 (0x2e93,0x2eb0),(0x2ea1,0x2eb0),(0x2ea9,0x2eb0)]:
 assert end+struct.unpack('b',raw(end-1,end))[0]==dst
report=subprocess.check_output(['objdump','-p',sys.argv[2]],stderr=subprocess.STDOUT)
assert b'warning:' not in report and report.count(b'kerosene_addon_')==3
print('PE, all text changes, three original style pairs and branch checks passed')
