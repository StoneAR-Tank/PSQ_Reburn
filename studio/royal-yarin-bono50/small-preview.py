import bpy,sys
from pathlib import Path
d=Path.cwd()/'outputs/PSQ-Yarin-to-BONOBODY'
src=d/'02-Yarin8-Transformation-60fps.mp4'
out=d/'PSQ-Transformation-1080p60-20MB.mp4'
assert not out.exists()
s=bpy.context.scene
s.view_settings.view_transform='Standard'
r=s.render
r.fps=60;r.fps_base=1.;r.resolution_x=1920;r.resolution_y=1080;r.resolution_percentage=100
seq=s.sequence_editor_create().strips
v=seq.new_movie('Preview',str(src),1,1)
a=seq.new_sound('Mix',str(src),2,1)
assert v.frame_duration==720
s.frame_start=1;s.frame_end=720
r.image_settings.media_type='VIDEO';r.image_settings.file_format='FFMPEG'
f=r.ffmpeg;f.format='MPEG4';f.codec='H264';f.constant_rate_factor='NONE'
f.video_bitrate=11900;f.maxrate=12500;f.minrate=0;f.buffersize=24576
f.audio_codec='AAC';f.audio_bitrate=256;f.audio_mixrate=48000
r.filepath=str(out)
assert 'FINISHED' in bpy.ops.render.render(animation=True)
x=seq.new_movie('Verify',str(out),3,1);y=seq.new_sound('Verify audio',str(out),4,1)
print('RESULT',out.stat().st_size,x.frame_duration,x.fps,x.elements[0].orig_width,x.elements[0].orig_height,y.frame_duration)
assert out.stat().st_size<20000000 and x.frame_duration==720 and y.frame_duration>=719
