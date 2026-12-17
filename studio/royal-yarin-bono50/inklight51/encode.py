"""Lossless timing, film audio and native 60 Hz cadence. Blender 5.2 CLI only."""
from pathlib import Path
import sys,bpy
folder,dest,audio=map(lambda v:Path(v).resolve(),sys.argv[sys.argv.index('--')+1:][:3])
frames=sorted(folder.glob('*.jpg'));assert len(frames)==2880 and all(f.stem==f'{i:04d}' for i,f in enumerate(frames))
bpy.ops.wm.read_factory_settings(use_empty=True)
s=bpy.context.scene
s.view_settings.view_transform='Standard'
im=bpy.data.images.load(str(frames[0]));x,y=im.size
assert x%2==y%2==0
s.render.fps=60;s.render.fps_base=1.
s.render.resolution_x=x;s.render.resolution_y=y;s.render.resolution_percentage=100
timeline=s.sequence_editor_create().strips
st=timeline.new_image(name='PSQ · Morph',filepath=str(frames[0]),channel=1,frame_start=1)
for f in frames[1:]:st.elements.append(f.name)
snd=None
if audio.name!='SILENT': snd=timeline.new_sound(name='Coronation | original mix',filepath=str(audio),channel=2,frame_start=1)
s.frame_start=1;s.frame_end=len(frames)
s.render.image_settings.media_type='VIDEO';s.render.image_settings.file_format='FFMPEG'
ff=s.render.ffmpeg;ff.format='MPEG4';ff.codec='H264';ff.constant_rate_factor='NONE';ff.video_bitrate=2890;ff.maxrate=3050;ff.minrate=0;ff.buffersize=8100
ff.audio_codec='AAC' if snd else 'NONE';ff.audio_bitrate=192;ff.audio_mixrate=48000
s.render.filepath=str(dest);s.render.threads_mode='FIXED';s.render.threads=5
if snd:assert snd.frame_final_duration==len(frames),(snd.frame_final_duration,len(frames))
assert 'FINISHED' in bpy.ops.render.render(animation=True)
assert dest.is_file() and dest.stat().st_size>1024
print('export verified',dest,dest.stat().st_size,x,y)

