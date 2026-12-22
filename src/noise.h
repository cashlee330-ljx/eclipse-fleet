#pragma once
#include "types.h"
float ntable[512*512];
void setNoise(){for(int i=0;i<512*512;i++)ntable[i]=rs(i+593);}
float noise(float x,float y){
 int i=floorf(x),j=floorf(y);
 float a=x-i,b=y-j;a=a*a*(3-2*a);b=b*b*(3-2*b);
 i&=511;j&=511;int k=(i+1)&511,l=(j+1)&511;
 return mixf(mixf(ntable[j*512+i],ntable[j*512+k],a),mixf(ntable[l*512+i],ntable[l*512+k],a),b);
}
float fbm(float x,float y,int levels=7,float f=.516f){
 float s=0,w=.56f;
 for(int i=0;i<levels;i++){
  s+=w*noise(x,y);w*=f;float u=x*1.63f+y*1.27f+47.6f;y=y*1.63f-x*1.27f+1.38f;x=u;
 }return s;
}
