#pragma once
// A cold-front sky. Geometry behind the section is built separately for correct parallax.
namespace highrise{
float flash(float f){return .81f*bell((f-22.4f)/3.26f)+.31f*bell((f-27.f)/4.5f);}
V weather(const Stage& d,float x,float y){
 V r=d.cam.axes*norm(v((x-d.rw*.5f)/d.cam.focal,(d.rh*.5f-y)/d.cam.focal,-1));
 float t=d.frame*.0012f;
 float a=r.x-t,b=r.y;
 float clouds=noise2(5.3f*a,13*b)+.51f*noise2(10.f*a,23.f*b)+.21f*noise2(26*a,49*b);
 float edge=sat(.43f+.47f*clouds+1.2f*b);
 V c=mix(rgb(0xb2d2da),rgb(0x0b2349),edge);
 return c+v(111,128,171)*flash(d.frame)*s(.33f,-.13f,r.x);
}
}
