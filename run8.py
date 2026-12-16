import subprocess,sys,concurrent.futures as cf
src=sys.argv[1]; out=sys.argv[2]
def run(line):
    ci,*a=line.split()
    s=subprocess.run(f"python3 one8.py {ci} '({','.join(a)})' | ./b8 | tail -1",shell=True,capture_output=True,text=True).stdout.strip()
    if not s: return f"{ci} {','.join(a)} ERROR no output"
    return f"{ci} {','.join(a)} {s}"
lines=open(src).read().splitlines()
with open(out,'w') as f, cf.ThreadPoolExecutor(4) as ex:
    for r in ex.map(run,lines):
        f.write(r+'\n'); f.flush()
        if 'hits 0' not in r and 'ERROR' not in r: print('HIT',r,flush=True)
        if 'ERROR' in r: print(r,flush=True)
print('done',len(lines),flush=True)
