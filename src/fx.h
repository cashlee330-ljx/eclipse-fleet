#pragma once
#include "renderer.h"
const int NF=64,FS=376;
struct FP{unsigned char r,g,b,a;};
vector<FP> flames;
void cookFire(){
 if(!flames.empty())return;
 flames.resize(NF*FS*FS);
 string fn="../work/fire-v4.cache";ifstream f(fn,ios::binary);
 if(f&&f.read((char*)flames.data(),4*flames.size()))return;
 for(int j=0;j<NF;j++){
  float t=(float)j/NF;
  for(int v=0;v<FS;v++)for(int u=0;u<FS;u++){
   FP& p=flames[j*FS*FS+v*FS+u];
   float x=(u+.5f)*2/FS-1,y=(v+.5f)*2/FS-1,r=sqrtf(x*x+y*y);
   p={0,0,0,0};if(r>.985f)continue;
   float a=x*(3.42f-.93f*t),b=y*(3.42f-.93f*t),h=fbm(a+t*.51f,b-t*.21f,6,.55f);
   float q=fbm(a*2.4f-3+h*.91f+t*.65f,b*2.4f+h*.36f-t*1.24f,7,.587f);
   float g=fbm(a*5+q*1.68f+t,b*5+h*2.9f-t,6,.603f);
   float e=fbm(a*10+q*4.35f,b*10+g*.85f+t,5,.67f);
   float dens=1.f-r*1.46f+.51f*h+.40f*q+.167f*g+.15f*e;
   float al=smooth(-.033f,.097f,dens)*(1-smooth(.82f,.963f,r))*(1-smooth(.66f,1.f,t));
   if(al<.001f)continue;
   float heat=1.01f-t*1.51f+.35f*h-.71f*q+.32f*g+.134f*e-.646f*r+.17f*sin(dens*10-q*7)+.18f*bell((dens-.078f)*10);
   float spots=sat(.47f+q*.67f+h*.37f+g*.72f+e*.35f);
   V c=V(.032,.039,.057)+V(.18,.138,.112)*spots+V(.36,.062,.011)*smooth(-.23f,.35f,heat);
   c+=V(1.18,.21,.01)*smooth(.21f,.61f,heat)+V(.31,.87,.167)*smooth(.56f,.864f,heat)+V(.11,.47f,1.12f)*smooth(.76f,1.17f,heat);
   p={(unsigned char)(min(2.1f,c.x)*120),(unsigned char)(min(2.1f,c.y)*120),(unsigned char)(min(2.1f,c.z)*120),(unsigned char)(al*255)};
  }
 }
 ofstream(fn,ios::binary).write((char*)flames.data(),4*flames.size());
}
void puff(float x,float y,float r,float t,float ang,float opacity,float z){
 if(t<0||t>=1||r<.85f||opacity<.01f)return;
 float co=cosf(ang)*.5f*FS/r,si=sinf(ang)*.5f*FS/r;
 int base=FS*FS*int(t*NF);
 for(int j=max(0,int(y-r));j<min(H,int(y+r+1));j++){
  float x0=.5f*FS-(j-y)*si-x*co,y0=.5f*FS+(j-y)*co-x*si;
  for(int i=max(0,int(x-r));i<min(W,int(x+r+1));i++){
   int u=x0+co*i,v=y0+si*i,idx=j*W+i;
   if(u<0||u>=FS||v<0||v>=FS||zbuf[idx]>z)continue;
   FP p=flames[base+v*FS+u];if(p.a==0)continue;
   img[idx]=mix(img[idx],V(p.r,p.g,p.b)*(1.f/120),p.a*(opacity/255));
  }
 }
}
void wave(float x,float y,float r,float crush,float ang,V col,float w){
 float co=cosf(ang),si=sinf(ang);
 for(int n=0;n<4;n++){
  V a;
  for(int i=0;i<=280;i++){
   float t=2*PI*i/280;
   float d=r*(1.f+rs(i/4+5)*.00041f+n*.017f);
   float u=d*cosf(t),v=d*sinf(t)*crush;
   V b=V(x+u*co-v*si,y+u*si+v*co,1.1f);
   float f=.65f+.3f*sinf(t*3.17f+.71f)+.12f*rs(i/7+15);
   if(i){
    stroke(a,b,(n==0?2.8f:1.f)*w*S,col*((n==0?.9f:.22f)*f));
    if(n==0)stroke(a,b,14*w*S,col*(.18f*f));
   }
   a=b;
  }
 }
}
// Debris is projected from radial velocities rather than scaling an explosion plate.
void boom(V p,float age,float radius,int seed,bool hero=false,float tilt=-.103f){
 if(age<0||age>2.167f)return;
 V a=cam.project(p);
 float sz=radius*fl*a.z,tm=age;
 if(!visible(a,sz*4)||a.z>=100||sz<1)return;
 float x=a.x,y=a.y;V flare=V(1,.48,.117);
 float shock=smooth(0,.055f,tm)*(1-smooth(.12f,1.40f,tm));
 float hit=bell((tm-.061f)*9.8f);
 if(hero&&tm>.01f)wave(x,y,sz*(.34f+3.04f*tm),.275f,tilt,V(1,.64f,.36f)*shock*1.19f,1.54f);
 aura(x,y,sz*(1.22f+.69f*tm),gold*(.12f*shock+.12f*hit));
 int count=hero?510:sz>66*S?173:32;
 for(int i=0;i<count;i++){
  int id=seed+i*37;
  V dir=norm(rndV(id+591));
  float u=tm-.17f*rn(id+12);
  if(u<0)continue;
  float bright=(1-smooth(.037f+rn(id)*.58f,1.32f,u))*(.35f+.76f*rn(id+16));if(bright<.01f)continue;
  float speed=(.56f+sq(rn(id+4))*3.86f)*radius;
  V pt=p+dir*speed*(u+.10f);
  V head=cam.project(pt),tail=cam.project(pt-dir*(speed*(.015f+rn(id+31)*.076f)));
  float w=(.58f+rn(id+21)*1.55f)*S*min(1.2f,.64f+sz/(390*S));
  stroke(tail,head,w*.26f,V(1.67f,.81f,.203f)*bright,w);
  if(i%4==0&&visible(head,20))aura(head.x,head.y,2.37f*w,V(1.15,.46,.12)*bright);
  if(i%8==0&&visible(head,18)){
   float size=(2.6f+.017f*sz)*(.62f+rn(id+5))*min(1.f,sz/93.f);
   V b=V(cosf(id+T*7),sinf(id+T*7),0)*size,c(-b.y,b.x,0);
   drawTri(head-b*1.77f,head+b,head+c*1.44f, V(.056,.04,.049)+flare*(.168f*bright));
   stroke(head-b*1.77f,head+c*1.44f,w,flare*bright);
  }
 }
 float r=sz*(.09f+1.f-expf(-age*5.5f))*(1+.27f*tm);
 float f=tm/(hero?2.0f:1.58f);
 float z=a.z*1.34f;
 puff(x,y,r*1.16f,f,.74f*seed+.29f*tm,1,z);
 int m=hero?18:sz<80*S?3:9;
 for(int i=1;i<=m;i++){
  int id=seed*1067+i*47;
  float t=f-rn(id)*.19f;
  if(t<0)continue;
  float angle=rn(id+1)*6.28f,d=r*(.209f+.73f*rn(id+7));
  float w=r*(.147f+.28f*rn(id+3))*smooth(.0f,.08f,t);
  puff(x+cosf(angle)*d,y+sinf(angle)*d*.85f,w,t*(1.27f+.58f*rn(id+11)),angle+.54f*t,.94f,z);
 }
 float g=.62f*hit+.18f*shock;
 if(g>.006f){
  glint(x,y,sz*(.083f+.4f*hit),V(1,.71,.41)*(g*1.5f),1.41f);
  aura(x,y,sz*1.2f,V(1,.45,.095)*(g*.32f));
  aura(x,y,sz*2.f,V(1,.65,.27)*(.22f*hit),.008f);
 }
}
void heat(V pos,float ref,float r){if(ref>-.16f&&ref<1.5f)flashlights.push_back({pos,V(1.82,.56,.126)*(.41f*bell(ref/.46f)+bell((ref-.07f)*11)),r});}
void beam(V a,V b,int team,float w,float p,float volley=0){
 V u=cam.project(a),v=cam.project(b);
 if(max(u.z,v.z)>100||p<=.007f)return;
 V c=team?V(1,.23,.033):V(.074,.5f,1);
 float width=w*S;
 stroke(u,v,width*7.1f,c*(.094f*p),width*5.f);
 stroke(u,v,width*2.7f,c*(.48f*p),width*1.76f);
 stroke(u,v,width,(c*.77f+white*1.1f)*p,width*.67f);
 if(volley>0&&visible(u,140))glint(u.x,u.y,S*(12.f+2.75f*w)*volley,c*(p*1.91f),1.5f);
}
void bolt(V a,V b,int team,float age,float duration,float w,float bright=1){
 float u=age/duration;if(u<0||u>1.26f)return;
 V back=mix(a,b,sat(u-.23f)),head=mix(a,b,sat(u));
 beam(back,head,team,w,bright*(1-smooth(1,1.23f,u)),1.04f*(1-smooth(.06f,.29f,u)));
 V p=cam.project(head);
 if(visible(p,15)&&p.z<100&&w>1.58f)glint(p.x,p.y,w*S*2,(team?gold:blue)*.92f,0);
}
void streakfield(int n,float t,float gain,int seed=544){
 for(int i=0;i<n;i++){
  int id=i*47+seed,k=i%2;
  float x=fract(rn(id)+t*(.17f+rn(id+1)*.52f));
  float z=27+rn(id+2)*94;
  V a=cam.local(.06f+rs(id+31)*.15f,.52f+rs(id+8)*.61f,z),b=cam.local(.87f+rs(id+5)*.24f,.43f+rs(id+68)*.54f,z+rs(id+12)*16);
  if(k)swap(a,b);
  bolt(a,b,k,x,.3f+rn(id+17)*.66f,.54f+.92f*rn(id+76),(.29f+rn(id+11)*.57f)*gain);
 }
}
void flydust(float t,float focusx=.5f,float focusy=.485f,float speed=1){
 for(int i=1;i<282;i++){
  float a=rs(i*87)*PI,z=.072f+fract(rn(i*14)-t*speed*(.13f+.14f*rn(i*91)));
  V cen(focusx*W,focusy*H,1);
  V q=V(cosf(a),sinf(a),0)*(W*(.01f+rn(i*34)*.39f)/z);
  stroke(cen+q,cen+q*(1+.009f*speed/z),S*(.33f+rn(i)*.84f),V(.48,.79,1)*(.21f+rn(i+34)*.43f),.13f);
 }
}
