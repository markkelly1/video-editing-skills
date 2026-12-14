#!/usr/bin/env python3
"""Rebuild a Style atlas example or encode one adapted C++ shot. Paths are relative to the extracted project."""
import argparse, hashlib, json, os, re, subprocess as sp, tempfile, sys
from pathlib import Path as P

# PORTABLE_STUDY_V2
root=P(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('id', help='Study code, e.g. 67a')
p.add_argument('--preview',help='Comma-separated frame numbers for PNG proofs')
p.add_argument('--width',type=int,default=1024,help='Width divisible by 32. Height follows 16:9.')
p.add_argument('--control',action='store_true',help='Set STUDY_CONTROL=1')
p.add_argument('--crf',type=int,help='x264 quality, 0 to 51. Lower gives larger files.')
p.add_argument('--start',type=int,default=0,help='First frame for a movie, numbered from zero')
p.add_argument('--frames',type=int,default=144,help='Frames to draw at 24 fps. Update the C++ timing for longer shots.')
p.add_argument('--output',type=P,help='New MP4 for an adapted scene, relative to the project or absolute')
p.add_argument('--title',help='Title for the new MP4. Defaults to the output stem.')
p.add_argument('--solo',type=P,help='Compile one new C++20 file with its own main(width, height, first, count) command line')
a=p.parse_args()
if not re.fullmatch(r'\d{2,3}[a-d]',a.id):p.error('Use a study code such as 67a.')
u=a.id[:-1]
letter=a.id[-1]
folder=root/'src'/u
scratch=folder/'scratch'
if not (folder/'build.sh').is_file():p.error('Missing source folder for '+a.id)
scratch.mkdir(exist_ok=True)
if a.preview is not None:
    if a.output or a.start or a.frames!=144 or a.title:p.error('Use --preview with absolute frame numbers, separately from the movie options.')
    if not re.fullmatch(r'\d+(,\d+)*',a.preview):p.error('Use --preview 0,72,143')
    proofs=list(map(int,a.preview.split(',')))
    if not a.solo and max(proofs)>=144:p.error('Study frames run from 0 to 143. Use --solo for a longer scene.')
if (a.start or a.frames!=144 or a.title or (a.solo and not a.preview)) and not a.output:
    p.error('Choose a new MP4 with --output for an adapted shot.')
if a.frames<1 or a.start<0 or a.start+a.frames>2147483647:p.error('Use a nonnegative start and positive frame count in range.')
if not a.solo and a.start+a.frames>144:p.error('The studies span frames 0…143. Use --solo for an extended timeline.')
W,H=a.width,a.width*9//16
if W<64 or W%32:p.error('Choose a width divisible by 32 and at least 64 pixels.')
if a.crf is None:a.crf=((16 if a.control else 15) if int(u)<=20 else (19 if a.control else 17))
if not 0<=a.crf<=51:p.error('Choose a CRF between 0 and 51.')
solo=root/a.solo if a.solo else None
if solo and (solo.suffix.lower() not in ['.cc','.cpp','.cxx'] or not solo.is_file()):p.error('Choose an existing C++ source file for --solo.')
if a.output:
    out=root/a.output
    if out.suffix.lower()!='.mp4':p.error('Use an .mp4 file name.')
    if out.is_symlink() or out.exists():p.error('That path exists. Choose a new MP4 name.')
    title=a.title or out.stem
else:
    main=W==1024 and not a.control
    out=root/'clips'/(a.id+'.mp4') if main else scratch/(letter+('-control' if a.control else '-draft')+'.mp4')
    info=json.loads((folder/(letter+'.json')).read_text(encoding='utf-8'))
    title=info['style']+' · '+info['title'] if main else a.id
out.parent.mkdir(parents=True,exist_ok=True)
env=os.environ.copy()
env.pop('STUDY_CONTROL',None)
if a.control:env['STUDY_CONTROL']='1'
base=['ffmpeg','-hide_banner','-nostdin','-loglevel','error','-y','-filter_threads','1','-threads','1','-f','rawvideo','-pix_fmt','rgb24','-s',f'{W}x{H}','-framerate','24','-i','pipe:0','-an']
with tempfile.TemporaryDirectory(dir=out.parent,prefix='.render-') as temp:
    tmp=P(temp)
    if solo:
        sp.run(['clang++','-O3','-std=c++20','-I',str(folder),str(solo),'-o',str(tmp/'single')],cwd=root,env=env,check=True)
        exe=[str(tmp/'single')]
    else:
        sp.run(['bash','build.sh'],cwd=folder,env=env,check=True)
        exe=[str(folder/'render'),letter]
    def command(start,count):
        return exe+list(map(str,(W,H,start,count)))
    if a.preview is not None:
        for frame in proofs:
            b=sp.check_output(command(frame,1),env=env,cwd=folder)
            if len(b)!=W*H*3:sys.exit(f'Incorrect RGB byte count at frame {frame}.')
            dest=scratch/((solo.stem if solo else letter)+('-control' if a.control else '')+f'-{frame:03}.png')
            sp.run(base+['-frames:v','1','-threads','1','-c:v','png',str(dest)],input=b,check=True)
            print(dest.relative_to(root))
        sys.exit(0)
    tmpfile=tmp/'shot.mp4'
    with sp.Popen(command(a.start,a.frames),stdout=sp.PIPE,env=env,cwd=folder) as renderer:
        try:
            result=sp.run(base+['-vf','scale=out_color_matrix=bt709:out_range=tv,format=yuv420p','-c:v','libx264','-threads','1','-tune','film','-preset','fast','-crf',str(a.crf),'-g','24','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-movflags','+faststart','-metadata','title='+title,str(tmpfile)],stdin=renderer.stdout)
        finally:renderer.stdout.close()
        rc=renderer.wait()
        if rc or result.returncode:sys.exit(f'Render failed. C++ {rc}, FFmpeg {result.returncode}.')
    s=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',str(tmpfile)]))['streams']
    if len(s)!=1 or (s[0].get('nb_frames'),s[0]['r_frame_rate'],s[0]['width'],s[0]['height'],s[0]['pix_fmt'],s[0].get('color_space'))!=(str(a.frames),'24/1',W,H,'yuv420p','bt709'):
        sys.exit('The encoded file has the wrong timing or format. Check the number of frames the C++ program writes.')
    if a.output:os.link(tmpfile,out)
    else:tmpfile.replace(out)
    print(out, a.frames, 'frames', hashlib.sha256(out.read_bytes()).hexdigest())
