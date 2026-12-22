import sys,os,math,random,subprocess,time
from pathlib import Path
from functools import lru_cache
from math import sin,cos,pi,exp,radians
import numpy as np
root=Path(__file__).resolve().parent
os.chdir(root)

import skia as S
from PIL import Image
W,H=1920,1080
fps=24
R=S.Rect.MakeXYWH
def system_font(family,style='Regular'):
 pattern=f'{family}:style={style}'
 found=subprocess.check_output(
  ['fc-match', '-f', '%{family}\n%{file}\n%{index}',pattern],text=True
 ).strip().splitlines()
 if len(found)!=3 or family not in found[0].split(','):
  raise RuntimeError(f'Missing {pattern}. Install fonts-noto-cjk and fonts-dejavu-core.')
 return S.Typeface.MakeFromFile(found[1],int(found[2]))

fonts={
 'h':S.Typeface.MakeFromFile('fonts/heavy.otf'),
 'm':S.Typeface.MakeFromFile('fonts/m800.ttf'),
 's':S.Typeface.MakeFromFile('fonts/m700.ttf'),
 'b':system_font('Noto Sans CJK SC','Bold'),
 'r':system_font('Noto Sans CJK SC'),
 'serif':system_font('Noto Serif CJK SC','Bold'),
 'mono':system_font('DejaVu Sans Mono'),
}
assert all(fonts.values()),fonts
lime='D2FF41';ice='F6F8FA';muted='A8ACB5';purple='B3A2FF';grey='808691';bg='090B0E';black='101113'
def unit(a):return max(0,min(1,a))
def u(t,a,b):return unit((t-a)/(b-a))
def lerp(a,b,p):return a+(b-a)*p
def smooth(p):return p*p*(3-2*p)
def e(t,a,b):return smooth(u(t,a,b))
def out(t,a,b):return 1-(1-u(t,a,b))**4
def ease(t,a,b):
 p=u(t,a,b);return 8*p**4 if p<.5 else 1-8*(1-p)**4
def color(hex,a=1):return (round(255*unit(a))<<24)|int(hex,16)
def P(col,a=1,w=0):
 p=S.Paint(AntiAlias=True,Color=color(col,a))
 if w>0:p.setStyle(S.Paint.kStroke_Style);p.setStrokeWidth(w)
 return p
def line(x,y,X,Y,col,a=1,w=1):c.drawLine(x,y,X,Y,P(col,a,w))
def dot(x,y,r,col,a=1,w=0):c.drawCircle(x,y,r,P(col,a,w))
def box(x,y,w,h,r,col,a=1,stroke=0):
 if w>0 and h>0 and a>0:c.drawRoundRect(R(x,y,w,h),r,r,P(col,a,stroke))
def clip(x,y,w,h,r=0):
 if r:c.clipRRect(S.RRect.MakeRectXY(R(x,y,w,h),r,r),True)
 else:c.clipRect(R(x,y,w,h))
def glow(x,y,r,col,a=.4,aspect=1):
 if a<.002 or r<1:return
 c.save();c.translate(x,y);c.scale(1,aspect)
 sh=S.GradientShader.MakeRadial((0,0),r,[color(col,a),color(col,a*.55),color(col,a*.17),color(col,0)],[0,.22,.56,1])
 c.drawRect(R(-r,-r,2*r,2*r),S.Paint(Shader=sh));c.restore()
def grad(x,y,w,h,c1,c2,a1,a2,vert=False):
 p=S.Paint(Shader=S.GradientShader.MakeLinear([(x,y),(x if vert else x+w,y+h if vert else y)],[color(c1,a1),color(c2,a2)]));c.drawRect(R(x,y,w,h),p)
def shadow(x,y,w,h,r=28,alpha=.72,d=16):
 for j in range(6):
  off=(j+1)*d*.5
  box(x-off,y+d-off,w+off*2,h+off*2,r+off,'000000',alpha*(.24-.034*j))
@lru_cache(350)
def font(key,size):
 f=S.Font(fonts[key],size);f.setSubpixel(True);f.setHinting(S.FontHinting.kNone);f.setEdging(S.Font.Edging.kAntiAlias);return f
