#pragma once
// Corona: mirrored scimitar ribs surrounding a suspended miniature star.
void buildAlien(Model&m,int lod){
 int deep=0x302c36,dark=0x514650,cu=0xb47747,br=0xe8b771,br2=0xffdb92,orange=0xff620c;
 int L=lod==0?52:lod==1?18:7;
 for(int side:{1,-1})for(int j=0;j<(lod==2?2:4);j++){
  auto at=[&](float t,float d,float h)->V{
    float k=sin(t*PI),s=sinf(t*PI*.87f);
    float x,z,y,w,depth;
    if(j==0){
     x=5.15f-9.9f*t;z=.59f+.89f*k+2.51f*t*t+.41f*s;
     y=.18f+1.12f*t*t-.79f*k;w=.025f+1.34f*powf(max(0.f,k),.84f);depth=w*.55f;
    }else if(j==1){
     x=3.72f-7.9f*t;z=.32f+1.43f*s-.57f*t*t;
     y=-.10f+.85f*k-.78f*t*t;w=.022f+.65f*k;depth=w*.81f;
    }else if(j==2){
     x=3.15f-6.97f*t;z=.52f+1.18f*s+.86f*t*t;
     y=-.04f-1.17f*k-.68f*t*t;w=.024f+.44f*k;depth=w*.73f;
    }else{
     x=1.5f-5.75f*t;z=2.85f+.71f*s+.91f*t*t;
     y=-.42f+.42f*k+.97f*t*t;w=.012f+.34f*k;depth=w*.65f;
    }
    return {x,y+depth*h+(.18f-.57f*t)*d*w,side*(z+w*d)};
  };
  vector<pair<float,float>> pts={{-.53f,0},{-.29f,.36f},{.05f,.55f},{.53f,.05f},{.39f,-.26f},{0,-.53f},{-.45f,-.24f}};
  if(lod==2)pts={{-.53f,0},{0,.52f},{.56f,0},{.05f,-.5f}};
  int n=pts.size();
  for(int i=0;i<L;i++)for(int f=0;f<n;f++){
   auto p=pts[f],q=pts[(f+1)%n];
   auto shape=[&](float u,float v,float r){return at((i+u)/L,mixf(p.first,q.first,v)*r,mixf(p.second,q.second,v)*r);};
   auto panel=[&](float u,float v,float l,float r,float h,int c,float e=0){m.quad(shape(u,l,h),shape(v,l,h),shape(v,r,h),shape(u,r,h),c,e);};
   int col=(f==0||f==3)?cu:(f==1||f==5)?deep:(j==0?0x8c7060:0x83746b);
   panel(0,1,0,1,1,col);
   if(lod==2)continue;
   if(f==0||f==1||f==3||f==5){
    panel(0,1,.02f,.19f,1.02f,orange,(f==1?2.8f:1.06f));
    panel(0,1,.22f,.29f,1.012f,br2);
   }
   if(lod!=0)continue;
   if(f==2||f==4||f==6){
    for(int r=0;r<3;r++){
     int c=rn(i/3+r*91+f*713)<.26?br:(r==1?deep:dark);
     float b=.32f*r;
     panel(.025f,.965f,b+.025f,b+.307f,1.025f,c);
     panel(.04f,.91f,b+.033f,b+.043f,1.033f,br2);
     if(i%9==2)panel(.26f,.61f,b+.061f,b+.26f,1.042f,orange,1.72f);
    }
   }else{
    if(i%6!=0)panel(.05f,.92f,.34f,.97f,1.033f,i%4?cu:br);
    panel(.9f,.94f,.32f,1,1.05f,br2);
   }
  }
  if(j<2){
   V p=at(.89f,0,0);
   m.jet(p,j==0?.15f:.21f,0xff7b23);
   m.light(at(.21f,-.47f,.12f),.092f,0xff9317);
  }
 }
 // Coaxial core and concentric shell apertures
 int N=lod==0?70:lod==1?26:9;
 for(int l=0;l<(lod==2?1:lod==1?2:5);l++)for(int i=0;i<N;i++){
  float r=.88f+l*.173f,a=i*2*PI/N,b=(i+1)*2*PI/N;
  float x=l==0?.67f:.28f-l*.44f;
  auto v=[&](float h,float t,float g){return V(x+g,(r+h)*cosf(t),(r+h)*sinf(t));};
  m.quad(v(.135f,a,0),v(.135f,b,0),v(.135f,b,-.39f),v(.135f,a,-.39f),i%4==0?cu:deep);
  m.quad(v(.135f,a,0),v(.135f,b,0),v(-.04f,b,0),v(-.04f,a,0),br);
  if(lod!=2){
   m.quad(v(-.04f,a,0),v(-.04f,b,0),v(-.04f,b,-.4f),v(-.04f,a,-.4f),orange,l==0?2.1f:.8f);
   m.quad(v(.142f,a,-.08f),v(.142f,b,-.08f),v(.142f,b,-.12f),v(.142f,a,-.12f),orange,2.7f);
   if(lod==0&&i%3)m.quad(v(.19f,a,-.07f),v(.19f,b,-.07f),v(.19f,b,-.31f),v(.19f,a,-.31f),br2);
  }
 }
 for(int i=0;i<N;i++)for(int j=0;j<N/2;j++){
  auto v=[&](int l,int k){float a=2*PI*l/N,b=PI*k/(N/2);return V(1.17f*cosf(b)+.28f,.79f*sinf(b)*sinf(a),.79f*sinf(b)*cosf(a));};
  m.quad(v(i,j),v(i+1,j),v(i+1,j+1),v(i,j+1),0xff7d0a,3.2f+rs(i*9+j)*.6f);
 }
 m.light({1.5f,0,0},.65f,0xff7612);
 m.jet({-1.67f,0,0},.62f,0xff7a17);
}
