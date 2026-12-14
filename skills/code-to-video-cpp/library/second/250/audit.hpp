inline void scan(Film&s,Beats b,int start,const char* label){
 if(!getenv("AUDIT"))return;
 int low=0,high=0;
 V closest;float worst=0;
 for(int i=start;i<s.verts.size();i++){
    auto v=s.verts[i].p;
    auto q=b.luggage.inverse(v),t=b.lid.inverse(v);
    float d=min(min(280-abs(q.x),187-abs(q.z)),min(-q.y,q.y+104));
    float h=min(min(280-abs(t.x),187-abs(t.z)),min(t.y,56-t.y));
    if(d>.1f)low++;
    if(h>.1f)high++;
    if(max(d,h)>worst){worst=max(d,h);closest=d>h?q:t;}
 }
 if(worst>1)fprintf(stderr,"%3.0f %s %d %d %.1f [%.1f,%.1f,%.1f]\n",b.f,label,low,high,worst,closest.x,closest.y,closest.z);
}
