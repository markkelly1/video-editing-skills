#pragma once
namespace night {
// Small die-cut snow stars swing loose from the open night leaf. Their centres follow
// gravity with drag, while each flake independently precesses around its paper normal.
void flurry(Stage& d,float f){
 if(f<58)return;
 for(int i=0;i<186;i++){
   int k=i*347+89;
   float release=58+rnd(k)*83;
   float age=(f-release)/24;
   if(age<=0)continue;
   float u=age/(2.4f+1.18f*rnd(k+4));
   if(u>1)continue;
   float x=8.42f*bipolar(k+1)+.3f*sinf(age*5.2f+i)*s(0,.57f,u)+.67f*u;
   float z=-5.93f+(1.9f+4.37f*rnd(k+3))*(1-expf(-3.8f*u));
   float y=4.77f+.69f*rnd(k+2)-4.77f*(u-.12f*(1-expf(-u*7)));
   float radius=(.011f+.032f*sq(rnd(k+6)))*s(0,.117f,u)*s(.97f,.7f,u);
   F q={{x,y,z},ry(age*(1.62f+1.64f*rnd(k+7)))*rz(-age*1.15f+i*2.75f)};
   if(radius>.002f)star(d,q,radius,(i%2)?4:6,mix(rgb(0xa5c5ee),frost,rnd(k+8)),.49f,.38f,BRIGHT);
 }
}
// Folding lanterns are hinged to the platform. A small pool of tungsten runs below each.
void lantern(Stage& d,F t,float open,float lit){
 if(open<.01f)return;
 float a=open*pi*.5f;
 F q=t.turn(rz(.5f*pi-a));
 top(d,q.shift(0,.037f),.105f,.081f,.109f,ink,.018f,brass);
 d.solid(PAPER,q.p,q.at(0,.534f),.034f,deep,.016f,7);
 d.solid(FOIL,q.at(0,.521f),q.at(0,.579f),.052f,brass,.089f,6);
 V hue=mix(rgb(0x593d34),fire,lit);
 d.solid(LAMP,q.at(0,.582f),q.at(0,.753f),.079f,hue,.093f,6);
 for(int k=0;k<4;k++){
   F p=q.turn(ry(k*pi*.5f+.42f));
   d.bar(PAPER,p.at(.077f,.58f),p.at(.092f,.756f),.009f,burg,4);
 }
 d.solid(PAPER,q.at(0,.751f),q.at(0,.849f),.141f,velvet,.014f,6);
 farm::gore(d,q.at(0,.85f),{},gray(.029f),shine,6);
 d.lampion(q.at(0,.65f,.031f),V{1.7f,.71f,.122f}*lit,.84f);
 d.lampion(q.at(0,.318f,.088f),V{.89f,.37f,.067f}*lit,.687f);
}
void platform(Stage& d,float f,float train){
 for(float x:{-6.93f,-4.814f,-2.989f,-1.26f,.381f,2.48f,4.309f,5.997f,7.77f}){
   float u=rise(f,37+(x+7)*2.8f,18);
   lantern(d,{{x,paperHeight(-.646f),-.646f}},u,s(.49f,.87f,u));
 }
 // The map itself is a last bank of cut tabs on the near leaf.
 for(auto p:array<array<float,3>,8>{{
   {-7.59f,1.89f,.806f},{-7.027f,2.03f,.52f},{-3.64f,1.884f,.764f},{-3.21f,2.019f,.53f},
   {3.406f,2.201f,.696f},{3.036f,2.078f,.502f},{7.448f,2.181f,.653f},{7.937f,2.39f,.462f}
 }}){
    float x=p[0],z=p[1],open=rise(f,15+(x+8)*3.02f,26);
    fir(d,{{x,paperHeight(z)+.012f,z}},p[2],open,int(x*51+780),open>.61f);
 }
 // The coach windows leave a local pool of moving light on the paper and rails.
 for(int i=0;i<9;i++){
   V p={train-.714f-i*.495f,.577f,.433f};
   d.lampion(p,V{.643f,.232f,.044f},.953f);
 }
}
}
