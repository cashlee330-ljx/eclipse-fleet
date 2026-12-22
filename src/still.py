from pathlib import Path
import os,sys,ctypes as ct
import numpy as np
from PIL import Image
os.chdir(Path(__file__).parent)
class Engine:
 def __init__(self,w):
  self.width=w;self.height=w*9//16
  self.film=ct.CDLL('../work/engine.so')
  self.film.beginmovie(self.width,self.height)
  self.data=np.empty((self.height,w,4),np.uint8)
 def one(self,t):
  self.film.rendermovie(ct.c_float(t),ct.c_void_p(self.data.ctypes.data))
  return self.data
if __name__=='__main__':
 e=Engine(1024)
 for t in sys.argv[1:]:
  Image.fromarray(e.one(float(t))).convert('RGB').save('../work/s'+t+'.jpg',quality=94)
