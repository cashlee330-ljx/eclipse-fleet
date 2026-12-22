#pragma once
#include "renderer.h"
void soften(vector<V>&z,int w,int h,int a){
 vector<V> b(w*h);
 for(int j=0;j<h;j++){
  V q;
  for(int i=-a;i<w+a;i++){
   if(i<w)q+=z[max(i,0)+j*w];else q+=z[w-1+j*w];
   if(i>=a){b[j*w+i-a]=q/(2*a+1);q+=-z[j*w+max(i-2*a,0)];}
  }
 }
 for(int i=0;i<w;i++){
  V q;
  for(int j=-a;j<h+a;j++){
   q+=b[clamp(j,0,h-1)*w+i];
   if(j>=a){z[i+(j-a)*w]=q/(2*a+1);q+=-b[i+max(j-2*a,0)*w];}
  }
 }
}
void output(unsigned char *out){
 int w=W/4,h=H/4;
 vector<V> a(w*h),b;
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  V m;
  for(int y=j*4;y<j*4+4;y++)for(int x=i*4;x<i*4+4;x++){
   auto p=img[y*W+x];float l=max(p.x,max(p.y,p.z));
   m+=p*(sat((l-.45f)*1.8f)*.0625f);
  }a[j*w+i]=m;
 }
 soften(a,w,h,max(1,int(S*1.4f)));soften(a,w,h,max(1,int(S*1.7f)));
 b=a;soften(b,w,h,max(3,int(S*6)));soften(b,w,h,max(3,int(S*9)));
 for(int i=0;i<w*h;i++)a[i]=a[i]*.27f+b[i]*.32f;
 auto lin=[&](float x){float c=x-.64f;return x<=.64f?x:.64f+.36f*c/(c+.36f);};
 int frm=int(T*24);
 for(int j=0;j<H;j++){
  float v=(j-1.5f)*.25f;int y=clamp((int)v,0,h-2);v=sat(v-y);
  for(int i=0;i<W;i++){
   int k=j*W+i;
   float u=(i-1.5f)*.25f;int x=clamp(int(u),0,w-2);u=sat(u-x);
   V*row=&a[y*w+x];V halo=mix(mix(row[0],row[1],u),mix(row[w],row[w+1],u),v);
   float r=sq(i*2.f/W-1)+sq(j*2.f/H-1);
   V base=img[k];
   if(i>=1&&i<W-1&&j>=1&&j<H-1){
    V avg=(img[k-1]+img[k+1]+img[k+W]+img[k-W])*.25f;
    float dark=dot(avg-base,white);
    base=mix(base,avg,.095f+.28f*sat(abs(dark)*1.8f));
   }
   V col=(base+halo)*((1.04f-.138f*r)*power);
   float grain=rs(k+frm*38207)*2.4f;
   float scale=blackout*255;
   auto p=out+4*k;
   p[0]=clamp((int)(lin(col.x)*scale+grain+.5f),0,255);
   p[1]=clamp((int)(lin(col.y)*scale+grain+.5f),0,255);
   p[2]=clamp((int)(lin(col.z)*scale+grain+.5f),0,255);
   p[3]=255;
  }
 }
}
