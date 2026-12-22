#pragma once
#include "post.h"
void starDust(int n,float time,float speed=.003f,float strength=1,float dir=1){
 for(int i=1;i<n+1;i++){
  float seed=rn(i*87+67),dist=.043f+.92f*seed*seed*seed;
  float x=fract(rn(i*8-134)+time*speed*dir*(.07f+dist)),y=fract(rn(i*30+261)+.32f*time*speed*dist);
  float w=(.2f+1.8f*dist)*S;
  V c=V(.57f,.78f,1.f)*((.32f+.20f*sinf(T*3+rs(i)*126))*strength);
  if(i%8==0)c=V(1,.63,.3)*strength*.41f;
  if(speed<.041f) aura(x*W,y*H,w,c);
  else stroke({x*W,y*H,.19f},{x*W+W*dist*speed*.031f*dir,y*H+.32f*H*dist*speed*.031f,.19f},w,c,.15f);
 }
}
void engineeringGrid(float t,float gain,bool warm=false){
 V col=(warm?V(1,.57,.19):V(.32,.74,1))*gain;
 for(int j=0;j<2;j++)for(int i=-28;i<=28;i++){
  V a=cam.project(j?V(i,-2.28f,-34):V(-34,-2.28f,i));
  V b=cam.project(j?V(i,-2.28f,34):V(34,-2.28f,i));
  if(a.z>140)a=cam.project(j?V(i,-2.28f,-5):V(-5,-2.28f,i));
  if(b.z>140)b=cam.project(j?V(i,-2.28f,5):V(5,-2.28f,i));
  stroke(a,b,.86f*S,col*(i%5?.064f:.156f));
 }
 for(int j=0;j<3;j++){
  V q;
  for(int i=0;i<=260;i++){
   float a=i*PI/130+t*.17f;
   float r=5.8f+j*.23f;V v=cam.project({r*cosf(a),-2.28f,r*sinf(a)});
   if(i&&(j==0||j==1&&i%13==0||j==2&&i%65<=6))stroke(q,v,(j==2?3:1)*S,col*(j==2?.57f:.32f));q=v;
  }
 }
}
void intro(){
 float u=T*.25f;
 sky(0,-.047f+.028f*u,.005f+u*.014f,1.155f+.086f*u,-.057f+.021f*u,.92f);
 cam.set({-9+u*4,3,13},{0,0,0},1.03f,-.21f,.742f,.659f);
 sunDir=norm({.34f,.78f,-.67f});fillDir=norm({-1.f,-.13f,.28f});warmth=.73f;
 for(int i=0;i<110;i++){
  float z=36+rn(i*52)*149,px=.765f+rs(i*27)*.225f,py=.418f+rs(i+22)*.158f-(px-.79f)*.52f;
  V p=cam.local(px,py,z);
  hull(1,p,rn(33+i*7)*.145f+.08f,Mat(PI+.4f,.056f,-.15f),.35f,2);
 }
 for(int i=0;i<28;i++){
  float z=17+rn(i*67)*41;V p=cam.local(.62f+.36f*rn(i*51),.63f+rs(158-i)*.39f,z);
  hull(0,p+V((u-.6f)*3,0,0),.116f+.2f*rn(i*138),Mat(.5f,.06f,-.32f),1.42f);
 }
 hull(0,{.3f+u,-1.26f,3.2f},.34f,Mat(.59f,-.04f,-.05f),1.21f);
 hull(0,{.23f-u,1.8f,-1.3f},.39f,Mat(.32f,-.03f,-.2f),1.2f);
 hull(0,{0,0,0},.92f,Mat(.32f,.026f,-.17f),1.25f,0);
 lampsOn();sun(.631f-.019f*u,.283f-.037f*u,{1,.73f,.42f},1.01f);
 starDust(175,T,-.013f,.65f);power=.98f+.34f*bell(8*T);
}
V route(float v,int side){
 return {-10.f+v*16.9f,1.83f*sinf(PI*v)*side,side*5.8f*sinf(PI*v)};
}
void plan(){
 float t=T-4,u=t/5,s=smooth(.72f,4.76f,t);
 studio();
 cam.set({3.47f-5.7f*u,16+3*u,17-6*u},{},.72f,.052f-.12f*u,.508f,.526f);
 engineeringGrid(t,1.48f);
 for(int i=-14;i<=14;i++){
  link3({(float)i,0,-8},{(float)i,0,8},1,V(.035,.074,.096));
  link3({-15,0,i*.65f},{15,0,i*.65f},1,V(.028,.062,.083));
 }
 for(int k=0;k<2;k++){
  V c=(k?gold:blue);
  V ctr=k?V(7.2f-s*.6f,0,0):V(-10.f,0,0);
  float r=fract(T*.72f+k*.4f);
  for(int i=0;i<128;i++){
   auto p=[&](float a,float v){return ctr+V(v*cosf(a*PI/64),0,v*sinf(a*PI/64));};
   if(i%4<2)link3(p(i,2.57f),p(i+1,2.57f),1.1f,c*.7f);
   link3(p(i,5*r),p(i+1,5*r),2.f,c*((1-r)*.73f));
  }
  V p=cam.project(ctr);
  aura(p.x,p.y,185*S,c*.138f,.73f);
 }
 float tr=smooth(.54f,2.85f,t),move=smooth(.67f,4.85f,t)*.88f;
 for(int side:{-1,1}){
  for(int i=1;i<=140*tr;i++){
   float v=i/140.f;V c=mix(blue,white,.31f)*(.78f+bell((v-move)*11)*.62f);
   link3(route(v-1/140.f,side),route(v,side),2.9f,c);
   if(i%6==1)link3(route(v-1/140.f,side)+V(0,.26f,0),route(v,side)+V(0,.26f,0),1.7f,c*.9f);
   link3(route(v-1/140.f,side),route(v,side),10,c*.17f);
  }
  for(int i=0;i<16;i++){
   float v=move-.048f*(i/3);V p=route(max(0.f,v),side)+V(min(0.f,v)*14.f,.08f,.61f*side+(i%3-1)*.586f*side);
   float a=atan2f(-18.f*cosf(v*PI)*side,16.f);
   hull(0,p,i?.079f:.119f,Mat(move>0?a:0.f),1.5f,2);
   V pt=cam.project(p);
   aura(pt.x,pt.y,S*(i?9:15),ex*.56f);
   if(i%3==1){V q=p;q.y=-2.28f;link3(q,p,.96f,blue*.25f);}
  }
 }
 for(int i=0;i<22;i++){
  float z=i==0?0:((i+1)/2)*.44f*(i%2?1:-1);
  V p={6.98f+abs(z)*.66f-s*.6f,.12f,z};
  hull(1,p,i?.117f:.277f,Mat(PI),.65f,i?2:1);
  V pt=cam.project(p);aura(pt.x,pt.y,S*(i?12:36),gold*.49f);
 }
 lampsOn();starDust(137,T,.007f,.47f);
}
void modelshot(bool a){
 float t=T-(a?14:9),u=t/(a?4:5),f=smooth(0,1,u);
 studio(a);assemble=1;
 float ang=a?mixf(.12f,1.29f,u):mixf(.72f,-.884f,u);
 float R=a?15.72f:12.5f;
 cam.set({R*sinf(ang),a?8.24f-5*f:3.2f+2.26f*f,R*cosf(ang)},{},a?1.073f:1.006f,(a?.071f:-.177f)+.148f*u,.537f,.501f);
 engineeringGrid(t,.89f,a);
 scan=mixf(-.04f,1.14f,smooth(.015f,.798f,u));
 explode=a?.60f*(1-smooth(.14f,.76f,u)):.21f*(1-smooth(.036f,.34f,u));
 ignite=smooth(.696f,.797f,u);
 sunDir=norm({.32f,.92f,-.35f});warmth=a?.89f:.27f;
 hull(a,{0,.11f*sinf(T*2),0},a?.973f:.94f,Mat(0,.018f,ang*.22f-.125f),.86f+.36f*bell((u-.825f)*13),0);
 lampsOn();starDust(127,T,.015f,.61f);
}
int fleetCount(float t){return min(96,1+int(smooth(0,2.9f,t)*96));}
void pattern(){
 float t=T-18,u=t/4,b=smooth(1.51f,3.19f,t);
 studio();if(b>0){auto prev=img;sky(1,-.06f+.021f*u,.064f,1.23f,-.12f);for(int i=0;i<W*H;i++)img[i]=mix(prev[i],img[i],b);}
 cam.set({-14.f-27*u,13.f-6.5f*u,17.f+6*u},{.3f,0,0},.886f,-.128f-.126f*u);
 if(b<1)engineeringGrid(t,.88f*(1-b));
 if(b>.1f)sun(.717f,.312f,V(.85f,.74f,.54f),b);
 for(int i=0;i<fleetCount(t);i++){
  int k=i/2;float z=(1.8f+2.29f*(k%6))*(i%2?-1:1);
  V p={9.f-(k/6)*5.15f+.88f*abs(z-1.8f),-2.2f+.66f*(k%6)+.71f*sinf(k*.66f),z};
  float d=smooth(-.01f,.17f,(t-2.9f*(.5f-sinf(asinf(1.f-2*i/96.f)/3.f))));
  if(d<.04f)continue;
  float m=.285f+.094f*(k%6==0);
  hull(0,p,m*d,Mat(.02f,.03f,-.093f),.45f+b);
  if(b<1){
   V a=cam.project(p),c=cam.project(p+V(2.86f,0,0));
   stroke(a,c,1.3f*S,blue*(1-b));
   V r=a;r.y+=18.f*S;stroke(a,r,1.1f*S,blue*(1-b));
   if(d<.94f)glint(a.x,a.y,12*S*(1-d),ex*.81f,.52f);
  }
 }
 lampsOn();starDust(265,T,.1f,.83f,-1);
}
void spinup(){
 float t=T-22,u=t/3,p=smooth(.0f,2.84f,t);
 sky(1,-.02f+u*.05f,.061f,1.27f,-.111f,.79f);
 cam.set({-9.72f-p*5,1.5f-.68f*p,3.24f-2.95f*p},{-2.66f,-.36f,0},1.08f,.22f-.27f*u,.531f,.50f);
 for(int i=0;i<67;i++){
  V q=cam.local(.02f+.97f*rn(56+i*16),.14f+.74f*rn(343+i*21),20+45*rn(341+i));
  hull(0,q,.48f*rn(i*19+22)+.12f,Mat(.14f,.01f,-.22f),1+1.1f*p);
 }
 hull(0,{.68f*t+17*powf(u,6),-.6f,0},1.43f,Mat(.089f,.038f,-.095f),.54f+1.25f*p,0);
 lampsOn();starDust(417,T,.23f,.89f,-1);
 blackout=1-smooth(2.33f,2.63f,t);
}
void opening(){
 if(T<4)intro();
 else if(T<9)plan();
 else if(T<18)modelshot(T>=14);
 else if(T<22)pattern();
 else spinup();
}
