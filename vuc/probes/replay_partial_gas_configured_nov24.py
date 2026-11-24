#!/usr/bin/env python3
"""Replay retained partial sources with authentic configured GAS alignment.

Run in the historical compiler guest. Scores require the unchanged strict
comparator, including all relevant relocation and literal authentication.
"""
import argparse,sys,json,subprocess,re,hashlib
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
V=Path(__file__).resolve().parents[1];sys.path.insert(0,str(V/'scripts'));import match_probe as m
sys.path.insert(0,str(V/'probes'));from evaluate_gas215_configured_nov24 import map_readonly,literal_addresses,original_string
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--compiler',required=True)
parser.add_argument('--out',type=Path,required=True)
args=parser.parse_args()
out=args.out;out.mkdir(parents=True,exist_ok=True)
cases=[]
for n in ('partial_byte_checkpoints','gas_configured_partial_checkpoints'):
 for f,r in json.loads((V/'config'/f'{n}.json').read_text()).items():
  # Reproduce historical partial inputs even after promotion.
  c=json.loads((V.parent/f).read_text());s=V.parent/c['source']
  flags=c.get('flags',[])
  fs=[flags,flags+['-fno-merge-constants'],[x for x in flags if not x.startswith('-falign-')],[x for x in flags if not x.startswith('-falign-')]+['-fno-merge-constants'],['-O2','-frename-registers'],['-O2','-frename-registers','-fno-merge-constants']]
  for fl in list(dict.fromkeys(tuple(x) for x in fs)):cases.append((f,c,s,list(fl)))
def run(x):
 f,c,s,flags=x;key=Path(f).stem+'-'+hashlib.sha256(repr(flags).encode()).hexdigest()[:10];obj=out/(key+'.o');r=dict(key=key,manifest=f,source=str(s),flags=flags)
 p=subprocess.run([args.compiler,*flags,'-I',str(V/'src'),'-I',str(V/'probes'),'-c',str(s),'-o',str(obj)],capture_output=True,text=True)
 if p.returncode:return dict(r,error=p.stderr[-200:])
 nm=subprocess.check_output(['nm','-S','--defined-only',str(obj)],text=True);h=re.search(r'^\w+ (\w+) \w '+re.escape(c['function'])+'$',nm,re.M)
 if not h:return dict(r,error='no symbol')
 r['size']=int(h[1],16)
 if r['size']==c['size']:
  j=obj.with_suffix('.json');cfg=dict(c,flags=flags)
  for alternative in (False,True):
   try:
    if alternative:
     addresses=literal_addresses(c)
     # use only original known strings from whole-section mappings, if present
     for n,a in c['relocations'].items():
      if n.startswith('.rodata') and n not in c.get('relocation_jump_tables',{}):
       addr=int(a,0);addresses[original_string(addr)]=addr
     if c.get('relocation_jump_tables'):break
     cfg=map_readonly(obj,cfg,addresses)
    j.write_text(json.dumps(cfg,indent=2));a=m.run(obj,j);r.update(matched=a['exact_bytes'],diffs=a['different_offsets']);break
   except ValueError as e:r['error']=str(e)
 return r
with ThreadPoolExecutor(max_workers=2) as pool:
 rows=[]
 for r in pool.map(run,cases):
  rows.append(r);print(r,flush=True);(out/'results.json').write_text(json.dumps(rows,indent=2))