def width(txt,size,key='b'):return font(key,size).measureText(txt)
def text(txt,x,y,size,col=ice,key='b',a=1,anchor='l',track=0,stroke=0):
 if a<=0 or not txt:return 0
 f=font(key,size); tw=f.measureText(txt)+max(len(txt)-1,0)*track
 if anchor=='c':x-=tw/2
 if anchor=='r':x-=tw
 paint=P(col,a,stroke)
 if not track:c.drawString(txt,x,y,f,paint)
 else:
  for ch in txt:c.drawString(ch,x,y,f,paint);x+=f.measureText(ch)+track
 return tw
def mixed(runs,x,y,anchor='l',a=1):
 w=sum(width(txt,sz,k) for txt,sz,col,k in runs)
 if anchor=='c':x-=w/2
 if anchor=='r':x-=w
 for txt,sz,col,k in runs:x+=text(txt,x,y,sz,col,k,a)
def path(pts,col,a=1,w=0):
 p=S.Path();p.moveTo(*pts[0])
 for pt in pts[1:]:p.lineTo(*pt)
 if not w:p.close()
 c.drawPath(p,P(col,a,w))
from still import Engine
cyan='83E6FF'; cream='FFBE70'; fog='ACC6D5'; ice='F5F8FA'
def title(t,cover=False):
 a=1 if cover else 1-e(t,3.76,4)
 p=1 if cover else out(t,-.23,.58)
 grad(0,0,1150,1080,'01050D','01050D',.87,.04)
 c.save();c.translate(115-43*(1-p),0);c.scale(.995+.009*t,.995+.009*t)
 box(5,272,62,4,0,cream,a)
 text('《三体》假想战局',85,287,38,cream,'b',a,'l',4)
 text('如果人类科技',0,467,122,ice,'serif',a*(.52+p*.48),'l',2)
 q=out(t,-.07,.72) if not cover else 1
 text('没有被锁死',-5,646+(1-q)*48,145,'D2EDFF','serif',a*(.38+.62*q),'l',2)
 l=1 if cover else out(t,.49,1.34)
 line(6,725,6+727*l,725,'95C2D8',a*.45,1.4)
 text('人类舰队',5,808,51,'98E2FF','b',l*a,'l',7)
 text('VS',296,805,43,ice,'m',l*.83*a,'l',1)
 text('三体舰队',421,808,51,cream,'b',l*a,'l',7)
 c.restore()
 if not cover:text('AI 辅助制作   /   非官方创作',124,1000,27,'B4CBDD','r',a*.85,'l',2)
def trim(t,code,title,sub,col,ratio,number='',numtag=''):
 q=out(t,0,.38)
 grad(0,0,W,258,'020810','020810',.80,0,True)
 grad(0,842,W,238,'020710','020710',0,.78,True)
 # editorial registration corners
 for i,j in [(0,0),(0,1),(1,0),(1,1)]:
  x=65+i*1790;y=52+j*976
  line(x,y,x+(1-i*2)*30,y,col,.72,2)
  line(x,y,x,y+(1-j*2)*30,col,.72,2)
 text('0'+str(code),109,165,79,col,'m',q,'l',-1)
 line(249,104,249,164,col,q*.74,2)
 text(title,288,162,60,ice,'b',q,'l',4)
 text(sub,1809,145,36,col,'b',q,'r',4)
 for j in range(33):
  x=111+j*21;h=14 if j%4 else 26
  box(x,987-h,12,h,0,col,1 if j<=32*ratio else .19)
 if number:
  text(numtag,1794,904,26,fog,'r',q*.85,'r',3)
  text(number,1798,985,72,ice,'m',q,'r',1)
def plan(t):
 trim(t,1,'构思战术','两翼包抄  /  交叉集火',cyan,smooth(t/5))
 a=out(t,0,.52)
 dot(123,894,9,cyan,a);text('人类舰队',150,908,42,cyan,'b',a,'l',3)
 dot(1584,975,9,cream,a);text('三体舰队',1613,989,42,cream,'b',a,'l',3)
 if t<3.2:
  v=e(t,.1,.58)*(1-e(t,2.67,3.15))
  text('避开正面火力',966,556,51,ice,'b',v,'c',5)
 else:
  v=e(t,3.2,3.54)
  text('锁定旗舰',966,556,51,cream,'b',v,'c',5)
