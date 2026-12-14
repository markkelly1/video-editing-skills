#pragma once
namespace night {
struct CameraKey{float frame;V target,eye;float span;V focus;float aperture;};
const CameraKey path[]={
 {-41,{-2.4f,.15f,.34f},{1.42f,11.4f,14.8f},24.3f,{-4.f,.8f,-.23f},12.f},
 {0,{-1.67f,.311f,.233f},{1.96f,9.067f,11.557f},21.422f,{-3.7f,.8f,-.22f},13.9f},
 {24,{-1.19f,.731f,-.449f},{2.762f,5.663f,7.412f},11.47f,{-2.05f,.95f,-.442f},13.7f},
 {45,{-.31f,.981f,-.586f},{3.56f,2.669f,5.61f},6.56f,{-.633f,1.11f,-.41f},12.8f},
 {70,{3.33f,1.42f,-1.23f},{6.464f,1.32f,4.66f},6.96f,{2.12f,1.055f,-1.64f},10.1f},
 {86,{3.81f,1.639f,-1.36f},{7.26f,1.742f,5.41f},8.53f,{2.544f,1.31f,-1.758f},11.7f},
 {109,{2.815f,1.963f,-1.189f},{8.19f,2.762f,7.422f},12.15f,{3.14f,1.57f,-1.61f},10.73f},
 {144,{1.473f,1.422f,-.628f},{9.487f,4.36f,11.235f},20.011f,{4.26f,1.63f,-1.182f},10.42f},
 {180,{1.321f,1.19f,-.551f},{10.161f,5.04f,12.31f},21.07f,{2.95f,1.57f,-1.48f},13.8f}
};
CameraKey dolly(float f){
 int i=1;while(path[i+1].frame<f)i++;
 auto a=path[i-1],b=path[i],c=path[i+1],e=path[i+2];
 float dt=c.frame-b.frame,u=(f-b.frame)/dt;
 auto interp=[&](auto A,auto B,auto C,auto E){
   return mix(B,C,smooth(u))+(C-A)*(dt*u*sq(1-u)/(c.frame-a.frame))-(E-B)*(dt*sq(u)*(1-u)/(e.frame-b.frame));};
 return {f,interp(a.target,b.target,c.target,e.target),interp(a.eye,b.eye,c.eye,e.eye),interp(a.span,b.span,c.span,e.span),interp(a.focus,b.focus,c.focus,e.focus),interp(a.aperture,b.aperture,c.aperture,e.aperture)};
}
void direct(Stage& d){
 float f=d.frame,a=.84f*f+.16f*stamped(f),t=d.beat;
 float train=-3.715f+10.123f*t;
 CameraKey k=dolly(f);
 d.view(k.eye,k.target,k.span,k.focus,k.aperture,-.011f+.013f*s(0,117,f));
 d.sun({-1.086f,.76f,.426f},{.3f,1.41f,-1.28f},19.3f);
 d.sky=rgb(0x739aff);d.ground=rgb(0x785072);d.zenith=rgb(0x09132a);d.horizon=rgb(0x305978);
 d.edge={.88f,.61f,.34f};d.key={.233f,.393f,.81f};
 d.fill=.046f;d.ambient=.129f;d.exposure=.974f;d.keep=1.144f;d.fogColour=rgb(0x345c89);d.fogStart=1.86f;d.fogEnd=9.5f;d.fogAmount=.42f;
 d.vignette=.48f;d.bloom=.243f;d.grain=2.36f;d.softness=.057f;
 binding(d,f);
 chart(d);
 leaf(d,f);
 valley(d,f);
 town(d,a);
 engine(d,train,f);
 platform(d,f,train);
 flurry(d,f);
}
}
