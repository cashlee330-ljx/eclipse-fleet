#include "opening.h"
#if __has_include("battle.h")
#include "battle.h"
#else
void battle(){}
#endif
extern "C" {
 void beginmovie(int w,int h){load();resizebuf(w,h);}
 void rendermovie(float t,unsigned char *rgba){
  frame(t);
  if(T<25)opening();else battle();
  output(rgba);
 }
}
