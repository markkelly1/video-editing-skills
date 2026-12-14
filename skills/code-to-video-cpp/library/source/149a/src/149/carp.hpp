#pragma once
#include "summer.hpp"
const float poleX=-2.618f;
V silkPattern(V uv,V cloth){
 float u=uv.x,h=uv.z;
 float side=asinf(clamp(h,-.9999f,.9999f));
 V shade=mix(cloth,navy,cloth.x>100?.387f:.568f);
 V stripe=mix(cloth,paper,.423f);
 V gold=rgb(0xffb333);
 V c=mix(cloth,shade,s(.574f,1,h)*.613f);
 c=mix(c,stripe,s(-.62f,-1,h)*.931f);
 float arc=u+.087f*h*h;
 if(u<.052f){
   c=(u<.011f||u>.043f)?shade:paper;
 }else if(arc<.316f){
   if(arc>.239f)c=arc<.254f?gold:arc<.277f?shade:arc<.291f?paper:arc<.312f?cloth:gold;
   if(arc<.238f&&u>.074f){
      float x=(u-.152f)*8.77f,y=h-.118f;
      float radius=sqrtf(x*x+y*y);
      c=mix(c,navy,s(.535f,.512f,radius));
      c=mix(c,gold,s(.491f,.48f,radius));
      c=mix(c,ivory,s(.431f,.417f,radius));
      c=mix(c,navy*.671f,s(.327f,.311f,len(V{x+.051f,y-.037f,0})));
      c=mix(c,ivory,s(.083f,.071f,len(V{x+.143f,y-.177f,0})));
   }
 }else if(u<.797f){
    // Nested arcs printed around the circumference. Stagger alternate rolls.
    float b=side*1.913f;
    int row=int(floorf(b+.5f));
    float x=(u-.313f)*10.29f,y=b-row;
    float q=x+(.5f*abs(row%2));
    float arc=frac(q-.734f*sqrtf(max(.001f,.596f-y*y)));
    if(arc<.099f)c=paper;
    else if(arc<.144f)c=shade;
    else if(arc<.289f)c=mix(shade,cloth,.48f);
    else if(arc<.383f)c=stripe;
    else if(arc>.831f)c=mix(c,shade,.243f);
    if(abs(row)==3)c=mix(c,navy,.422f);
 }else{
    c=shade;
    if(u>.822f)c=paper;
    if(u>.842f)c=cloth;
    if(u>.868f){
       float stripe=abs(frac((side+.051f)*3.23f+.133f*u)-.5f)*2;
       c=mix(cloth,shade,s(.29f,.45f,stripe));
       c=mix(c,paper,s(.85f,.944f,stripe));
    }
    float edge=u+.082f*(1-abs(h));
    if(edge>.974f)c=gold;
    if(edge>.993f)c=paper;
 }
 return c;
}
void koinobori(Stage&d,bool large){
 float t=d.frame,phase=large?0:1.637f;
 float span=large?4.35f:3.13f;
 float radius=span*.113f;
 float wind=s(12,59,t);
 float y=large?3.917f:2.701f;
 V col=large?verm:rgb(0x00789e);
 V swivel={poleX,y+.123f,0};
 V mouth=swivel+V{large?.632f:.513f,-.157f+.207f*wind+.031f*sinf(.138f*t+phase),large?.107f:.316f};
 int surface=large?CLOTH:SILK;
 constexpr int N=88;
 array<V,N+1> nodes;
 array<M,N+1> local;
 nodes[0]=mouth;
 for(int j=0;j<=N;j++){
    float u=j/float(N);
    float drive=s(14+u*21,55+u*17,t);
    float beat=t*.213f-9.681f*u+phase;
    float pitch=mix(-.206f-.079f*u,.034f+.239f*bell((t-50-22*u)/17),drive);
    pitch+=(.096f+.239f*drive)*(.295f+u)*sinf(beat)+.117f*u*u*sinf(1.64f*beat);
    float yaw=-.113f+.128f*sinf(beat-.391f)*(.327f+1.438f*u);
    V axis=norm(V{cosf(pitch),sinf(pitch),yaw});
    M b=orient(axis,Y);
    local[j]=b*rz(.174f*sinf(beat*.661f)*u);
    if(j)nodes[j]=nodes[j-1]+(local[j-1].z+axis)*(.5f*span/N);
 }
 auto outline=[&](float u,float a){
    float flow=s(13+22*u,47+29*u,t);
    float r=.799f+.226f*s(.0f,.213f,u)-.702f*s(.29f,.941f,u)+.494f*s(.828f,1,u);
    float wave=.043f*sinf(a*5.0f+u*6-.153f*t)+.031f*sinf(a*11.0f-u*16+.183f*t)+.02f*cosf(a*17.f-u*31);
    float ripple=1+s(.007f,.351f,u)*wave*(1.51f-flow*.658f);
    float h=cosf(a);
    float w=1-(.666f*s(.819f,.99f,u)+.176f*(1-flow)*s(.0f,.291f,u));
    h*=1+.287f*s(.832f,.974f,u);
    float index=min(u*N,N-.0001f);
    int j=int(index);
    V p={w*sinf(a),h,0};
    V q=local[j]*p;
    q=mix(q,local[j+1]*p,index-j);
    return mix(nodes[j],nodes[j+1],index-j)+q*(r*radius*ripple);
 };
 d.grid(surface,56,101,[&](float a,float u){
   float x=u-.082f*s(.895f,1,u)*(1-abs(cosf(tau*a)));
   return Vertex{outline(x,tau*a),col,{x,sinf(tau*a),cosf(tau*a)}};
 },true);
 M ring=local[0];
 d.ring(METAL,mouth,ring,.797f*radius,.013f,paper,48,6);
 for(int j=0;j<3;j++){
    float a=tau*j/3;
    V q=outline(0,a);
    d.bar(INK,swivel,q,.0061f,navy,6);
    d.ell(GOLD,q,gray(.022f),yellow,{},8);
 }
 d.solid(METAL,swivel-Y*.056f,swivel+Y*.067f,.049f,navy,-1,12);
 // Paired pleated pectoral fins sew to the moving middle section.
 for(int j:{-1,1}){
    d.grid(STRIPE,17,13,[&](float v,float u){
       float a=(1.597f+.41f*v)*j;
       float x=.291f+.173f*u*(.922f+.213f*sinf(pi*v)-.347f*v);
       V p=outline(x,a);
       V off=local[int(x*N)]*V{j*(.137f+.174f*u+.036f*sinf(19*tau*v)),-.371f*v,0};
       p+=off*(u*radius);
       V c=mix(col,navy,.386f);
       if(u>.79f)c=paper;
       if(u>.93f)c=yellow;
       return Vertex{p,c,{u,v,0}};
    });
 }
}
void pole(Stage&d){
 V p={poleX,4.927f,0};
 d.solid(METAL,p-Y*6,p,.064f,rgb(0xd9be85),.029f,20);
 for(int i=0;i<9;i++)d.solid(METAL,p-Y*(.083f+i*.561f),p-Y*(.11f+i*.561f),.042f+.004f*i,navy,-1,15);
 d.ell(GOLD,p+Y*.083f,{.093f,.112f,.093f},yellow,{},18);
 float a=d.frame*.053f+.000434f*sq(d.frame);
 Space r={p+V{0,-.176f,.117f},ry(.389f+.279f*sinf(.039f*d.frame))};
 d.bar(GOLD,p-Y*.176f,r(),.026f,yellow);
 d.ring(GOLD,r(),r.B,.187f,.008f,yellow,28,5);
 for(int i=0;i<11;i++){
    M b=r.B*rz(a+i*tau/11.f);
    d.box(GOLD,r()+b.y*.123f,{.029f,.073f,.007f},i%2?yellow:paper,b*ry(.713f));
 }
 d.ell(GOLD,r(),gray(.049f),verm,{},12);
 koinobori(d,true);koinobori(d,false);
}
