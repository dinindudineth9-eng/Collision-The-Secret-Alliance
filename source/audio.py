from PIL import Image, ImageFont, ImageDraw
import subprocess,wave,numpy as np,json
from pathlib import Path
root=Path(__file__).resolve().parents[1]/'data'
lines=[('NILA','The signal is older than the cities around us.','මේ signal එක අපි වටේ තියෙන නගරවලටත් වඩා පැරණියි.'),('ZAYN','Then the answer may be hidden in the archive.','එහෙනම් උත්තරය මේ archive එක ඇතුළේ සැඟවී ඇති.'),('ARCHIVIST','The device does not destroy worlds. It forces them to overlap.','මේ උපකරණය ලෝක විනාශ කරන්නේ නැහැ. ඒවා එකිනෙක මතට බලෙන් ගෙන එනවා.'),('NILA','Doom is making one reality out of many.','Doom ලෝක ගණනාවකින් එකම reality එකක් හදන්න යනවා.'),('ZAYN','We have to warn the others. Now.','අපි අනිත් අයට අනතුරු අඟවන්න ඕනේ. දැන්ම.')]
def save(name,s):
 with wave.open(str(root/(name+'.wav')),'wb') as w:
  w.setparams((1,2,22050,0,'NONE','NONE'));w.writeframes((np.clip(s,-1,1)*31500).astype('<i2').tobytes())
for i,(who,en,si) in enumerate(lines):
 for l,text in enumerate([en,si]):
  name='M05_'+who+'_00'+str(i+1)+['_EN','_SI'][l];p=root/(name+'.wav')
  subprocess.run(['espeak-ng','-v',['en-us','si'][l]+['+f3','+m3','+m2'][i%3],'-s','147','-p',str([55,42,27][i%3]),'-w',str(p),text],check=True)
  with wave.open(str(p)) as w:s=np.frombuffer(w.readframes(w.getnframes()),dtype='<i2')/32768.
  save(name,np.tanh(2*s+.18*np.roll(s,2900)))
  im=Image.new('RGBA',(1150,80));d=ImageDraw.Draw(im)
  font=ImageFont.truetype(['/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf','/usr/share/fonts/truetype/noto/NotoSansSinhala-Regular.ttf'][l],26)
  d.text((575,40),text,font=font,anchor='mm',fill='white');im.save(root/(name+'.png'))
np.random.seed(5)
for n,dur,base,fall in [('vault',16,55,0),('chime',1.6,330,3),('pulse',1,110,4),('quake',2,45,2),('step',.24,86,24)]:
 t=np.arange(int(dur*22050))/22050;noise=np.convolve(np.random.randn(len(t)),np.ones(90)/10,'same');s=sum(np.sin(6.283185*f*base*t+.4*np.sin(t*3*f)) for f in (1,1.5,2,3,4.01))/6
 save(n,(s+noise*(.85 if n in ('step','quake') else .09))*np.exp(-fall*t)*np.minimum(1,t*45)*np.minimum(1,(dur-t)*6)*(.3 if not fall else .6))
