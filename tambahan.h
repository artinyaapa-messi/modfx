// v7: Naga Merah, Pet, Objek Atas (di-include oleh JepangCepuyFX.cpp)
static std::vector<V> sol;   // geometri padat (menutupi benda di belakangnya)
static DWORD shade(u32 c,float k){
    int r=(int)(((c>>16)&255)*k), g=(int)(((c>>8)&255)*k), b=(int)((c&255)*k);
    if(r>255)r=255; if(g>255)g=255; if(b>255)b=255;
    return 0xFF000000u|(r<<16)|(g<<8)|b;
}
static float lit(T3 n){ float d=n.x*.35f-n.y*.45f+n.z*.82f; return .55f+.6f*(d>0?d:0); }
static void stri(T3 a,T3 b,T3 c,DWORD ca,DWORD cb,DWORD cc){
    sol.push_back({a.x,a.y,a.z,ca}); sol.push_back({b.x,b.y,b.z,cb}); sol.push_back({c.x,c.y,c.z,cc});
}
// pipa halus berbayang mengikuti titik p dengan jari-jari w
static void tube(const T3* p,const float* w,int n,u32 c1,u32 c2){
    const int M=20; T3 old[M+1]; DWORD oc[M+1];
    for(int i=0;i<n;i++){
        T3 d=norm(p[i<n-1?i+1:i]-p[i>0?i-1:i]);
        T3 s=norm(cross(d,fabsf(d.z)>.95f?T3{1,0,0}:T3{0,0,1})), u=cross(s,d);
        T3 cur[M+1]; DWORD cc[M+1];
        for(int j=0;j<=M;j++){ float q=j*6.283185f/M; T3 nr=s*cosf(q)+u*sinf(q);
            cur[j]=p[i]+nr*w[i]; cc[j]=shade(((i+j)&1)?c1:c2,lit(nr)); }
        if(i) for(int j=0;j<M;j++){ stri(old[j],cur[j],cur[j+1],oc[j],cc[j],cc[j+1]); stri(old[j],cur[j+1],old[j+1],oc[j],cc[j+1],oc[j+1]); }
        for(int j=0;j<=M;j++){ old[j]=cur[j]; oc[j]=cc[j]; }
    }
}
static void cone(T3 a,T3 b,float w,u32 c){ T3 p[2]={a,b}; float r[2]={w,.001f}; tube(p,r,2,c,c); }
static void ball(T3 c,float rx,float rz,u32 col){
    T3 p[7]; float w[7];
    for(int i=0;i<7;i++){ float q=i*3.14159f/6; p[i]=c+T3{0,0,-cosf(q)*rz}; w[i]=sinf(q)*rx+.001f; }
    tube(p,w,7,col,col);
}
// lidah api menghadap kamera
static void flame(T3 p,float h,float w,float a){
    T3 top=p+T3{0,0,h};
    tri(p-camR*w,p+camR*w,top,argb(0xFF2000,a*.55f),argb(0xFF2000,a*.55f),argb(0x800000,0));
    tri(p-camR*(w*.45f),p+camR*(w*.45f),p+T3{0,0,h*.6f},argb(0xFFB020,a*.7f),argb(0xFFB020,a*.7f),argb(0xFF4000,0));
}
// ---------- NAGA MERAH MELILIT ----------   foot = titik di kaki
static void dragon(T3 foot,float S,float t){
    enum { N=160 }; T3 p[N]; float w[N];
    for(int i=0;i<N;i++){
        float s=i/(N-1.0f), q=s*15.5f-t*1.3f, r=(.50f+.06f*sinf(s*9+t*2))*S;
        p[i]=foot+T3{cosf(q)*r,sinf(q)*r,(.08f+1.85f*s+.04f*sinf(s*20-t*4))*S};
        w[i]=(.012f+.085f*sinf(s*2.4f+.15f))*S;
    }
    tube(p,w,N,0xC00808,0x8A0004);
    for(int i=3;i<N-4;i+=4){                                     // sirip punggung
        T3 up={0,0,1}; T3 tip=p[i]+up*(w[i]*2.3f)-norm(p[i+1]-p[i])*(w[i]*1.2f);
        stri(p[i-2]+up*w[i],p[i+2]+up*w[i],tip,shade(0xFF5010,1),shade(0xFF5010,1),shade(0xFFC030,1));
    }
    T3 h=p[N-1], f=norm(p[N-1]-p[N-3]), r=norm(cross(f,T3{0,0,1})), u=cross(r,f);
    auto at=[&](float a,float b,float c){ return h+(f*a+r*b+u*c)*S; };
    float bite=.035f+.03f*sinf(t*3);
    { T3 k[4]={at(-.03f,0,0),at(.07f,0,.03f),at(.17f,0,.015f),at(.29f,0,.01f)}; float kw[4]={.08f*S,.11f*S,.06f*S,.028f*S}; tube(k,kw,4,0xD00A0A,0xB00606); }
    cone(at(.04f,0,-.05f),at(.26f,0,-.07f-bite),.05f*S,0x900404);
    for(int m=-1;m<=1;m+=2){
        cone(at(.02f,m*.06f,.08f),at(-.24f,m*.15f,.24f),.03f*S,0xFFD080);      // tanduk
        cone(at(-.02f,m*.08f,.03f),at(-.2f,m*.2f,.07f),.022f*S,0xFFC060);
        cone(at(.22f,m*.025f,-.005f),at(.23f,m*.025f,-.06f),.012f*S,0xFFFFFF);  // taring
        dot(at(.10f,m*.085f,.065f),.018f*S,0xFFE000,1);                        // mata
        T3 prev=at(.27f,m*.03f,.02f);
        for(int i=1;i<=10;i++){ float k=i/10.0f; T3 n=at(.27f-.45f*k,m*(.03f+.25f*k),.02f+.08f*sinf(k*5-t*5)); line(prev,n,.006f*S*(1-k*.6f),0xFFB040,.9f); prev=n; }
        cone(p[N*2/3],p[N*2/3]+(r*(m*.16f)-T3{0,0,.14f})*S,.035f*S,0xA00606);   // cakar
        cone(p[N/3],p[N/3]+(r*(m*.15f)-T3{0,0,.13f})*S,.03f*S,0xA00606);
    }
    for(int i=0;i<260;i++){                                      // api di sekujur tubuh
        float life=fmodf(rnd(i)+t*(.9f+.6f*rnd(i+1)),1); int k=(int)(rnd(i+2)*(N-1));
        T3 o=p[k]+T3{rnd(i+3)-.5f,rnd(i+4)-.5f,0}*(w[k]*1.8f)+T3{0,0,life*.22f*S};
        flame(o,(.22f*(1-life)+.04f)*S,.045f*(1-life*.6f)*S,1-life);
    }
    for(int i=0;i<130;i++){ float k=fmodf(rnd(i+200)+t*.5f,1), q=rnd(i+201)*6.283f+t, rr=(.3f+.55f*rnd(i+202))*S;   // bara
        dot(foot+T3{cosf(q)*rr,sinf(q)*rr,k*2.3f*S},.008f*S,i&1?0xFF3000:0xFFA020,1-k); }
    disc(foot+T3{0,0,1.0f*S},.95f*S,0xFF1000,.13f);              // pendar merah
}
// ---------- PHOENIX ----------   c = pusat badan, f = arah hadap
static void phoenix(T3 c,T3 f,float S,float t){
    T3 r=norm(cross(f,T3{0,0,1})), u={0,0,1};
    auto at=[&](float a,float b,float z){ return c+(f*a+r*b+u*z)*S; };
    float flap=sinf(t*6);
    { T3 k[6]={at(-.28f,0,-.04f),at(-.12f,0,-.02f),at(.06f,0,.01f),at(.18f,0,.09f),at(.23f,0,.19f),at(.30f,0,.21f)};
      float kw[6]={.025f*S,.10f*S,.12f*S,.055f*S,.06f*S,.025f*S}; tube(k,kw,6,0xFF7808,0xF85800); }
    cone(at(.29f,0,.21f),at(.41f,0,.17f),.028f*S,0xFFD020);
    for(int i=0;i<4;i++) cone(at(.23f-.02f*i,0,.23f),at(.08f-.05f*i,0,.38f-.035f*i+.02f*sinf(t*8+i)),.016f*S,i&1?0xFFD030:0xFF3000);
    for(int m=-1;m<=1;m+=2){
        dot(at(.27f,m*.045f,.22f),.012f*S,0xFFFFC0,1);
        T3 prev=at(.04f,m*.07f,.04f);
        for(int i=1;i<=12;i++){
            float k=i/12.0f;
            T3 bn=at(.04f+.14f*sinf(k*3.14f)-.12f*k,m*(.07f+.75f*k),.04f+flap*.42f*k+.08f*sinf(k*3.14f));
            T3 tip=bn+(f*(-.20f-.22f*k)+r*(m*.16f*k)+u*(flap*.10f*k-.06f))*S;
            stri(prev,bn,tip,shade(0xFFC020,1),shade(0xFFA010,1),shade(i&1?0xE01800:0xFF3800,1));
            line(prev,bn,.014f*S,0xFFE060,.8f); line(bn,tip,.012f*S,0xFF4000,.7f);
            flame(tip,.16f*S,.04f*S,.8f);
            prev=bn;
        }
    }
    for(int j=-2;j<=2;j++){                                      // ekor panjang
        T3 prev=at(-.26f,0,-.04f);
        for(int i=1;i<=18;i++){ float k=i/18.0f;
            T3 n=at(-.26f-.85f*k,j*.11f*k+.05f*sinf(k*7-t*6+j)*k,-.04f-.28f*k*k+.07f*sinf(k*6-t*5+j*2)*k);
            line(prev,n,.035f*S*(1-k*.7f),j&1?0xFF3000:0xFFA010,1-k*.5f); prev=n; }
        dot(prev,.028f*S,0xFFD040,.9f); flame(prev,.18f*S,.045f*S,.7f);
    }
    for(int i=0;i<120;i++){ float life=fmodf(rnd(i)+t*1.1f,1);
        T3 o=at(.1f-life*.9f-rnd(i+1)*.2f,(rnd(i+2)-.5f)*.35f,(rnd(i+3)-.5f)*.2f-life*.2f);
        flame(o,.15f*(1-life)*S,.04f*(1-life)*S,1-life); }
    disc(c,.7f*S,0xFF6000,.16f);
}
// ---------- OBJEK DI ATAS ----------
static void skyObj(int n,T3 c,float S,float t){
    c.z+=sinf(t*1.3f)*.08f;
    auto at=[&](float x,float y,float z){ return c+T3{x,y,z}*S; };
    if(n==1) for(int i=0;i<11;i++){ float x=(i-5)*.17f;
        ball(at(x,(rnd(i)-.5f)*.4f,(rnd(i+9)-.3f)*.16f),(.30f-.03f*fabsf((float)(i-5)))*S,.19f*S,i&1?0xF4F6FF:0xDCE4F8); }
    if(n==2){
        T3 k[5]={at(0,0,-.8f),at(.05f,0,-.45f),at(0,0,-.2f),at(0,0,0),at(0,0,.04f)}; float kw[5]={.01f*S,.25f*S,.48f*S,.66f*S,.55f*S};
        tube(k,kw,5,0x8A5A36,0x6E4428); ball(at(0,0,.03f),.66f*S,.09f*S,0x4CB838);
        for(int i=0;i<3;i++){ T3 b=at(cosf(i*2.3f)*.35f,sinf(i*2.3f)*.35f,.08f); cone(b,b+T3{0,0,.3f*S},.04f*S,0x7A4A28); cone(b+T3{0,0,.14f*S},b+T3{0,0,.62f*S},.16f*S,0x2E8A34); }
    }
    if(n==3){
        cone(at(0,0,-.55f),at(0,0,.45f),.20f*S,0xF2E6CC); ball(at(0,0,.18f),.62f*S,.22f*S,0xE03020);
        for(int i=0;i<10;i++){ float q=i*.628f, rr=i&1?.45f:.25f; ball(at(cosf(q)*rr,sinf(q)*rr,i&1?.33f:.39f),.07f*S,.03f*S,0xFFFFFF); }
    }
    if(n==4){ for(int i=0;i<40;i++){ float a=.8f+i*.117f, b=a+.117f, wa=.17f*sinf(3.14159f*i/40), wb=.17f*sinf(3.14159f*(i+1)/40);
            T3 x=c+(camR*cosf(a)+camU*sinf(a))*(.55f*S), y=c+(camR*cosf(b)+camU*sinf(b))*(.55f*S);
            line(x,y,(wa+wb)*.5f*S,0xFFE890,1); }
        disc(c,1.0f*S,0xFFD860,.18f); }
    if(n==5) for(int i=0;i<6;i++){ float q=t*.8f+i*1.047f, rr=i?.6f:0; if(!i) q=0;
        T3 m=at(cosf(q)*rr,sinf(q)*rr,.08f*sinf(t*2+i)); float h=(i?.2f:.45f)*S;
        T3 k[3]={m-T3{0,0,h},m,m+T3{0,0,h}}; float kw[3]={.001f,h*.38f,.001f};
        tube(k,kw,3,0x40D8FF,0x8060FF); dot(m,h*.18f,0x80E0FF,.7f); }
    for(int i=0;i<30;i++){ float life=fmodf(rnd(i+50)+t*.25f,1);      // serbuk jatuh
        dot(at((rnd(i+51)-.5f)*1.6f,(rnd(i+52)-.5f)*1.6f,-.2f-life*1.1f),.008f*S,0xFFF0B0,sinf(3.14159f*life)); }
}
// gerak mengikuti dengan halus
static T3 follow(T3& cur,T3 want,float dt,float speed){
    if(len(want-cur)>12) cur=want;
    float k=dt*speed; if(k>1)k=1; cur=cur+(want-cur)*k; return cur;
}