def model(t,enemy):
 time=4 if enemy else 5
 q=t/time;col=cream if enemy else cyan
 title='三体旗舰建模' if enemy else '人类战舰建模'
 stages=['展开双翼','装配核心','点亮能量环'] if enemy else ['搭建线框','铺设装甲','点燃推进器']
 heading=stages[0 if q<.24 else 1 if q<.719 else 2]
 trim(t,3 if enemy else 2,title,heading,col,q,'42,420' if enemy else '31,688','三角面数')
 if not enemy:glow(180,887,440,'030915',e(q,.66,.79)*.77,.38)
 text('弧形翼片' if enemy else '分段装甲',110,919,44,col,'b',out(t,0,.34),'l',3)
 for i in range(2):
  for j in range(25):
   x=69 if i==0 else 1851;y=294+j*19
   line(x,y,x+(1-2*i)*(23 if j%4==0 else 8),y,fog,.47,1.35)
  y=294+456*q
  path([(x-(1-2*i)*7,y-8),(x-(1-2*i)*7,y+8),(x+(1-2*i)*6,y)],col)
def multiply(t):
 count=min(96,int(smooth(unit(t/2.9))*96)+1)
 trim(t,4,'编排舰队','阵列复制' if t<2.1 else '合成星空与光效',cyan,t/4,f'{count:02d} / 96','人类战舰')
def edit(data,t,cover=False):
 global c
 sf=S.Surface(data,S.ColorType.kRGBA_8888_ColorType)
 c=sf.getCanvas();c.scale(data.shape[1]/1920,data.shape[0]/1080)
 if t<4:title(t,cover)
 elif t<9:plan(t-4)
 elif t<14:model(t-9,False)
 elif t<18:model(t-14,True)
 elif t<22:multiply(t-18)
 elif t<25:
  k=t-22;v=1-e(k,2.13,2.6)
  grad(0,0,W,380,'01050B','01050B',.81*v,0,True)
  text('进入战场',109,171,63,ice,'b',v,'l',10)
  text('0'+str(math.ceil(3-k)),1818,176,104,cyan,'m',v,'r',-1)
  box(113,214,1703,3,0,'FFFFFF',.23*v)
  box(113,214,1703*(1-k/3),3,0,cyan,v)
 return data
if __name__=='__main__':
 arg=sys.argv[1];w=1920 if arg!='see' else 1024
 engine=Engine(w)
 if arg in ['first','last','count','see','cover']:
  if arg=='see':
   for ts in sys.argv[2:]:
    t=float(ts)
    data=engine.one(t)
    Image.fromarray(edit(data,t)).convert('RGB').save('../work/a'+ts+'.jpg',quality=92)
  elif arg=='cover':
   Image.fromarray(edit(engine.one(1.42),1.42,True)).convert('RGB').save('../deliver/日蚀线-横屏封面.png')
  else:
   first=arg in ('first','count');start,stop=(0 if arg=='first' else 528,600) if first else (600,1104)
   cut='4,9,14,18,22' if first else '4,7.5,11.5,15,18.5'
   cmd=['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgba','-s','1920x1080','-r','24','-i','-','-c:v','libx264','-crf','15','-preset','veryfast','-threads','2','-g','48','-force_key_frames',cut,'-filter:v','scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p','-color_primaries','bt709','-colorspace','bt709','-color_trc','bt709','-movflags','+faststart','../work/'+arg+'.mp4']
   p=subprocess.Popen(cmd,stdin=subprocess.PIPE)
   t0=time.monotonic()
   for j in range(start,stop):
    t=j/24;data=engine.one(t)
    if first:edit(data,t)
    p.stdin.write(data.data)
    if j%48==0:print(j,round(time.monotonic()-t0,1),flush=True)
   p.stdin.close();assert p.wait()==0
