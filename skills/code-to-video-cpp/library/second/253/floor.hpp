// Invert the entire camera through the plinth. Only the lower strip sees a reflected
// bicycle. Frost it according to the distance from the point of contact.
void silvered(){
 if(span<1540)return;
 Camera realCam=cam;
 int W=w,H=h;
 float left=screen(rear-Y*R).y,right=screen(front-Y*R).y;
 int first=max(0,int(min(left,right))-12);
 if(first>=H)return;
 auto flip=[](V p){return V{p.x,-p.y,p.z};};
 cam={flip(cam.eye),{flip(cam.axes.x),flip(cam.axes.y),flip(cam.axes.z)},cam.focal*.5f};
 rw=W;rh=H;
 raster<false>();
 vector<V> light(W*(H-first)),xbuf(W*(H-first));
 vector<float> mass(W*(H-first)),mbuf(W*(H-first));
 for(int y=first;y<H;y++)for(int x=0;x<W;x++){
    int i=y*W+x;
    auto a=samples[i];if(a.i<0)continue;
    auto tr=faces[a.i];auto A=verts[tr.a],B=verts[tr.b],C=verts[tr.c];
    auto mix3=[&](V p,V q,V r){return p*(1-a.u-a.v)+q*a.u+r*a.v;};
    V p=mix3(A.p,B.p,C.p),col=mix3(A.col,B.col,C.col),n=norm(mix3(A.n,B.n,C.n)),uv=mix3(A.uv,B.uv,C.uv);
    V src=material(tr.m,p,n,norm(cam.eye-p),col,uv,x,y,1/a.w);
    float opacity=.53f*expf(-p.y*.012f)*s(1.f,7.f,p.y);
    light[i-first*W]=src*opacity;
    mass[i-first*W]=opacity;
 }
 cam=realCam;rw=w*2;rh=h*2;
 for(int pass=0;pass<4;pass++){
   for(int y=first;y<H;y++)for(int x=0;x<W;x++){
     int i=(y-first)*W+x;
     float b=(y-first+4)*.128f;
     int r=1+(int)((pass&1)?b:b*.37f);
     float l=0;V a{};
     for(int j=-r;j<=r;j++){
       int k=(pass&1)?((clamp(y+j,first,H-1)-first)*W+x):((y-first)*W+clamp(x+j,0,W-1));
       l+=mass[k];a+=light[k];
     }
     mbuf[i]=l/(r*2+1);xbuf[i]=a/(r*2+1);
   }
   mass.swap(mbuf);light.swap(xbuf);
 }
 for(int y=first;y<H;y++)for(int x=0;x<W;x++){
    int i=y*W+x,j=i-first*W;
    if(depths[i].z<100000.f)continue;
    image[i]=image[i]*(1-mass[j])+light[j];
 }
}
