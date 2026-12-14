// Cast a variable-width pen on actual occlusions and coloured seams in the supersampled plate.
// Follow the near surface around bends, using local coordinates for pen pressure.
void Stage::contours(){
 struct Stroke{V col; float cover=0;};
 vector<Stroke> marks(w*h);
 float scale=w/1024.f;
 auto paint=[&](int x,int y,int u,int v){
    auto a=samples[y*rw+x],b=samples[v*rw+u];
    if(a.i==b.i)return;
    if(b.w>a.w)swap(a,b);
    if(a.i<0)return;
    Face fa=faces[a.i];int m=fa.m;
    if(m<=INK||m==SPECK)return;
    int m2=b.i>=0?faces[b.i].m:SKY;
    if(m2==INK||m2==SPECK)return;
    float gap=b.w>0?(a.w/b.w-1)*cam.focal:1000;
    bool edge=m2<=DECOR||gap>10.f;
    if(m==m2&&gap<47.f)return;
    auto at=[&](Sample s,int item){
      auto f=faces[s.i];
      auto get=[&](int i){const auto& t=verts[i];return item==0?t.n:item==1?t.uv:t.col;};
      return get(f.a)*(1-s.u-s.v)+get(f.b)*s.u+get(f.c)*s.v;
    };
    V n=norm(at(a,0));if(dot(n,cam.axes*V{rw*.5f-x,y-rh*.5f,cam.focal})<0)n=-n;
    if(!edge&&m==m2&&abs(dot(n,norm(at(b,0))))>.68f)return;
    float px=(x+u-1)*.25f,py=(y+v-1)*.25f;
    float depth=1/a.w;
    V c=at(a,2),loc=at(a,1);
    // Near a grazing silhouette the interpolated normal can face either way
    // on successive triangles. Orient the pressure from the visible contour.
    if(edge){
      V outward{};
      for(int k=0;k<12;k++){
          float angle=k*(pi/6);
          int xx=clamp(x+int(roundf(cosf(angle)*5)),0,rw-1);
          int yy=clamp(y+int(roundf(sinf(angle)*5)),0,rh-1);
          auto t=samples[yy*rw+xx];
          if(t.w<a.w*(1.f-26.f/cam.focal)||t.i<0||faces[t.i].m<=DECOR)
            outward+=V{cosf(angle),-sinf(angle),0};
      }
      if(len2(outward)>.5f)n=norm(outward);
    }
    float f=sat(-n.y*.84f+n.x*.27f+.31f);
    float thick;
    V ink;
    if(id=='a'){
       float taper=.63f+.18f*sinf(12*loc.x+9*loc.z)+.2f*cosf(17*loc.y-4*loc.z);
       float load=sat((f-.19f)*1.077f);
       float wgt=m2<=DECOR?1.f:s(3.f,27.f,gap);
       thick=mix(.62f+taper*.82f+.46f*f,1.37f+4.52f*load+taper*.99f,wgt);
       if(m==CHIN&&edge)thick+=5.79f*f*f*wgt;
       if(m==EYE||m==FOLD||m==LEAF)thick*=.594f;
       ink=mix(c*V{.47f,.218f,.225f}+V{22,8,26},rgb(0x201124),wgt);
       if(control){ink=rgb(0x201725);thick=1.21f;}
    }else if(id=='c'){
       thick=edge?1.18f+1.1f*f:.68f+.38f*f;
       if(m==EYE||m==IRIS||m==FOLD)thick*=.45f;
       ink=c*V{.26f,.158f,.2f}+V{19,12,30};
    }else{
       thick=edge?2.3f+4.5f*f:1.29f+.94f*f;
       ink=rgb(0x100e20);
    }
    float r=thick*.5f*scale*clamp(sqrtf(focus/depth),.47f,1.11f);
    int x0=max(0,int(px-r-.75f)),x1=min(w-1,int(px+r+.75f));
    int y0=max(0,int(py-r-.75f)),y1=min(h-1,int(py+r+.75f));
    for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
      float a=sat(r+.535f-sqrtf(sq(i-px)+sq(j-py)));
      auto& out=marks[j*w+i];
      if(a>out.cover){out.cover=a;out.col=ink;}
    }
 };
 for(int y=0;y<rh-1;y++)for(int x=0;x<rw-1;x++){
    paint(x,y,x+1,y);paint(x,y,x,y+1);
 }
 for(int i=0;i<w*h;i++)depths[i].light=mix(depths[i].light,marks[i].col,marks[i].cover);
}
V knuckle(V shoulder,V wrist,float a,float b,V pole){
 V z=norm(wrist-shoulder); V bend=norm(pole-z*dot(z,pole));
 float d=max(.012f,len(wrist-shoulder)),t=.5f*(d+(a*a-b*b)/d);
 return shoulder+z*t+bend*sqrtf(max(.001f,a*a-t*t));
}
void flourish(Stage& d,V a,V b,V c,V e,V ink,float width,V axis=Z,int seg=16){
 d.loft(INK,seg,7,[&](float u){
   float r=width*(.033f+powf(max(.0001f,sinf(u*pi)),.72f));
   if(d.id=='a'&&control&&width<.031f){r=.0051f;ink=rgb(0x201725);}
   return Vertex{bez(a,b,c,e,u),ink,{r,r*.67f,0}};},axis);
}
void lobe(Stage& d,int mat,V a,V b,V c,V e,V col,float width,float depth,V axis=Z,float power=.52f,float bias=0,int seg=16){
 d.loft(mat,seg,13,[&](float u){
   float r=powf(max(.0001f,sinf(u*pi)),power)*(1+bias*(u-.5f));
   return Vertex{bez(a,b,c,e,u),col,{r*width,r*depth,0}};},axis);
}
