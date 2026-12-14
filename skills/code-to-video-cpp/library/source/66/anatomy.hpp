#pragma once
// Stations give axial distance, anterior radius and lateral radius.
void tendon(Stage&d,V a,V b,V across,vector<V>stations,V col,int mat=HIDE,int sides=15){
 V t=norm(b-a),u=norm(cross(t,across)),v=norm(cross(u,t));
 d.grid(mat,sides,stations.size()*3,[&](float h,float f){
  V q=through(stations,f);
  V l=u*(cosf(tau*h)*q.y)+v*(sinf(tau*h)*q.z);
  return Vertex{mix(a,b,q.x)+l,col,{h,f,q.x}};
 },true);
}
V elbow(V a,V b,V guide,float l1,float l2){
 V u=norm(b-a);float dist=len(b-a);
 float along=(dist*dist+sq(l1)-sq(l2))/(2*max(.0001f,dist));
 return a+u*along+norm(guide-u*dot(guide,u))*sqrtf(pos(sq(l1)-sq(along)));
}
void leg(Stage&d,V thigh,V knee,V heel,V across,V col,int mat=HIDE,float w=1){
 tendon(d,thigh,knee,across,{{-.157f,.01f*w,.015f*w},{-.082f,.088f*w,.099f*w},{.08f,.134f*w,.119f*w},{.287f,.129f*w,.112f*w},{.58f,.103f*w,.087f*w},{.82f,.083f*w,.068f*w},{.98f,.081f*w,.064f*w},{1.091f,.05f*w,.043f*w},{1.134f,.005f,.003f}},col,mat);
 tendon(d,knee,heel,across,{{-.1f,.018f,.02f},{0,.081f*w,.065f*w},{.188f,.083f*w,.068f*w},{.36f,.085f*w,.072f*w},{.63f,.071f*w,.054f*w},{.883f,.046f*w,.041f*w},{.994f,.047f*w,.037f*w},{1.086f,.02f*w,.02f*w}},col,mat);
}
void arm(Stage&d,V sh,V joint,V wrist,V across,V col,int mat=HIDE,float w=1){
 tendon(d,sh,joint,across,{{-.19f,.018f,.02f},{-.068f,.085f*w,.083f*w},{.124f,.093f*w,.088f*w},{.397f,.081f*w,.076f*w},{.66f,.073f*w,.06f*w},{.95f,.051f*w,.049f*w},{1.08f,.043f*w,.042f*w},{1.15f,.004f,.004f}},col,mat);
 tendon(d,joint,wrist,across,{{-.12f,.016f,.018f},{.028f,.058f*w,.053f*w},{.227f,.071f*w,.058f*w},{.578f,.053f*w,.043f*w},{.913f,.034f*w,.033f*w},{1.054f,.031f*w,.029f*w}},col,mat);
}
void palm(Stage&d,V wrist,V tip,V across,V col,float dir=1,int mat=HIDE){
 V t=norm(tip-wrist),g=norm(across-t*dot(t,across)),up=cross(t,g)*dir;
 tendon(d,wrist,mix(wrist,tip,.63f),g,{{-.23f,.012f,.017f},{.05f,.031f,.033f},{.41f,.028f,.045f},{.81f,.021f,.045f},{1.03f,.008f,.024f}},col,mat,12);
 for(int k=0;k<4;k++){
  V a=mix(wrist,tip,.509f)+g*((k-1.5f)*.021f);
  V b=tip+g*((k-1.5f)*.021f)-t*(sq(k-1.35f)*.008f)-up*.012f;
  d.tube(mat,5,7,[&](float u){return mix(a,b,u)+up*(.009f*4*u*(1-u));},col,.0127f,.008f);
  d.ell(mat,b,gray(.0084f),col,{},8);
 }
 d.tube(mat,7,8,[&](float u){return bez(mix(wrist,tip,.25f)+g*.023f,mix(wrist,tip,.46f)+g*.07f-up*.01f,mix(wrist,tip,.735f)+g*.055f-up*.021f,u);},col,.024f,.011f);
}

