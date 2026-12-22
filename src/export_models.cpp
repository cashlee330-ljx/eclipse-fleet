// Used by export_models.py. Each source triangle is serialized as 13 floats.
#include "types.h"
#include "human.h"
#include "alien.h"
int main(int argc,char **argv){
    if(argc!=2)return 1;
    Model m;
    if(string(argv[1])=="human")buildHuman(m,0);
    else if(string(argv[1])=="alien")buildAlien(m,0);
    else return 2;
    for(const auto &t:m.tris){
        const float record[]={t.a.x,t.a.y,t.a.z,t.b.x,t.b.y,t.b.z,t.c.x,t.c.y,t.c.z,
                              t.col.x,t.col.y,t.col.z,t.e};
        if(fwrite(record,sizeof(record),1,stdout)!=1)return 3;
    }
    return ferror(stdout)!=0;
}
