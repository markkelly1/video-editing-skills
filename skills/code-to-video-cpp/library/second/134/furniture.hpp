#pragma once
#include "crowd.hpp"
namespace Terminal {
struct Concourse:Crowd {
 Concourse(float frame):Crowd(frame){}
 void seat(Basis b){
   Ink vinyl(0x242b32,matt),tube(0xb4bfc3,aluminium);
   // One drawn aluminum sling curves up into the back with a narrow shadow gap.
   struct Strip{float z,y;};
   Strip rail[]={{.34f,.355f},{.348f,.406f},{.321f,.447f},{.273f,.456f},{-.124f,.396f},
   {-.216f,.411f},{-.26f,.463f},{-.334f,.889f},{-.352f,.921f},{-.394f,.922f},{-.405f,.862f}};
   for(int j=1;j<11;j++){
    V p=b.at(0,rail[j-1].y,rail[j-1].z),q=b.at(0,rail[j].y,rail[j].z);
    V wing=b.x*.291f;
    quad(p-wing,p+wing,q+wing,q-wing,vinyl);
    for(int k:{-1,1})rod(p+wing*k,q+wing*k,.017f,tube,6);
   }
   rounded(b.shift({0,.443f,.053f}).pitch(-.104f),{.554f,.088f,.531f},.036f,vinyl,1);
   rounded(b.shift({0,.662f,-.266f}).pitch(-.242f),{.554f,.483f,.097f},.041f,vinyl,1);
   for(int k:{-1,1}){
    V p=b.at(.306f*k,.29f,-.122f),q=b.at(.306f*k,.639f,-.192f),s=b.at(.306f*k,.637f,.216f);
    rod(p,q,.021f,tube,7);rod(q,s,.023f,tube,7);
    rounded(b.shift({.306f*k,.65f,.024f}),{.056f,.046f,.391f},.019f,edge,1);
   }
 }
 void bank(float x,float z,int count){
  for(int k:{-1,1}){
   Basis b=base({x,0,z+k*.432f}).yaw(k<0?pi:0);
   box(b,{0,.283f,-.101f},{.664f*count,.112f,.097f},steel);
   for(int j=0;j<count;j++){
    Basis u=b.shift({(j-(count-1)*.5f)*.681f,0,0});
    seat(u);
   }
   for(int s:{-1,1}){
    Basis f=b.shift({s*(count*.341f-.385f),0,0});
    beam(f.at(0,.283f,-.116f),f.at(0,.033f,.267f),.096f,.071f,alu);
    beam(f.at(0,.283f,-.116f),f.at(0,.033f,-.245f),.096f,.071f,alu);
    for(float u:{-.245f,.267f})disc(f.at(0,.019f,u),Y,.061f,.039f,dark,9);
   }
  }
 }
 void furniture(){
   bank(-10.151f,1.21f,7);bank(-10.151f,4.39f,7);
   bank(10.151f,1.21f,7);bank(10.151f,4.39f,7);
   for(int s:{-1,1}){
    float x=s*7.431f;
    box({x,.005f,1.34f},{.047f,.011f,9.36f},edge);
    box({s*10.80f,.005f,-3.334f},{6.768f,.011f,.042f},edge);
    // An inlaid arrow and a short strip of ribbed warning tiles at each threshold.
    Basis p=base({5.35f*s,.013f,5.83f}).pitch(-pi*.5f);
    type(p.roll(-pi*.5f),arrow(),.727f,.014f,edge,edge);
    for(int i=0;i<12;i++)
     box({s*5.35f+.252f*(i-5.5f),.009f,-3.014f},{.076f,.018f,.178f},alu);
   }
 }
};
}
