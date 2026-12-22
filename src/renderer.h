#pragma once
#include "noise.h"
#include "human.h"
#include "alien.h"
int W,H;float S,T,fl,cx,cy;
vector<V> img;
vector<float> zbuf;
vector<unsigned char> bg[4];
Model models[2][3];
struct Cam{
 V at,rt,up,dir;
 void set(V from,V to,float zoom=1.04f,float roll=0,float px=.5f,float py=.5f){
  at=from;dir=norm(to-from);rt=norm(cross(dir,{0,1,0}));up=norm(cross(rt,dir));
  V a=rt*cosf(roll)+up*sinf(roll);up=up*cosf(roll)-rt*sinf(roll);rt=a;
  fl=W*zoom;cx=W*px;cy=H*py;
 }
 V project(V p){V v=p-at;float z=dot(v,dir);float iz=1.f/max(z,.004f);return {cx+fl*dot(v,rt)*iz,cy-fl*dot(v,up)*iz,iz};}
 V local(float x,float y,float z){return at+(dir+rt*((x*W-cx)/fl)-up*((y*H-cy)/fl))*z;}
}cam;
struct Light{V p,col;float r;};
vector<Light> lamps;
vector<Light> flashlights;
float power=1,blackout=1;
V sunDir,fillDir;float warmth;
float scan=2,ignite=1,explode=0,warpX=0;
int assemble=0;
void frame(float t){
 T=t;S=W/1920.f;power=blackout=1.f;assemble=0;scan=2;ignite=1;explode=0;warpX=0;
 sunDir=norm({-.52f,.93f,-.58f});fillDir=norm({.58f,.36f,.72f});warmth=.27f;
 lamps.clear();flashlights.clear();
 fill(zbuf.begin(),zbuf.end(),0);
}
void sky(int k,float xoff=0,float yoff=0,float zoom=1.f,float roll=0,float alpha=1.f){
 auto tex=bg[k].data();float kx=3072.f/(W*zoom),co=kx*cosf(roll),si=kx*sinf(roll);
 for(int y=0;y<H;y++){
  float u0=1536+3072*xoff-(W*.5f)*co-(y-H*.5f)*si;
  float v0=864+1728*yoff-(W*.5f)*si+(y-H*.5f)*co;
  for(int x=0;x<W;x++){
   float u=u0+x*co,v=v0+x*si;
   int i=int(u),j=int(v);
   float fx=u-i,fy=v-j;
   i=clamp(i,0,3070);j=clamp(j,0,1726);
   auto p=tex+(j*3072+i)*3,q=p+9216;
   auto c=[&](int n){return mixf(mixf(p[n],p[n+3],fx),mixf(q[n],q[n+3],fx),fy);};
   img[y*W+x]=V(c(0),c(1),c(2))*(alpha/255.f);
  }
 }
}
void studio(bool gold0=false){
 V base=gold0?V(.094,.066,.052):V(.032,.076,.107);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  float a=1.f-sat(sq((x-.56f*W)/(.75f*W))+sq((y-.44f*H)/(.8f*H)));
  img[y*W+x]=V(.012,.023,.042)+base*(a*a*1.62f)+V(.011,.013,.019)*(.5f+.5f*rs((x/3)+(y/3)*W));
 }
}
bool visible(V a,float r){return a.z>0&&a.x>=-r&&a.x<W+r&&a.y>=-r&&a.y<H+r;}
void aura(float u,float v,float r,V c,float thin=1,float depth=999,bool additive=true){
 if(r<.25f)return;
 float s=r*thin;
 int x0=max(0,int(u-2.75f*r)),x1=min(W,int(u+2.75f*r+1)),y0=max(0,int(v-2.75f*s)),y1=min(H,int(v+2.75f*s+1));
 float r2=1/(r*r),s2=1/(s*s);
 for(int y=y0;y<y1;y++){
  float g=sq(y-v)*s2;
  for(int x=x0;x<x1;x++){
   int p=y*W+x;
   if(zbuf[p]>depth)continue;
   float d=g+sq(x-u)*r2;
   float a=max(0.f,1.f-d*.125f);
   a*=a;a*=a;a*=a;
   if(additive)img[p]+=c*a;else img[p]=mix(img[p],c,a);
  }
 }
}
void glint(float u,float v,float r,V c,float streak=1.f){
 if(r<.09f)return;
 aura(u,v,r*3.9f,c*.19f);
 aura(u,v,r*1.2f,c*.62f);
 aura(u,v,r*.44f,(white*.57f+c)*1.25f);
 if(streak>0){
  aura(u,v,17*r,c*(.12f*streak),.012f);
  aura(u,v,6*r,c*(.24f*streak),.033f);
 }
}
void sun(float x,float y,V c,float a=1){
 float u=x*W,v=y*H;
 aura(u,v,W*.234f,c*(.24f*a),1,.0000001f);
 aura(u,v,W*.083f,c*(.44f*a),1,.0000001f);
 glint(u,v,46*S,c*(1.2f*a),1.6f);
 aura(u,v,.36f*W,c*(.08f*a),.006f);
 for(float d:{.39f,.83f,1.41f,1.55f,1.64f}){
  float r=W*(.004f+.023f*(.5f+.5f*sinf(d*31)));
  aura(u+(W*.5f-u)*d,v+(H*.5f-v)*d,r,c*.063f*a,1);
 }
}
// Perspective segment rasterizer, with subpixel coverage and tapered extremities.
void stroke(V a,V b,float width,V col,float endWidth=-1){
 if(endWidth<0)endWidth=width;
 if(a.z>=220||b.z>=220)return;
 float dx=b.x-a.x,dy=b.y-a.y;
 bool horiz=fabs(dx)>fabs(dy);
 if(!horiz){swap(a.x,a.y);swap(b.x,b.y);swap(dx,dy);}
 if(a.x>b.x){swap(a,b);swap(width,endWidth);dx=-dx;dy=-dy;}
 int mx=horiz?W:H,my=horiz?H:W;
 float sl=dy/max(.001f,dx),q=sqrtf(sl*sl+1);
 for(int x=max(0,int(a.x+.5f));x<min(mx,int(b.x+1.5f));x++){
  float t=sat((x-a.x)/max(.01f,dx)),y=mixf(a.y,b.y,t),z=mixf(a.z,b.z,t);
  float s=.5f*mixf(width,endWidth,t)*q;
  for(int j=max(0,int(y-s-.5f));j<min(my,int(y+s+1.5f));j++){
   int i=horiz?j*W+x:x*W+j;
   if(zbuf[i]<=z*1.01f)img[i]+=col*min(2*s,sat(s+.5f-abs(j-y)));
  }
 }
}
void link3(V a,V b,float w,V col){stroke(cam.project(a),cam.project(b),S*w,col);}
void drawTri(V a,V b,V c,V co,float wire=0,V edge=V()){
 float area=(c.y-a.y)*(b.x-a.x)-(c.x-a.x)*(b.y-a.y);
 if(fabs(area)<.004f||a.z>100||b.z>100||c.z>100)return;
 int x1=clamp(int(ceilf(min(a.x,min(b.x,c.x)))),0,W),x2=clamp(int(max(a.x,max(b.x,c.x)))+1,0,W);
 int y1=clamp(int(ceilf(min(a.y,min(b.y,c.y)))),0,H),y2=clamp(int(max(a.y,max(b.y,c.y)))+1,0,H);
 if(x1>=x2||y1>=y2)return;
 float inv=1.f/area;
 float bx=(c.y-a.y)*inv,by=(a.x-c.x)*inv;
 float cx=(a.y-b.y)*inv,cy=(b.x-a.x)*inv;
 float e1=wire/sqrtf(bx*bx+by*by+1e-8f),e2=wire/sqrtf(cx*cx+cy*cy+1e-8f),e3=wire/sqrtf(sq(cx+bx)+sq(cy+by)+1e-8f);
 for(int y=y1;y<y2;y++){
  float v=by*(y-a.y)+bx*(x1-a.x),w=cy*(y-a.y)+cx*(x1-a.x);
  for(int x=x1;x<x2;x++,v+=bx,w+=cx){
   if(v<-.00006f||w<-.00006f||v+w>1.00006f)continue;
   int i=y*W+x;
   float z=a.z+v*(b.z-a.z)+w*(c.z-a.z);
   if(z<=zbuf[i])continue;
   zbuf[i]=z;
   img[i]=wire==0?co:co+edge*sat(1.18f-min(min(v*e1,w*e2),(1-v-w)*e3));
  }
 }
}
// Bake per-panel sky visibility by projecting the hull onto a Fibonacci sphere of depth maps.
void bake(Model&m,int lod){
 int samples=lod?16:30,n=400;
 W=H=n;img.resize(n*n);zbuf.resize(n*n);
 for(auto &tr:m.tris)tr.ao=0;
 for(int j=0;j<samples;j++){
  float y=(j+.5f)/samples*2-1;V dir=V(sqrtf(1-y*y)*cosf(j*2.39996f),y,sqrtf(1-y*y)*sinf(j*2.39996f));
  cam.set(dir*60,{},5.23f);fill(zbuf.begin(),zbuf.end(),0);
  for(auto&f:m.tris)drawTri(cam.project(f.a),cam.project(f.b),cam.project(f.c),white);
  for(auto&f:m.tris){
   V p=cam.project((f.a+f.b+f.c)/3);
   int i=clamp(int(p.x+.5f),0,n-1)+clamp(int(p.y+.5f),0,n-1)*n;
   f.ao+=sat((p.z-zbuf[i]+.000021f)*81000.f)*2.5f/samples;
  }
 }
 for(auto&f:m.tris)f.ao=.28f+.72f*sat(f.ao);
}
void load(){
 setNoise();
 for(int j=0;j<4;j++){
  bg[j].resize(3072*1728*3);string name="../work/sky"+to_string(j)+".raw";
  ifstream fi(name,ios::binary);if(!fi)throw runtime_error(name);fi.read((char*)bg[j].data(),bg[j].size());
 }
 for(int k=0;k<2;k++)for(int j=0;j<3;j++){
  auto&m=models[k][j];if(k)buildAlien(m,j);else buildHuman(m,j);bake(m,j);
  cerr<<(k?"Alien ":"Human ")<<j<<"  "<<m.tris.size()<<" tris\n";
 }
}
void resizebuf(int w,int h){W=w;H=h;img.resize(w*h);zbuf.resize(w*h);}
void hull(int k,V pos,float size,Mat r=Mat(),float thr=1,int lod=-1){
 V p=cam.project(pos);
 if(p.z>100)return;
 float scale=fl*size*p.z;
 if(!visible(p,scale*8))return;
 V hue=k?gold:blue,led=k?V(1,.47,.08):ex;
 if(scale<1.08f){
  aura(p.x,p.y,max(.62f,scale*1.95f),led*.84f,.48f,p.z);
  return;
 }
 if(lod<0)lod=scale>38*S?0:scale>9*S?1:2;
 auto&m=models[k][lod];
 V view=r.inv(norm(cam.at-pos));
 V light=r.inv(sunDir),sec=r.inv(fillDir),h=norm(view+light),h2=norm(view+sec);
 V key=mix(V(.87f,.959f,1.07f),V(1.25f,.89f,.61f),warmth);
 V alt=mix(V(.98f,.62f,.41f),V(.31,.59,.88),warmth);
 if(assemble)alt=led*.87f;
 V fog=V(.055,.088,.142)*(1.f/(1+scale*.25f));
 auto proj=[&](V v){return cam.project(pos+(r*v)*size);};
 int i=0;
 for(auto&f:m.tris){
  i++;
  V mid=(f.a+f.b+f.c)*.33333f;
  float dist=k?(abs(mid.z)*.146f+abs(mid.x)*.072f):(.5f-mid.x*.093f);
  float sol=assemble?smooth(dist-.074f,dist+.049f,scan):1;
  V delta;
  if(assemble&&explode>0){
   if(k)delta=V(.19f*mid.x,mid.y*.62f,mid.z*.76f)*explode;
   else delta=V(mid.x*.127f,mid.y*.86f,mid.z*.34f)*explode;
  }
  V a=proj(f.a+delta),b=proj(f.b+delta),c=proj(f.c+delta);
  if((a.x<0&&b.x<0&&c.x<0)||(a.x>=W&&b.x>=W&&c.x>=W)||(a.y<0&&b.y<0&&c.y<0)||(a.y>=H&&b.y>=H&&c.y>=H))continue;
  if(fabs((c.y-a.y)*(b.x-a.x)-(c.x-a.x)*(b.y-a.y))<.014f)continue;
  V n=f.n;if(dot(n,view)<0)n=-n;
  float nl=dot(n,light),nf=dot(n,sec);
  float sp=sat(dot(h,n)),sp2=sat(dot(h2,n));
  sp*=sp;sp*=sp;sp*=sp;sp*=sp;sp2*=sp2;sp2*=sp2;sp2*=sp2;
  float rim=sq(sq(1.f-sat(dot(view,n))));
  V refl=key*((1.06f+rim*.32f)*max(0.f,nl))+alt*(sat(nf)*.54f);
  V ambient=V(.128,.172,.246)*(.77f+.45f*dot(r*n,V(0,1,0)));
  V col=(f.col*(ambient+refl)+key*(.34f*sp+.67f*sq(sp*sp))+alt*(.21f*sp2)+mix(alt,key,sat(nl+.26f))*(.33f*rim))*f.ao+fog;
  if(k)col=col*V(.83f,.79f,.8f);
  if(f.e>0)col=mix(col,f.col*f.e*(k?.75f:.89f),ignite);
  for(auto&l:flashlights){
   V d=l.p-(pos+r*mid*size);float inv=1.f/sqrtf(.001f+dot(d,d));
   col+=l.col*f.col*(sat(.19f+dot(r*n,d)*inv)*min(2.f,sq(l.r*inv))*f.ao);
  }
  if(assemble&&sol<1){
   float illum=bell((scan-dist)*21);
   V edge=led*(.41f+.48f*sat(float(f.ao)))+white*.06f;
   float detail=sat(.3f+(.08f/S)*(len(a-b)+len(b-c)));
   drawTri(a,b,c,mix(col*.12f+led*.039f,col,sol)+led*(illum*.66f),1.32f/S,edge*((1-sol)*detail));
  }else drawTri(a,b,c,col);
 }
 if(ignite<=0)return;
 for(auto &l:m.lights){
  V a=proj(l.p);float sz=max(.74f*S,min(69.f*S,l.r*scale));
  if(visible(a,sz*8))lamps.push_back({V(a.x,a.y,a.z*1.042f),l.col*(ignite*(.87f+.15f*sinf(T*5+l.p.x))),sz});
 }
 for(auto&j:m.jets){
  V a=proj(j.p),b=proj(j.p-V((.69f+7*j.r)*thr,0,0));
  float sz=max(.69f*S,j.r*scale);
  if(!visible(a,sz*20))continue;
  float a0=ignite*(.62f+.38f*thr)*(.89f+.12f*sinf(T*32+pos.z*11));
  if(a.z<100&&b.z<100&&thr>.05){
   for(float frac:{1.f,.73f,.52f,.26f})stroke(a,mix(a,b,frac),max(1.f,sz*(1.09f+frac)),j.col*(a0*.139f),.02f);
   stroke(a,mix(a,b,.69f),max(1.f,sz*1.06f),j.col*(a0*.48f),.012f);
   stroke(a,mix(a,b,.25f),max(1.f,sz*.61f),white*(a0*.52f),.04f);
  }
  lamps.push_back({V(a.x,a.y,a.z*1.032f),j.col*a0,sz});
 }
}
void lampsOn(){
 for(auto &l:lamps){
  V p=l.p;
  if(p.z>120||!visible(p,0))continue;
  if(zbuf[int(p.y)*W+int(p.x)]>p.z)continue;
  glint(p.x,p.y,l.r,l.col*.79f,l.r>3*S?.43f:0.f);
 }
}
