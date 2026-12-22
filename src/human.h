#pragma once
#include <cmath>

// Cormorant class. All stations are measured on the main keel, bow in +X.
// High LOD adds a second skin of independent panels above the load-bearing frame.
namespace cormorant {
constexpr int hull=0xb6c4cc, frost=0xd8e0e2, grey=0x8596a4, iron=0x576575,
              gun=0x354356, carbon=0x202d3a, voids=0x101820, red=0xb13f26,
              copper=0xe96c36, glow=0x67ceff, blue=0x248bff, white=0xbfefff;
constexpr float cycle=6.28318530718f;
struct Station { float x,y,z,h,w; };
struct Yard {
    Model &m;
    int lod;
    bool elaborate=true;
    unsigned int seed=156102;
    float rnd(){seed=1664525u*seed+1013904223u;return (seed>>8)*(1.f/16777216.f);}
    int paint(){float r=rnd();return r<.23f?grey:r<.74f?hull:frost;}
    void B(float x,float y,float z,float dx,float dy,float dz,int c,float e=0){
        m.box(V(x,y,z),V(dx,dy,dz),c,e);
    }
    // Faceted cross sections. Plane centres drift in y and z to sweep each chine.
    V point(Station s,int i,float t){
        const float ys[8]={1,1,t,-t,-1,-1,-t,t}, zs[8]={-t,t,1,1,t,-t,-1,-1};
        return V(s.x,s.y+ys[i&7]*s.h,s.z+zs[i&7]*s.w);
    }
    void plate(Station a,Station b,int c,float t=.59f,bool caps=true,int side=-1){
        if(lod==0 && elaborate && b.x-a.x>.44f && a.w>.172f && a.h>.116f && c!=red && c!=gun) skin(a,b,t,c,side);
        V p=point(a,0,t),q=point(b,0,t);
        for(int j=0;j<8;j++){
            V u=point(a,j+1,t),v=point(b,j+1,t);
            m.quad(p,q,v,u,side>=0 && (j==2 || j==6)?side:c);
            if(caps && j>=1 && j<7){
                m.tri(point(a,0,t),p,u,c);
                m.tri(point(b,0,t),v,q,c);
            }
            p=u;q=v;
        }
    }
    void block(float x0,float x1,float y,float z,float h,float w,int c,float t=.6f){
        plate({x0,y,z,h,w},{x1,y,z,h,w},c,t);
    }
    // A low-sided tube is used both for barrels and for load-bearing trusses.
    void rod(V a,V b,float r,float s,int c,int n=6,bool caps=true,float e=0){
        V dir=norm(b-a),u=norm(cross(dir,std::abs(dir.y)>.91f?V(0,0,1):V(0,1,0))),v=cross(u,dir);
        V p=u;
        for(int j=1;j<=n;j++){
            V q=u*std::cos(cycle*j/n)+v*std::sin(cycle*j/n);
            m.quad(a+p*r,b+p*s,b+q*s,a+q*r,c,e);
            if(caps){m.tri(a,a+p*r,a+q*r,c,e);m.tri(b,b+q*s,b+p*s,c,e);}
            p=q;
        }
    }
    void disk(V o,float r,int c,int n,float e=0){
        V p=o+V(0,r,0);
        for(int j=1;j<=n;j++){
            V q=o+V(0,r*std::cos(cycle*j/n),r*std::sin(cycle*j/n));
            m.tri(o,p,q,c,e);p=q;
        }
    }
    void strip(float x,float y,float z,float dx,float dy,int c,float e){
        m.quad(V(x,y,z),V(x+dx,y,z),V(x+dx,y+dy,z),V(x,y+dy,z),c,e);
    }
    void engine(float x,float y,float z,float r,bool small=false){
        V o(x,y,z);
        m.jet(o,r*.79f,glow);
        if(lod==2){
            disk(o,r*.87f,white,8,2.7f);
            return;
        }
        auto pos=[&](float a){return o+V(a*r,0,0);};
        int n=lod?8:small?12:20;
        auto tube=[&](float a,float b,float r1,float r2,int col,float e=0){
            rod(pos(a),pos(b),r*r1,r*r2,col,n,false,e);
        };
        tube(.08f,1.8f,1.04f,1.28f,gun);
        tube(-.08f,.22f,1.10f,1.01f,grey);
        tube(-.081f,-.079f,1.10f,.87f,iron);
        tube(-.079f,.27f,.87f,.73f,blue,1.5f);
        disk(pos(.265f),r*.741f,white,n,3.5f);
        if(lod) return;
        tube(.37f,.46f,1.116f,1.13f,blue,1.85f);
        tube(.47f,.73f,1.143f,1.19f,iron);
        tube(.74f,.84f,1.145f,1.175f,voids);
        tube(1.f,1.4f,1.23f,1.38f,grey);
        tube(-.088f,-.082f,.96f,.925f,glow,2.0f);
        tube(.12f,.135f,.79f,.785f,white,3.5f);
        for(int j=0;j<n;j++){
            float a=cycle*j/n;
            V d(0,std::cos(a),std::sin(a)),t(0,-d.z,d.y);
            V p=pos(.55f)+d*(r*1.19f),q=pos(1.51f)+d*(r*1.39f);
            rod(p,q,.068f*r,.078f*r,j%4==1?grey:iron,4,false);
            V back=pos(-.092f)+d*(r*1.032f),front=pos(.29f)+d*(r*1.056f);
            m.quad(back-t*(r*.078f),back+t*(r*.078f),front+t*(r*.068f),front-t*(r*.068f),gun);
        }
    }
    // Twin long-barrel coil guns in recessed, rotatable white mantlets.
    void turret(float x,float y,float z,float size,float yaw,float tilt,int count=2){
        float s=size;
        V p(x,y,z),up(0,1,0),f(std::cos(yaw),0,std::sin(yaw)),side(-f.z,0,f.x);
        V d=norm(f+up*tilt);
        if(lod){
            B(x,y+.045f*s,z,.26f*s,.11f*s,.2f*s,hull);
            rod(p+up*(.067f*s),p+(d*.47f+up*.067f)*s,.03f*s,.018f*s,iron,4,false);return;
        }
        rod(p-up*.008f,p+up*(s*.045f),s*.163f,s*.147f,carbon,10);
        rod(p+up*(s*.04f),p+up*(s*.064f),s*.145f,s*.138f,grey,10);
        block(x-.149f*s,x+.093f*s,y+.109f*s,z,.059f*s,.117f*s,hull,.49f);
        B(x-.08f*s,y+.17f*s,z,.065f*s,.015f*s,.115f*s,gun);
        for(int k=0;k<count;k++){
            float off=(k-.5f*(count-1))*.088f;
            V b=p+(up*.111f+side*off)*s;
            rod(b,b+d*(.224f*s),.040f*s,.031f*s,grey,6);
            rod(b+d*(.204f*s),b+d*(.55f*s),.024f*s,.014f*s,gun,6);
            rod(b+d*(.493f*s),b+d*(.561f*s),.023f*s,.021f*s,hull,5);
        }
    }
    void basic(){
        elaborate=false;
        // Deep monocoque spine, split wedge-tipped bow.
        plate({-4.24f,0,0,.59f,.84f},{-2.f,-.045f,0,.665f,1.02f},iron);
        plate({-2.f,-.045f,0,.665f,1.02f},{1.4f,0,0,.489f,.79f},gun);
        plate({1.4f,0,0,.489f,.79f},{4.6f,.09f,0,.196f,.255f},iron);
        for(int i=-1;i<=1;i+=2){
            float s=i;
            plate({-4.52f,0,1.245f*s,.43f,.43f},{-1.42f,.024f,1.28f*s,.47f,.55f},grey);
            plate({-1.42f,.024f,1.28f*s,.47f,.55f},{1.74f,-.065f,.91f*s,.235f,.23f},iron);
            plate({.85f,-.026f,.72f*s,.32f,.38f},{4.91f,.063f,.359f*s,.156f,.159f},hull);
            if(lod==2){
                strip(-3.4f,-.036f,1.83f*s,1.52f,.058f,glow,1.7f);
                engine(-4.55f,0,1.245f*s,.39f);
            }else{
                engine(-4.937f,0,1.245f*s,.369f);
                engine(-4.789f,-.411f,.595f*s,.203f,true);
            }
        }
        if(lod==2){
            B(-1.41f,.615f,0,1.47f,.45f,.703f,hull);
            engine(-4.27f,0,0,.533f);
        }else engine(-4.951f,.065f,0,.518f);
    }
    void frame(){
        elaborate=true;
        // Armoured bands over the dorsal machinery spaces. Forward steps descend to
        // a recessed blue launch channel which runs between the two bow prongs.
        plate({-4.17f,.38f,0,.296f,.733f},{-3.25f,.429f,0,.31f,.784f},grey);
        plate({-3.199f,.435f,0,.314f,.796f},{-2.35f,.423f,0,.271f,.766f},hull);
        plate({-2.276f,.398f,0,.275f,.743f},{-.71f,.33f,0,.30f,.671f},iron);
        plate({-.665f,.317f,0,.313f,.697f},{.65f,.303f,0,.284f,.585f},hull);
        plate({.714f,.274f,0,.286f,.567f},{1.886f,.229f,0,.245f,.461f},grey);
        plate({1.928f,.223f,0,.25f,.46f},{3.117f,.20f,0,.158f,.272f},hull);
        plate({3.173f,.192f,0,.159f,.259f},{3.797f,.171f,0,.119f,.177f},iron);
        plate({-3.87f,-.407f,0,.348f,.706f},{-.65f,-.461f,0,.31f,.683f},grey);
        plate({-.589f,-.452f,0,.297f,.675f},{2.753f,-.169f,0,.184f,.391f},grey);
        B(4.185f,.138f,0,1.43f,.188f,.265f,carbon);
        B(4.308f,.237f,0,1.12f,.017f,.083f,glow,2.f);
        B(4.907f,.146f,0,.02f,.069f,.197f,white,2.5f);
        for(int i=-1;i<=1;i+=2){
            float s=i;
            // Outer reactor pods float on structural crossmembers.
            plate({-4.47f,.066f,1.245f*s,.432f,.445f},{-3.51f,.085f,1.261f*s,.462f,.496f},hull,.59f,true,iron);
            plate({-3.463f,.084f,1.261f*s,.46f,.501f},{-2.689f,.074f,1.27f*s,.474f,.536f},grey,.62f,true,gun);
            plate({-2.65f,.078f,1.27f*s,.474f,.536f},{-2.348f,.076f,1.279f*s,.474f,.549f},red,.62f,true,gun);
            plate({-2.308f,.075f,1.28f*s,.475f,.551f},{-1.445f,.073f,1.28f*s,.458f,.58f},hull,.62f,true,gun);
            plate({-1.39f,.075f,1.28f*s,.453f,.577f},{-.395f,.028f,1.19f*s,.381f,.479f},hull,.62f,true,gun);
            plate({-.354f,.028f,1.19f*s,.375f,.47f},{.578f,.011f,1.093f*s,.287f,.347f},grey,.62f,true,gun);
            plate({.649f,.007f,1.089f*s,.277f,.335f},{1.827f,-.026f,.957f*s,.209f,.218f},hull,.62f,true,gun);
            plate({1.915f,.007f,.857f*s,.282f,.272f},{3.09f,.034f,.677f*s,.241f,.236f},grey,.56f,true,iron);
            plate({3.156f,.038f,.666f*s,.235f,.222f},{4.15f,.063f,.484f*s,.2f,.197f},hull,.56f,true,gun);
            plate({4.175f,.063f,.48f*s,.197f,.197f},{4.358f,.063f,.455f*s,.19f,.196f},red,.56f,true,iron);
            plate({4.379f,.062f,.449f*s,.189f,.194f},{4.955f,.063f,.352f*s,.168f,.173f},frost,.56f,true,iron);
            // Hangar gorge and side lights
            B(-2.048f,.026f,1.867f*s,1.035f,.217f,.106f,carbon);
            strip(-2.46f,.079f,1.923f*s,.87f,.029f,glow,1.9f);
            strip(-2.4f,-.043f,1.923f*s,.715f,.018f,blue,1.3f);
            B(-1.964f,.163f,1.864f*s,1.181f,.063f,.15f,hull);
            B(-1.964f,-.119f,1.864f*s,1.181f,.048f,.157f,grey);
            m.light(V(-1.61f,.093f,1.94f*s),.042f,glow);
            m.light(V(4.897f,.097f,.546f*s),.032f,glow);
            // Waist trusses with shielded conduits
            for(int k=0;k<3;k++){
                float x=-3.611f+k*1.43f;
                B(x,.103f,.842f*s,.273f,.749f,.534f,iron);
            }
            turret(-3.079f,.751f,.253f*s,.86f,s*.23f,.13f);
            turret(-1.77f,.532f,1.238f*s,1.06f,s*.17f,.13f);
            turret(.196f,.348f,1.117f*s,.94f,s*.127f,.091f);
            turret(2.283f,.292f,.803f*s,.748f,s*.067f,.13f);
        }
        // Island, bridge, layered dark glass and armoured sensor canopy.
        plate({-2.253f,.611f,0,.195f,.521f},{-.53f,.461f,0,.225f,.413f},hull);
        plate({-2.066f,.79f,0,.147f,.378f},{-.955f,.704f,0,.104f,.31f},grey);
        plate({-2.083f,.907f,0,.052f,.407f},{-1.033f,.862f,0,.054f,.359f},carbon);
        plate({-2.127f,.978f,0,.048f,.414f},{-1.011f,.924f,0,.043f,.38f},frost);
        for(int i=-1;i<=1;i+=2){
            float s=i;
            m.quad(V(-1.988f,.903f,.410f*s),V(-1.107f,.864f,.369f*s),V(-1.107f,.883f,.369f*s),V(-1.988f,.922f,.410f*s),glow,1.65f);
        }
        turret(-.309f,.622f,0,1.277f,0,.074f);
        turret(1.099f,.534f,0,1.094f,0,.111f);
        turret(2.295f,.437f,0,.943f,0,.094f);
    }
    // Panels are interpolated on the actual trapezoids. Offset surfaces sit
    // above the structural skin, with a dark cut line below their edges.
    void skin(Station a,Station b,float t,int col,int edge){
        float L=b.x-a.x;
        for(int j=0;j<8;j++){
            // Skip surfaces buried against the central keel.
            if(a.z>0 && j==6) continue;
            if(a.z<0 && j==2) continue;
            if(a.y>.18f && std::abs(a.z)<.02f && j==4)continue;
            if(a.y<-.18f && std::abs(a.z)<.02f && j==0)continue;
            bool wall=j==2||j==6,deck=j==0||j==4;
            V A=point(a,j,t),B=point(b,j,t),C=point(a,j+1,t),D=point(b,j+1,t);
            float w=(len(A-C)+len(B-D))*.5f;
            if(w<.085f) continue;
            V n=norm(cross(B-A,C-A));
            V center=V(a.x,a.y,a.z);
            if(dot(n,A-center)<0)n=-n;
            auto p=[&](float u,float v,float d){
                return (A*(1-u)+B*u)*(1-v)+(C*(1-u)+D*u)*v+n*d;
            };
            auto sticker=[&](float x,float y,float x1,float y1,float h,int c,float e=0.f){
                m.quad(p(x,y,h),p(x1,y,h),p(x1,y1,h),p(x,y1,h),c,e);
            };
            auto patch=[&](float x,float y,float x1,float y1,float h,int c){
                V P=p(x,y,h),Q=p(x1,y,h),R=p(x1,y1,h),S=p(x,y1,h),off=n*(h+.018f);
                m.quad(P,Q,R,S,c);
                m.quad(P,Q,Q-off,P-off,gun);m.quad(R,S,S-off,R-off,gun);
                m.quad(P,S,S-off,P-off,iron);m.quad(Q,R,R-off,Q-off,gun);
            };
            int rows=w>.65f?3:w>.39f?2:1;
            if(wall) rows=2;
            if(j>2&&j<6) rows=1;
            for(int row=0;row<rows;row++){
                int count=std::max(1,int(L*(j>2&&j<6?1.8f:2.8f)+rnd()+.43f));
                float y=(row+.034f)/rows,y1=(row+.966f)/rows;
                int base=wall&&edge>=0?edge:col;
                for(int k=0;k<count;k++){
                    float x=(k+.027f)/count,x1=(k+.973f)/count;
                    float h=.009f+.021f*rnd();
                    int c=base;
                    if(rnd()<.33f) c=(base==iron||base==gun)?(rnd()>.54f?gun:iron):paint();
                    if(wall) c=(rnd()<.72f)?gun:grey;
                    float dx=x1-x,dy=y1-y;
                    patch(x,y,x1,y1,h,c);
                    float choose=rnd();
                    if(wall){
                        sticker(x+.07f*dx,y+.19f*dy,x1-.06f*dx,y+.53f*dy,h+.003f,voids);
                        for(int u=0;u<6;u++){
                            if(rnd()<.36f)continue;
                            float start=x+dx*(.1f+.136f*u);
                            sticker(start,y+.27f*dy,start+.084f*dx,y+.4f*dy,h+.005f,rnd()<.16f?0xffcc88:glow,1.15f);
                        }
                        if(choose<.64f){
                            patch(x+.03f*dx,y+.63f*dy,x1-.14f*dx,y+.85f*dy,h+.022f,rnd()<.5f?grey:iron);
                        }
                    } else if(choose<.235f&&w>.14f){
                        sticker(x+.19f*dx,y+.21f*dy,x+.81f*dx,y+.81f*dy,h+.002f,carbon);
                        for(int l=0;l<6;l++){
                            float u=x+(.22f+l*.095f)*dx;
                            sticker(u,y+.275f*dy,u+.047f*dx,y+.745f*dy,h+.005f,iron);
                        }
                    } else if(choose<.32f){
                        sticker(x+.105f*dx,y+.071f*dy,x+.163f*dx,y+.55f*dy,h+.003f,red);
                        sticker(x+.181f*dx,y+.071f*dy,x+.208f*dx,y+.34f*dy,h+.003f,copper);
                    } else if(choose<.566f){
                        patch(x+.081f*dx,y+.15f*dy,x+.639f*dx,y+.89f*dy,h+.016f,base==iron?gun:paint());
                    } else{
                        sticker(x+.093f*dx,y+.083f*dy,x+.6f*dx,y+.131f*dy,h+.003f,iron);
                    }
                }
            }
        }
    }
    void machinery(){
        // Mast, phase arrays and bridge modules
        for(int i=0;i<5;i++){
            B(-1.391f+.059f*i,1.004f-.003f*i,0,.039f,.028f,.28f,iron);
        }
        block(-1.937f,-1.498f,1.037f,0,.072f,.192f,grey);
        block(-1.827f,-1.657f,1.10f,0,.061f,.128f,iron);
        rod(V(-1.78f,1.102f,0),V(-1.907f,1.367f,0),.042f,.012f,frost,5);
        B(-1.887f,1.302f,0,.052f,.049f,.403f,grey);
        B(-1.901f,1.365f,0,.026f,.023f,.026f,white,2.1f);
        m.light(V(-1.901f,1.365f,0),.026f,glow);
        for(int j=0;j<8;j++){
            float x=-2.007f+j*.119f;
            B(x,.907f-(x+2)*.045f,0,.023f,.086f,.829f-(x+2)*.085f,gun);
        }
        for(int side=-1;side<=1;side+=2){
            float s=side;
            // Forward paired mass driver muzzles and cooling vanes.
            V muzzle(4.955f,.061f,.354f*s);
            rod(muzzle,muzzle+V(.052f,0,0),.133f,.116f,gun,8);
            disk(muzzle+V(.054f,0,0),.096f,voids,8);
            disk(muzzle+V(.056f,0,0),.058f,blue,8,1.17f);
            disk(muzzle+V(.058f,0,0),.033f,white,8,1.75f);
            // Long splitter over the exposed spar. Ribs span the service bay.
            V p(-.79f,.573f,.632f*s),q(1.86f,.395f,.495f*s),r(3.31f,.305f,.335f*s);
            rod(p,q,.033f,.029f,iron,5);rod(q,r,.029f,.022f,gun,5);
            for(int k=0;k<18;k++){
                float t=k/18.f;
                V a=p*(1-t)+q*t;
                V b=a+V(.075f,-.109f,.198f*s);
                rod(a,b,.026f,.033f,k%4==3?grey:gun,4,false);
                if(k%4==1)B(b.x,b.y+.015f,b.z,.051f,.047f,.062f,glow,1.19f);
            }
            for(int k=0;k<10;k++){
                float t=k/10.f;
                V a=q*(1-t)+r*t;
                rod(a,a+V(.057f,-.104f,.122f*s),.015f,.025f,grey,4,false);
            }
            // Bridge weather panels and comms blisters.
            B(-1.619f,.997f,.244f*s,.716f,.045f,.172f,grey);
            B(-1.731f,1.027f,.244f*s,.399f,.029f,.134f,hull);
            for(int i=0;i<4;i++){
                B(-1.488f+.056f*i,1.028f,.244f*s,.026f,.018f,.101f,iron);
            }
            // Parallel primary ordnance accelerators on both forward tines
            rod(V(2.596f,.212f,.425f*s),V(4.887f,.216f,.217f*s),.081f,.044f,gun,8);
            rod(V(2.658f,.236f,.429f*s),V(4.873f,.241f,.219f*s),.047f,.031f,iron,6);
            for(int i=0;i<7;i++){
                float x=3.117f+i*.222f;
                B(x,.259f,(.391f-(x-3.f)*.098f)*s,.083f,.058f,.14f,grey);
            }
            for(int i=0;i<3;i++){
                float x=-2.062f+.091f*i;
                rod(V(x,.991f,.208f*s),V(x-.038f,1.163f+.038f*i,.224f*s),.016f,.006f,grey,4);
            }
            // Recessed truss bay between the reaction modules and centre hull
            for(int k=0;k<13;k++){
                float x=-4.038f+k*.299f;
                float y=(x< -2.1f?.538f:.537f-.078f*(x+2.1f));
                float z=(x< -2.1f?.759f:.759f-.066f*(x+2.1f));
                rod(V(x,y-.082f,z*s),V(x+.125f,y+.04f,(z+.195f)*s),.027f,.023f,grey,4,false);
                rod(V(x+.125f,y+.04f,(z+.195f)*s),V(x+.282f,y-.082f,z*s),.023f,.027f,iron,4,false);
                B(x,y-.019f,z*s,.073f,.109f,.191f,k%4==2?red:gun);
            }
            rod(V(-4.332f,.491f,.797f*s),V(-2.113f,.542f,.803f*s),.041f,.043f,gun,6);
            rod(V(-2.113f,.542f,.803f*s),V(-.288f,.433f,.666f*s),.043f,.038f,iron,6);
            // Wing armour chine with separated upper/lower layers and a string of point defence guns.
            for(int k=0;k<4;k++){
                float x=-4.117f+k*.377f;
                float z=1.716f+(x+4.12f)*.067f;
                B(x,.143f,z*s,.317f,.126f,.117f,k==3?red:hull);
                B(x,-.198f,z*s,.295f,.083f,.118f,grey);
                for(int j=0;j<4;j++){
                    B(x-.105f+j*.073f,.014f,(z+.042f)*s,.033f,.084f,.035f,iron);
                }
            }
            for(int k=0;k<5;k++){
                float x=-1.004f+k*.509f;
                float z=1.777f-(x+1.004f)*.237f;
                B(x,-.049f,z*s,.28f,.104f,.143f,carbon);
                B(x,.014f,z*s,.295f,.033f,.162f,k==0?red:grey);
                strip(x-.101f,-.055f,(z+.074f)*s,.114f,.017f,glow,1.61f);
                turret(x,.032f,z*s,.522f,s*.79f,.175f,1);
            }
            // Aft heat exchangers and rotor safety bars
            for(int j=0;j<2;j++){
                float z=(1.167f+j*.206f)*s;
                B(-3.912f,.543f,z,.777f,.043f,.175f,carbon);
                for(int k=0;k<10;k++){
                    B(-4.232f+.073f*k,.578f,z,.038f,.054f,.15f,k%4==1?grey:iron);
                }
            }
            for(int k=0;k<4;k++){
                float z=(.08f+k*.159f)*s;
                B(-3.74f,.727f,z,.491f,.065f,.118f,gun);
                B(-3.82f,.766f,z,.251f,.025f,.073f,grey);
                B(-3.941f,.787f,z,.042f,.024f,.062f,blue,1.42f);
            }
            for(int j=0;j<5;j++){
                float x=-2.505f+j*.184f;
                B(x,-.043f,1.927f*s,.018f,.127f,.033f,iron);
            }
            // Keel service skids, deployment supports and range-finder prongs
            block(-3.755f,-2.239f,-.746f,.335f*s,.092f,.104f,iron);
            block(-2.193f,-.953f,-.774f,.335f*s,.096f,.104f,hull);
            for(int i=0;i<6;i++){
                B(-2.156f+i*.187f,-.874f,.335f*s,.102f,.026f,.151f,grey);
            }
            rod(V(4.203f,.077f,.606f*s),V(5.083f,.084f,.498f*s),.021f,.009f,iron,5);
            rod(V(4.203f,-.011f,.606f*s),V(4.976f,.014f,.498f*s),.028f,.012f,hull,5);
            // Thin radar vanes distinguish the silhouette of the outboard drive housings.
            plate({-4.205f,.583f,1.389f*s,.211f,.057f},{-3.456f,.496f,1.386f*s,.052f,.047f},grey);
            plate({-4.196f,.723f,1.389f*s,.076f,.059f},{-3.959f,.669f,1.386f*s,.048f,.05f},red);
            rod(V(-4.189f,.786f,1.39f*s),V(-4.386f,.818f,1.39f*s),.018f,.009f,gun,5);
            m.light(V(-4.201f,.784f,1.39f*s),.023f,glow);
            // Armoured ceramic shear plates above the hangar's edge
            for(int k=0;k<5;k++){
                float x=-2.387f+.201f*k;
                rod(V(x,.171f,1.913f*s),V(x+.145f,.278f,1.792f*s),.027f,.022f,grey,4,false);
            }
        }
    }
};
}
inline void buildHuman(Model &m,int lod) {
    cormorant::Yard yard{m,lod};
    yard.basic();
    if(lod<2) yard.frame();
    if(lod==0) yard.machinery();
}
