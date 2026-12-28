from pathlib import Path
import subprocess,sys
root=Path(sys.argv[1])
for name,pattern,fps,start,count in [('aura','The Aura*',24,0,3324),('demons','Aiobahn*',24,32,5508),('pop','Hatsune*',30,0,5445),('vox','VOX*',24,0,5733)]:
    src,=root.glob(pattern+'.mp4')
    dest=Path(name+'.raw')
    subprocess.run(['ffmpeg','-y','-loglevel','error','-filter_threads','2','-ss',str(start),'-i',str(src),'-an','-vf',f'fps={fps},scale=176:80:flags=area:out_color_matrix=bt601,format=yuv420p,unsharp=5:5:0.8','-frames:v',str(count),'-f','rawvideo',str(dest)],check=True)
    assert dest.stat().st_size==count*21120,name
    print(name,count,flush=True)
