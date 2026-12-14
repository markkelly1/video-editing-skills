V Stage::background(float x,float y){
 if(id=='c')return balcony::horizon(norm(cam.axes*V{x-rw*.5f,rh*.5f-y,-cam.focal}));
 return mix(zenith,horizon,s(.14,.81,y/rh));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==INK||m==SPECK||m==SKY)return col;
 if(dot(n,eye)<0)n=-n;
 if(id=='a')return wedding::paint(*this,m,p,n,eye,col,uv,z);
 if(id=='b')return kitchen::paint(*this,m,p,n,eye,col,uv,x,y,z);
 if(id=='c')return balcony::paint(*this,m,p,n,eye,col,uv,z);
 if(id=='d')return painter::paint(*this,m,p,n,eye,col,uv,z);
 return col;
}
void Stage::finish(){}
