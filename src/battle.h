#pragma once
#include "fx.h"
V shake(float size){
 float t=T*57;
 return V(sinf(t)+.44f*cosf(t*.784f),.75f*sinf(t*.563f)+.4f*cosf(t*2.44f),0)*size;
}
void flotilla(int side,int number,int seed,float x,float y,float spreadx,float spready,float near1,float far1,float yaw,float strength,float drift,float sy=0){
 for(int i=0;i<number;i++){
  int id=seed+113*i;
  float z=mixf(near1,far1,rn(id+67));
  float v=rs(id)*spreadx;
  float u=rs(id+3)*spready+v*sy;
  float xx=fract(x+v+drift*(.064f+21.f/z)) ;
  V p=cam.local(xx,y+u,z);
  float scale=(.081f+.31f*sq(rn(id+7)))*strength;
  hull(side,p,scale,Mat(yaw+.138f*rs(id+120),.11f*rs(id+153),.52f*rs(id+29)),.55f+rn(id+16)*.91f);
 }
}
void distantHits(float t,int n,float power,int seed){
 for(int i=0;i<n;i++){
  int id=i*1121+seed;float age=fract(t*(.23f+.27f*rn(id))+rn(id+2))*3.41f;
  if(age>1.32f)continue;
  boom(cam.local(rn(id+32),.416f+rs(id+9)*.322f,69+rn(id+17)*83),age,(.32f+rn(id+5)*2.03f)*power,i,false);
 }
}
void charge(){
 float t=T-25,u=t/4;
 float rot=.141f-.26f*u;
 sky(1,.047f-u*.071f,.045f+.017f*u,1.315f,-rot,.89f);
 cam.set({0,0,0},V(1,.067f-.12f*u,-.068f+.103f*u)+shake(.00078f),.742f+.07f*u,rot,.49f,.516f);
 sunDir=norm({.47f,.89f,-.75f});fillDir=norm({-.68f,.2f,.45f});warmth=.59f;
 sun(.354f+.087f*u,.258f,V(1,.72f,.39f),.82f);
 flotilla(1,157,128,.514f,.421f,.39f,.113f,82,202,PI,.943f,.004f*t,-.17f);
 V target={91,-.04f,4.6f};hull(1,target,1.61f,Mat(PI,.03f,.22f),.48f,1);
 // Converging human squadrons. All ships have independent positions in world space.
 for(int i=0;i<91;i++){
  int side=(i%2)*2-1;
  int id=i*371;
  float z=side*(5.0f+23.7f*rn(78+id));
  float x=16.3f+32*rn(id+711)+t*(1.49f+rn(id+38)*4.72f);
  float y=rs(id+22)*9.7f-1.24f;
  V p={x,y,z*(1-u*.23f)};
  float k=.23f+.387f*rn(id+73);
  Mat r(.175f*side,-.01f*y,-.18f*side+sin(T*1.53+i)*.04f);
  hull(0,p,k,r,1.47f);
  V end=target+rndV(id+712)*11;
  float s=t-2.44f-rn(id+41)*1.4f;
  if(s>0)bolt(p+r.x*(5*k),end,0,s,.55f,.96f+rn(i)*2.26f);
 }
 for(int i=0;i<6;i++){
  float h=t-(.16f+i*.372f),side=i%2?-1:1;
  V p={6.3f+h*(4.25f+i*.19f),1.69f*rs(i*66+175)+(i%3==0?1.07f:-1.49f),side*(4.3f+.31f*i-.51f*h)};
  if(p.x<4.6f)continue;
  float scale=.314f+rn(i+5)*.21f;
  hull(0,p,scale,Mat(side*.16f,.083f,-side*.26f),1.62f);
  bolt(p+V(2.6f,0,0),target+rndV(i)*7,0,t-2.63f-i*.164f,.403f,2.87f);
 }
 V a=V(11.07f+t*2.11f,-1.12f-.42f*t,-3.17f-.16f*t);
 V b=V(6.45f+t*3.71f,1.86f-.24f*t,3.82f+.12f*t);
 Mat m(-.147f,.034f,.091f),n(.168f,-.021f,-.174f);
 hull(0,a,.961f,m,1.02f,0);hull(0,b,.717f,n,1.31f,0);
 lampsOn();
 for(int i=0;i<7;i++){
  float s=t-(2.5f+i*.184f);V p=(i%2?b+n.x*3.64f:a+m.x*4.84f);
  bolt(p,target+rndV(i+56)*5,0,s,.347f,4.3f,1.14f);
 }
 if(t>2.64f)for(int i=0;i<12;i++)boom(target+rndV(i*61)*V(22,7,22),t-3.017f-rn(61*i)*.89f,2.51f+rn(i)*2.7f,i);
 flydust(t,.5f,.448f,1.8f);
 blackout=smooth(-.09f,.096f,t);
}
void counter(){
 float t=T-29,u=t/3.5f;
 float amp=bell((t-.85f)*4.55f)+bell((t-2.64f)*4.f);
 sky(2,-.040f+u*.089f,.022f-u*.074f,1.25f,.094f-.131f*u,.965f);
 V at={11.27f-u*2.31f,4.29f-u*2.5f,-10.85f-4.41f*u};
 cam.set(at+shake(.094f*amp),{},.855f-.146f*u,.158f-.24f*u,.686f,.414f);
 warmth=.84f;sunDir=norm({-.3f,.61f,-.74f});fillDir=norm({.32f,.13f,.67f});
 sun(.392f-.071f*u,.255f+.025f*u,V(1,.59f,.3f),.79f);
 flotilla(1,65,84,.738f,.364f,.315f,.317f,22,83,.15f,1.35f,-.08f*t,-.23f);
 flotilla(0,34,432,.193f,.44f,.18f,.41f,35,105,2.91f,1.18f,.051f*t,.14f);
 V target=cam.local(.12f+.059f*t,.789f-.042f*t,8.7f);
 V source={1.39f,.067f,0};
 heat(target,t-2.55f,4.2f);heat(source,t-.8f,2.6f);
 hull(1,{},1.077f,Mat(.08f*u,.046f,-.31f+.33f*u),.55f,0);
 if(t<2.69f)hull(0,target,.402f,Mat(2.947f,.036f,-.277f),1.15f,0);
 if(t<2.9f){
  float a=t-1.82f;
  if(a>0)hull(0,cam.local(-.27f+1.54f*a,.297f+.21f*a,5.82f),.24f,Mat(3.66f,.064f,.463f),1.58f,0);
 }
 lampsOn();
 V end=target+cam.rt*(.19f*(t-2.36f));
 V c=cam.project(source);
 streakfield(31,t,.94f);
 float l=smooth(0,.81f,t)*(1-smooth(1.36f,1.68f,t));
 glint(c.x,c.y,(14+53*l)*S,V(1,.53f,.182f)*(.45f+l*1.25f),1.15f);
 if(t>.754f){
  float e0=smooth(.74f,.83f,t)*(1-smooth(1.45f,1.79f,t));
  V b=cam.local(-.13f,.89f-.092f*(t-.8f),8.9f);
  beam(source,mix(source,b,smooth(.75f,.904f,t)),1,9+3*sinf(T*61),e0*1.29f,1.3f);
 }
 for(int i=0;i<5;i++)bolt(source,end+rndV(i+44)*.34f,1,t-2.02f-.18f*i,.528f,4.56f);
 distantHits(t,12,.72f,91);
 boom(target,t-2.55f,1.54f,21,true);
 boom(target+V(.88f,0,.42f),t-2.72f,1.05f,22);
 boom(target-V(.86f,-.23f,0),t-2.84f,1.26f,23);
 starDust(108,t,.212f,.85f,-1);
}
void melee(){
 float t=T-32.5f,u=t*.25f;
 float roll=.215f*cosf(t*1.89f);
 sky(3,.065f-.14f*u,.046f*sinf(t*2.f),1.387f,-roll,.92f);
 cam.set({0,0,12-5*t},V(.83f*sinf(t*2.1f),.68f*cosf(t*2.5f),-21-5*t)+shake(.071f),.706f,roll);
 sunDir=norm({-.47f,.63f,-.34f});warmth=.45f;
 sun(.28f+.043f*u,.226f+.08f*cosf(1.6f*t),V(.67f,.89f,1),.78f);
 V p1={4.23f,.68f,-6.86f},p2={-3.42f,-.97f,-16.1f};
 heat(p1,t-1.3f,8);heat(p2,t-3.30f,8);
 for(int i=0;i<145;i++){
  int id=i*147;int k=i%2;
  float x=rs(id)*49+(k?-1:1)*t*(4+rn(id+4)*3.61f);
  float y=rs(id+32)*17.f,z=-17.f-74*rn(id+67);
  float sc=.214f+rn(id+38)*.467f;
  V p={x,y,z};Mat m((k?PI:0)+rs(id+74)*.67f,.17f*rs(id+1),.42f*rs(id+6));
  hull(k,p,sc,m,1.24f);
 }
 for(int i=0;i<15;i++){
  int k=i%2;float h=t-rn(27+i)*4.44f;
  V p={(k?-1:1)*h*15.4f,rs(i*38+77)*5.18f+(i%2?-.61f:1.f),-6.42f-17*rn(i*12+78)};
  if(p.z>10-5*t)continue;
  hull(k,p,.325f+rn(i+19)*.43f,Mat((k?PI:0)+.235f*rs(i*11),.076f,(k?.43f:-.21f)),1.48f);
 }
 if(t<1.48f)hull(1,p1+V(2.16f*(1.3f-t),0,0),.67f,Mat(3.4f,.12f,.33f),1.1f);
 if(t<3.41f)hull(0,p2+V(-1.74f*(3.3f-t),0,0),.694f,Mat(.48f,.183f,-.312f),1.34f);
 if(t<1.51f)hull(1,cam.local(1.58f-t*1.56f,.48f-t*.11f,6.35f),.373f,Mat(PI-.11f,.029f,.36f),1.31f);
 if(t>1.68f&&t<3.2f)hull(0,cam.local(-.36f+(t-1.68f)*1.21f,.75f-.28f*(t-1.68f),6.86f),.38f,Mat(-.24f,.081f,.13f),1.36f);
 lampsOn();
 streakfield(67,t,1.12f,37);
 for(int i=0;i<12;i++){
  int k=i%2;V a=cam.local(k?1.37f:-.36f,.54f+rs(i*34)*.52f,7);
  V b=cam.local(k?-.36f:1.37f,.5f+rs(i*123)*.48f,13);
  bolt(a,b,k,t-i*.341f,.33f+.13f*rn(i+98),2.76f+.79f*rs(i*35));
 }
 distantHits(t,24,1.28f,465);
 bolt(cam.local(-.07f,.72f,12),p1,0,t-.95f,.35f,4.5f);
 bolt(cam.local(1.1f,.317f,7),p2,1,t-2.95f,.35f,3.8f);
 boom(p1,t-1.3f,2.03f,48,true,.106f);
 boom(p1-V(.8f,-.42f,0),t-1.46f,1.59f,49);
 boom(p2,t-3.30f,1.87f,51,true);
 boom(p2+V(.7f,0,-.34f),t-3.56f,1.65f,52);
 flydust(t,.48f,.47f,2.68f);
}
void flanks(){
 float t=T-36.5f,u=t/3.5f;
 sky(0,.012f+.051f*u,.085f-.099f*u,1.32f,.074f-.084f*u,.66f);
 cam.set({-18.f+u*6.87f,29.f-u*7.5f,-3.f+u*4.03f},{-5.6f+4.2f*u,.03f,0},.695f+.021f*u,.122f-.196f*u,.5f,.51f);
 sunDir=norm({.95f,.87f,-.38f});warmth=.81f;fillDir=norm({-.77f,.06f,-.43f});
 V center(0,0,0);
 for(int i=0;i<42;i++){
  int k=i*148;
  float a=rs(k+65)*PI,d=8.f+rn(k+41)*18;
  V p={d*cosf(a)+4.54f,rs(k+40)*3,d*sinf(a)};
  if(p.x<-4&&fabs(p.z)<8)continue;
  hull(1,p,.16f+.23f*rn(k+39),Mat(PI+rs(k+5)*.43f,-.018f,.33f*rs(k+109)),.84f);
 }
 hull(1,center,1.24f,Mat(PI,.05f,.061f*sinf(t)),.813f,0);
 vector<V> guns;
 for(int j=0;j<2;j++)for(int i=0;i<30;i++){
  int k=i/3;float d=j?1:-1;float v=1.377f+.407f*t-k*.158f+(i%3)*.054f;
  float z=(9.14f+(i%3)*2.38f+rs(i+54)*.325f)*sinf(v);
  float x=-12.16f+9.46f*(1-cosf(v))-.38f*(i%3);
  V p(x,-.68f+2.1f*rs(i*55+94),d*z);
  Mat m(mixf(.93f*d*(v-1.6f),atan2f(d*z,-x),smooth(1.21f,2.39f,t)),.032f,d*(.47f-.2f*t));
  float sc=i==0?.224f:.102f+rn(i+23)*.048f;
  hull(0,p,sc,m,1.44f);
  if(i%3==0||i%3==1)guns.push_back(p+m.x*sc*4.93f);
 }
 for(int j=0;j<4;j++){
  int d=j%2?1:-1;float x=t-j*.27f;
  V p=cam.local(.5f+d*(.77f-.423f*x),1.05f-x*.86f,13.24f+4*t);
  hull(0,p,.468f,Mat(d*.351f,.056f,-d*.246f),1.6f,0);
 }
 lampsOn();
 for(int i=0;i<(int)guns.size();i++){
  V s=guns[i];
  float age=t-2.2f-(i%20)*.042f-(i>=20?.062f:0.f);
  float charge=smooth(-.51f,0,age)*(1-smooth(0,.18f,age));
  if(charge>0){V p=cam.project(s);glint(p.x,p.y,S*(5+16*charge),ex*charge,1.f);}
  if(i%4==0&&age>=0&&age<.71f){
   V target=center+rndV(i+108)*2.4f;
   beam(s,mix(s,target,smooth(0,.172f,age)),0,4.04f,1-smooth(.36f,.8f,age),.79f);
  }else bolt(s,center+rndV(i+64)*2.32f,0,age,.32f,2.72f);
  if(age>.196f&&i%4==0)boom(center+rndV(i+108)*2.4f,age-.196f,.876f,i*7);
  if(i%4==1)bolt(center,s,1,fract(t*.5f+rn(i+94))*2,.476f,1.8f);
 }
 starDust(138,t,.176f,.66f,1);
}
void breach(){
 float t=T-40,u=t/3.5f;
 float shaking=.028f+.078f*bell((t-.82f)*5)+.145f*bell((t-1.5f)*5)+.25f*bell((t-2.36f)*3);
 sky(2,.014f+u*.047f,.05f-.08f*u,1.273f,.056f-.114f*u,.76f);
 float z=1+smooth(1.77f,3.66f,t)*.374f;
 cam.set(V(-9.6f-2.9f*t,5.44f-1.25f*t,-12.3f+t*.75f)*z+shake(shaking),{},1.014f-u*.186f,.164f-.341f*u,.5f,.489f);
 warmth=.54f;sunDir=norm({-.74f,.723f,-.47f});
 flotilla(1,76,188,.43f,.436f,.65f,.378f,32,85,PI,1.17f,-.04f*t,-.23f);
 flotilla(0,34,416,.58f,.66f,.47f,.328f,29,61,-.17f,1.07f,-.054f*t,.22f);
 V a(-1.53f,0,1.82f),b(-.53f,.43f,-2.91f),d(-.1f,.28f,3.57f),core(-1.2f,.14f,0);
 heat(a,t,3);heat(b,t-.8f,6);heat(d,t-1.45f,7);heat(core,t-2.3f,9);
 if(t<2.54f)hull(1,{},1.43f,Mat(PI-.17f,.05f+.052f*t,.12f-.154f*t),.82f,0);
 lampsOn();
 for(int i=0;i<19;i++){
  V p=cam.local(i%2?1.17f:-.17f,rn(i*17+53),10.1f+rs(i+76)*2);
  float age=t-1.77f*rn(i*4+61)+.19f;
  bolt(p,core+rndV(i+841)*3.56f,0,age,.242f,1.27f+rn(i*43+8)*3.52f);
 }
 if(t<2.25f)streakfield(22,t,.79f);
 distantHits(t,8,1.25f,432);
 boom(a,t,1.68f,17);
 boom(b,t-.8f,2.14f,137,true,.18f);
 boom(b+V(.8f,0,-1.3f),t-1.028f,1.41f,163);
 boom(d,t-1.45f,2.05f,94,true,.21f);
 boom(d+V(0,.48f,1.41f),t-1.59f,1.73f,92);
 boom(core,t-2.3f,6.82f,256,true,-.12f);
 if(t>2.31f){
  float a0=t-2.31f;
  V p=cam.project(core);
  wave(p.x,p.y,(.085f+.98f*a0)*W,.71f,.23f,ex*(1-smooth(.15f,.87f,a0))*.76f,1.33f);
  aura(p.x,p.y,W*.78f,V(.91,.768,.473)*(.63f*bell((a0-.09f)*7.3f)));
 }
 starDust(182,t,.114f,.93f,-1);
}
void aftermath(){
 float t=T-43.5f,u=t/2.5f;
 sky(0,-.034f+u*.047f,-.021f+.012f*u,1.23f,-.122f+.06f*u,.91f);
 cam.set({-8,2.12f,12},{},.841f,-.193f+.062f*u);
 V p=cam.local(.732f-u*.042f,.367f-u*.008f,76);
 sunDir=norm({.48f,.4f,-.78f});warmth=.81f;fillDir=norm({-1,.29f,.041f});
 V q=cam.project(p);
 wave(q.x,q.y,W*(.136f+.115f*t),.293f,-.19f,V(1,.618f,.31f)*(1-smooth(.11f,2.37f,t)),1.81f);
 aura(q.x,q.y,382*S,gold*(.21f-.066f*t));
 boom(p,.52f+t*.427f,3.45f,256);
 sun(.732f-u*.042f,.367f-u*.008f,V(1,.71f,.3f),1.0f-.29f*u);
 flotilla(0,72,484,.485f,.591f,.5f,.378f,25,95,.18f,1.28f,.115f*t,-.27f);
 for(int i=0;i<3;i++){
  float v=t-i*.39f;
  float px=-.318f+(1-expf(-max(0.f,v)*1.07f))*(i==0?.977f:i==1?1.135f:.72f);
  float py=(i==0?.67f:i==1?.413f:.971f)-px*.174f;
  float z=7.1f+max(0.f,v)*7.93f;
  V a=cam.local(px,py,z);
  hull(0,a,i==0?.69f:.43f,Mat(.14f+.282f*v,.024f,-.12f-.12f*v),1.52f,0);
 }
 lampsOn();starDust(341,t,.157f,.9f,-1);
 blackout=1-smooth(2.09f,2.5f,t);
}
void battle(){
 cookFire();
 if(T<29)charge();
 else if(T<32.5f)counter();
 else if(T<36.5f)melee();
 else if(T<40)flanks();
 else if(T<43.5f)breach();
 else aftermath();
}
