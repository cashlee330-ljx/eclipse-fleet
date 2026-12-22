#pragma once
#include <bits/stdc++.h>
using namespace std;
const float PI=3.14159265358979f;
float sq(float a){return a*a;}
float sat(float a){return max(0.f,min(a,1.f));}
float ramp(float a,float b,float t){return sat((t-a)/(b-a));}
float smooth(float a,float b,float t){float u=ramp(a,b,t);return u*u*(3-2*u);}
float bell(float a){return expf(-a*a);}
float mixf(float a,float b,float t){return a+(b-a)*t;}
float fract(float x){return x-floorf(x);}
unsigned hash32(unsigned n){n^=n>>16;n*=0x7feb352d;n^=n>>15;n*=0x846ca68b;n^=n>>16;return n;}
float rn(int i){return (hash32(i)&0xffffff)*(1.f/16777216);}
float rs(int i){return rn(i)*2-1;}
struct V{
 float x,y,z;
 V(float a=0,float b=0,float c=0):x(a),y(b),z(c){}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(float b)const{return {x*b,y*b,z*b};}
 V operator/(float b)const{return *this*(1.f/b);}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V& operator+=(V b){return *this=*this+b;}
 V& operator*=(float b){return *this=*this*b;}
};
V operator*(float a,V b){return b*a;}
const V white(1,1,1),blue(.09,.56,1),gold(1,.32,.041),ex(.37,.88,1);
V color(int n){return V(n>>16&255,n>>8&255,n&255)/255.f;}
V mix(V a,V b,float t){return a+(b-a)*t;}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float len(V a){return sqrtf(dot(a,a));}
V norm(V a){return a/max(len(a),.000001f);}
V rotx(V v,float a){float c=cosf(a),s=sinf(a);return {v.x,c*v.y-s*v.z,c*v.z+s*v.y};}
V roty(V v,float a){float c=cosf(a),s=sinf(a);return {c*v.x+s*v.z,v.y,c*v.z-s*v.x};}
V rotz(V v,float a){float c=cosf(a),s=sinf(a);return {c*v.x-s*v.y,c*v.y+s*v.x,v.z};}
struct Mat{
 V x,y,z;
 V operator*(V b)const{return x*b.x+y*b.y+z*b.z;}
 V inv(V b)const{return {dot(b,x),dot(b,y),dot(b,z)};}
 Mat(float yaw=0,float pitch=0,float bank=0){
  auto a=[&](V p){return roty(rotz(rotx(p,bank),pitch),yaw);};
  x=a(V(1,0,0));y=a(V(0,1,0));z=a(V(0,0,1));
 }
};
V rndV(int id){return {rs(id*53+5),rs(id*31+7),rs(id*73+16)};}
struct Tri{V a,b,c,n,col;float e,ao;};
struct Beacon{V p;float r;V col;};
struct Model{
 vector<Tri> tris;vector<Beacon> jets,lights;
 void tri(V a,V b,V c,int col,float e=0){V n=cross(b-a,c-a);if(dot(n,n)<1e-17f)return;tris.push_back({a,b,c,norm(n),color(col),e,1});}
 void quad(V a,V b,V c,V d,int col,float e=0){tri(a,b,c,col,e);tri(a,c,d,col,e);}
 void box(V c,V size,int col,float e=0){
  V p[8];for(int i=0;i<8;i++)p[i]=c+V(i&1?.5:-.5,i&2?.5:-.5,i&4?.5:-.5)*size;
  for(int j=0;j<3;j++)for(int i:{0,1<<j}){int a=1<<((j+1)%3),b=1<<((j+2)%3);quad(p[i],p[i+a],p[i+a+b],p[i+b],col,e);}
 }
 void light(V p,float r,int c){lights.push_back({p,r,color(c)});}
 void jet(V p,float r,int c){jets.push_back({p,r,color(c)});}
};
