#include "opening.h"
#include "battle.h"
int main(){
 load();resizebuf(3840,2160);frame(31.2f);cookFire();
 sky(0,.138f,-.017f,1.42f,-.14f,.978f);
 cam.set({0,3.63f,15},{},.93f,-.166f);
 sunDir=norm({-.41f,.69f,-.71f});fillDir=norm({.35f,.4f,.54f});warmth=.55f;
 for(int i=0;i<24;i++){
  int a=i%2;
  V p=cam.local(.5f+rs(i*67)*.183f,(a?.377f:.74f)+rs(i*52+21)*.12f,41+rn(i+93)*54);
  hull(a,p,.093f+rn(i*27+612)*.28f,Mat(a?3.81f:.61f,a?-.28f:.21f,a?-.21f:.19f),1.21f);
 }
 hull(1,cam.local(.52f,.403f,18.83f),.544f,Mat(3.89f,-.24f,-.531f),1.23f,0);
 hull(0,cam.local(.492f,.681f,14.52f),.429f,Mat(.671f,.232f,-.336f),1.01f,0);
 lampsOn();
 for(int i=0;i<22;i++){
  int k=i%2;
  V a=cam.local(.286f+rn(i+46)*.273f,.683f+rs(i*5+25)*.147f,17);
  V b=cam.local(.494f+rs(i+6)*.156f,.367f+rn(i*16)*.14f,27);
  if(k)swap(a,b);
  bolt(a,b,k,.31f+rs(i+2)*.13f,.45f,1.29f+rn(i+14)*.93f);
 }
 boom(cam.local(.618f,.599f,18),.43f,.578f,52);
 boom(cam.local(.379f,.516f,18),.29f,.449f,113);
 sun(.456f,.535f,V(1,.68,.29),.51f);
 vector<unsigned char> v(W*H*4);output(v.data());
 ofstream("../work/art.rgba",ios::binary).write((char*)v.data(),v.size());
}
