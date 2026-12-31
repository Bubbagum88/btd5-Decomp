#!/usr/bin/env python3
"""vtprop.py: find virtual functions and thunks of Monkey City that the sources already build.

propagate.py follows calls, so it misses what is only reached through a vtable. This reads each object's vtables,
pairs their slots with those in vtables.csv and adds a `// MATCH` line where the code is the same.
Run match.py on everything afterwards.
"""
import os,re,csv,glob,struct,subprocess
import match
from concurrent.futures import ThreadPoolExecutor
g=match.GAMES['mc']; match.MAC_BUILT=True
cc=os.environ.get(*g['cc']).replace('{NDK}',match.NDK).replace('{R25}',match.R25); flags=match.read_flags(g['flags'])
img=match.Image(os.environ.get(*g['so'])); srcdir=os.path.join(match.HERE,g['src'])
every=sorted(set(f for p in ('*.cpp','**/*.cpp') for f in glob.glob(os.path.join(srcdir,p),recursive=True)))
sizes={int(r['addr'],16):int(r['size']) for r in csv.DictReader(open(os.path.join(match.HERE,g['functions'])))}
at,where={},{}
for f in every:
    for a,s in re.findall(r'^// (?:MATCH|NEAR|SYM)\s+(0x\w+) (\S+)',open(f).read(),re.M):
        at[int(a,16)]=s; where[s]=int(a,16)
binv={}
for r in csv.DictReader(open(os.path.join(match.HERE,'../../monkey-city/symbols/android-1.13/vtables.csv'))):
    binv[(r['class'],int(r['offset_to_top']),int(r['slot']))]=int(r['target'],16)
def build(f):
    obj='/tmp/vt_%s.o'%os.path.basename(f)
    try: match.compile_src(cc,flags,f,obj,img)
    except SystemExit: return f,None
    o=match.Elf(obj); os.remove(obj); return f,o
tot=[0,0]
with ThreadPoolExecutor(4) as pool: objs=list(pool.map(build,every))
dem={}
for f,o in objs:
    if o is None: continue
    syms=o.symbols(); size={s['name']:s['size'] for s in syms if s['type']==2 and s['shndx']}
    new=[]
    for v in syms:
        if not (v['name'].startswith('_ZTV') and v['shndx'] and v['shndx']<len(o.sections)): continue
        if v['name'] not in dem: dem[v['name']]=subprocess.run(['c++filt',v['name']],capture_output=True,text=True).stdout.strip().replace('vtable for ','').replace('std::__ndk1::','std::')
        cls=dem[v['name']]
        rel={r[0]-v['value']:syms[r[2]]['name'] for r in o.relas_for(v['shndx']) if v['value']<=r[0]<v['value']+v['size']}
        data=o.bytes_of(o.sections[v['shndx']])[v['value']:v['value']+v['size']]
        top=None; slot=0
        for i in range(0,v['size'],8):
            n=rel.get(i)
            if n and n.startswith('_ZTI'):
                top=struct.unpack_from('<q',data,i-8)[0]; slot=0; continue
            if n is None and i+8 in rel and rel[i+8].startswith('_ZTI'): continue
            if top is None: continue
            k=slot; slot+=1
            tgt=binv.get((cls,top,k))
            if not n or tgt is None or tgt in at or n in where or n not in size: continue
            bad,cnt,_,errs=match.compare(o,img,tgt,n)
            if sizes.get(tgt)!=cnt or bad or errs: continue
            at[tgt],where[n]=n,tgt; new.append((tgt,n))
    if new:
        tot[0]+=len(new); tot[1]+=sum(size[s] for _,s in new)
        print(os.path.relpath(f,match.HERE),len(new))
        text=open(f).read(); i=list(re.finditer(r'^// (MATCH|NEAR ).*\n',text,re.M))
        i=i[-1].end() if i else 0
        open(f,'w').write(text[:i]+''.join('// MATCH %#x %s\n'%x for x in sorted(new))+text[i:])
print(tot)
