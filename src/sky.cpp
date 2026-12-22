#include "noise.h"
const int W=3072,H=1728;
V a[W*H];
void pinpoint(float u,float v,float r,V color){
 int dim=int(1+r*5);
 for(int y=max(0,int(v)-dim);y<min(H,int(v)+dim+1);y++)for(int x=max(0,int(u)-dim);x<min(W,int(u)+dim+1);x++){
  float d=(sq(x-u)+sq(y-v))/(r*r);
  a[y*W+x]+=color*(expf(-d)+.095f*expf(-d*.08f)+.17f*expf(-sq((y-v)*2/r)-sq((x-u)*.46/r)));
 }
}
V sky(float x,float y,int k){
 float u=x*1.778f+k*54,v=y;
 float warp=fbm(u*2,v*2+53,8,.58f);
 float w2=fbm(u*3.9f+6,v*3.9f+3,8,.55f);
 float f=fbm(u*5.3f+warp*1.3f,v*5.3f+warp*1.63f,9,.612f);
 float g=fbm(u*9.9f+w2*1.35f-8,v*9.9f+f*1.4f,8,.623f);
 float m=k==1?y+.78f*x-1.04f:k==2?y-.6f*x-.24f:y+.69f*x-.77f;
 float d=m+warp*.34f+f*.09f;
 float arm=bell(d*4.0f),fine=bell((d+.03f+g*.084f)*17.3f);
 float dust=fbm(u*17+f*2,v*17+warp,7,.63f);
 float bar=arm*sat(.55f+1.4f*g+f*.3f);
 V blu=V(.095,.19,.262),rust(.43,.194,.091);
 V hue=mix(blu,rust,smooth(-.06f,.34f,(k==2?.70f:.42f)-x+w2*.43f));
 V col=V(.012,.024,.048)+V(.028,.050,.069)*(.68f+f+g*.35f);
 col+=hue*((.13f+.155f*arm+.46f*bar+.13f*abs(g))*(.65f+f*.45f)+fine*(.27f+g*.38f));
 col+=V(.066,.077,.095)*sat(fine*1.4f+dust+f*.3f)*arm;
 col*=1.f-.84f*sat(.57f+g*-1.85f+f*.33f)*sat(.14f+fine*.7f+arm*.9f);
 col+=V(.46,.47,.51)*sat(arm*1.6f)*sat(dust*1.8f+f*.7f-.27f)*(.17f+.26f*bar+.21f*fine);
 return col;
}
void planet(int k,float cx,float cy,float rad,float phase,float phi,V h,V shade,float tilt,bool earth){
 V l=norm({cosf(phi),sinf(phi),phase});
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  float x=(i-cx)/rad,y=(j-cy)/rad;
  float r=sqrtf(x*x+y*y);if(r>1.54f)continue;
  float sun=sat((x*l.x+y*l.y)/r);
  V &o=a[j*W+i];
  V atm=h*(.033f+.97f*powf(sun,2.15f));
  float z=sqrtf(max(0.f,1-r*r)),edge=r-1;
  if(r<=1){
   V p=rotz({x,y,z},tilt);float s=k*83;
   float v=p.y,u=p.x+p.z*.31f;
   float wind=fbm(6*u+s,9*v+18,8,.54f);
   float vortex=fbm(u*7+wind,v*17,8,.59f);
   float high=fbm(u*45,v*58+wind*6,6,.62f);
   float water=fbm(u*3+s+wind*.26f,v*4+54,8,.59f);
   V base;
   if(!earth){
    float lat=v+.059f*wind+.042f*vortex;
    float bands=fbm(u*.9f+53,lat*42,7,.61f);
    float band2=fbm(u*14+26,lat*153,5,.58f);
    float den=sat(.54f+bands*.61f+vortex*.21f+band2*.32f+high*.14f);
    base=mix(shade,h,den)*(.65f+.4f*den);
    base+=V(1,.85,.72)*sat(.3f+bands+.44f*high+.17f*band2)*.33f;
   }else{
    float land=smooth(-.03f,.015f,water+.1f*high);
    base=mix(V(.022,.086,.144),V(.17,.193,.21)*(.8f+high),land);
    float cl=fbm(u*11+vortex*2+34,v*13+wind*3,7,.63f)+vortex*.5f+high*.31f;
    base+=V(.72,.78,.83)*sat((cl+.08f)*2)*(.64f+high*.25f);
   }
   float diff=dot(l,{x,y,z});
   float g=powf(sat(diff),.64f);
   float alpha=smooth(-.32f,.04f,diff);
   V night=V(.012,.018,.034)+base*.046f+V(.021,.042,.067)*sq(r)*.6f;
   V day=base*(.105f+1.08f*g)+atm*(.19f*sq(r)+.19f*powf(r,15));
   o=mix(o,mix(night,day,alpha),sat((1-r)*rad+.5f));
   o+=atm*(.41f*expf(edge*64)+.88f*expf(edge*378)+.10f*expf(edge*11));
  }else o+=atm*(.30f*expf(-edge*46)+.92f*expf(-edge*214)+.058f*expf(-edge*12));
  o+=white*(.59f*bell(edge*715.f)*sq(sun));
 }
}
int main(int argc,char**argv){
 setNoise();int k=atoi(argv[1]);for(int j=0;j<H;j++)for(int i=0;i<W;i++)a[j*W+i]=sky((float)i/W,(float)j/H,k);
 for(int i=0;i<68000;i++){
  int id=i*4+k*471;float u=rn(id)*W,v=rn(id+1)*H,t=rn(id+2);
  float m=k==1?v/H+.78f*u/W-1.04f:k==2?v/H-.6f*u/W-.24f:v/H+.69f*u/W-.77f;
  float sh=(i<12500?1:.67f*bell(m*5));
  if(sh<.01f)continue;
  float edge=sq(sq(sq(t)));
  V hue=mix(V(.59,.75,1),V(1,.86,.67),rn(id+3));
  pinpoint(u,v,.53f+edge*edge*.55f+(i%167==0?.82f:0),hue*(sh*(.076f+.41f*edge+(i%167==0?.54f:0))));
 }
 if(k==0){
  planet(0,2415,1330,866,-.78f,-2.36f,V(.46,.741,1),V(.079,.176,.268),-.27f,true);
 }else if(k==1){
  planet(1,1121,3664,2590,-.87f,-1.87f,V(.42,.71,.989),V(.149,.24,.344),.151f,true);
 }else if(k==2){
  planet(2,677,1050,657,-.96f,-.68f,V(.99,.635,.341),V(.18,.095,.068),.31f,false);
  planet(3,1670,608,88,-.64f,-1.02f,V(.64,.59,.53),V(.24,.22,.21),-.28f,false);
 }
 FILE *file=fopen(("../work/sky"+to_string(k)+".raw").c_str(),"wb");
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  V p=a[j*W+i]*241.f+white*(.75f+rs(i+j*W)*1.1f);
  for(float c:{p.x,p.y,p.z})fputc(clamp(int(c),0,255),file);
 }fclose(file);
}
