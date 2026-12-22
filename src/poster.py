import overlay as o
from overlay import np,Image,S
def portrait(w,h,fn):
 raw=np.fromfile('../work/art.rgba',np.uint8).reshape(2160,3840,4)
 src=Image.fromarray(raw)
 # Centre crop around the ship silhouettes
 fullH=2160 if h==1920 else 1860
 y=0 if h==1920 else 172
 fullW=round(fullH*w/h)
 x=(3840-fullW)//2
 src=src.crop((x,y,x+fullW,y+fullH)).resize((w,h),Image.Resampling.LANCZOS)
 v=np.array(src).copy()
 sf=S.Surface(v,S.ColorType.kRGBA_8888_ColorType);o.c=sf.getCanvas()
 q=h/1920
 o.grad(0,0,w,h*.45,'01040B','01040B',1,0,True)
 o.grad(0,.72*h,w,.28*h,'01040B','01040B',0,.89,True)
 y=176 if h==1920 else 87
 o.line(121,y-10,237,y-10,o.cream,.86,2)
 o.line(843,y-10,959,y-10,o.cream,.86,2)
 o.text('《三体》假想战局',537,y,46,o.cream,'b',1,'c',9)
 o.text('如果人类科技',540,y+159,124,'F2F7FA','serif',1,'c',9)
 o.text('没有被锁死',540,y+325,146,'CDF0FF','serif',1,'c',10)
 y=h-(227 if h==1920 else 103)
 o.text('人类舰队',337,y,52,o.cyan,'b',1,'c',5)
 o.text('VS',540,y-3,44,'FFFFFF','m',.83,'c',1)
 o.text('三体舰队',742,y,52,o.cream,'b',1,'c',5)
 o.text('AI 辅助制作  /  非官方创作',540,y+59,24,'D1DFE8','r',.83,'c',4)
 Image.fromarray(v).convert('RGB').save('../deliver/'+fn+'.jpg',quality=95,subsampling=0)
portrait(1080,1920,'日蚀线-抖音封面')
portrait(1080,1440,'日蚀线-小红书封面')
