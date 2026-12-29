// Jepang.Cepuy FX - Aura & Kill FX (sisi klien) untuk GTA SA 1.0 US / SA-MP
#include <windows.h>
#include <d3d9.h>
#include <d3dx9core.h>
#include <cstdio>
#include <cmath>
#include <vector>
#include <string>
typedef unsigned int u32;
struct T3 { float x,y,z; };
extern "C" {
void hd_model(void*,const float*,int,const u32*,u32);
void hd_aura(void*,T3,const u32*,u32);
void hd_glow(void*,T3,int,float,const u32*,u32);
void tangan_render(void*,const float*,int,u32,u32);
}
struct V { float x,y,z; DWORD c; };
struct V2 { float x,y,z,w; DWORD c; };
static const u32 COL[8][2]={{0xA64CF5,0x4C6CF0},{0x2F7BFF,0x29E0FF},{0x20E0F0,0x6070FF},{0xFF4DB8,0xA050FF},
    {0xFF3040,0xFF9020},{0x35E860,0x20C0D0},{0xFF8A20,0xFFD040},{0xE0E0FF,0xA080FF}};
enum { NAURA=17, NKILL=22, NFIN=6, NFIST=4 };
static const char* AURA[NAURA]={"Aura Kosmik","Black Hole","Pecahan Dimensi","Pusaran","Lingkaran Energi","Sayap Cahaya","Cincin Neon","Bintang Jatuh",
    "Api Jiwa","Badai Es","Petir Dewa","Kupu-Kupu","Orbit Planet","Sayap Malaikat","Sayap Iblis","Halo Suci","Naga Merah Api"};
static const char* HANDS[3]={"HD Penuh","HD Sedang","HD Ringan"};
static const char* KILL[NKILL]={"Laser Neon","Piramida Emas","Kubus Neon","Arwah Naik","Gerhana","Phoenix","Badai Petir","Badai Sakura","Portal Void","Tornado","Nisan","Runtuhan Black Hole",
    "Supernova","Hujan Meteor","Ledakan Es","Naga Spiral","Kupu-Kupu Jiwa","Pedang Langit","Kembang Api","Hujan Digital","Cinta Meledak","Rantai Petir"};
static const char* FIN[NFIN]={"Arwah Hologram","Malaikat Naik","Hancur Partikel","Tersengat Petir","Membeku Kristal","Terbakar"};
static const char* FIST[NFIST]={"Tinju Api","Tinju Petir","Tinju Es","Tinju Kosmik"};
static bool finOn=true, fistOn[NFIST]={false}; static int finSel=0;
static std::string dir;
enum { NGUN=11, NCLS=7 };
static const char* GUN[NGUN+1]={"Mati","Magma","Es Kristal","Petir","Neon","Galaksi","Sakura","Racun","Naga Emas","Void","Pelangi","Kristal Biru"};
static const char* CLS[NCLS]={"Pistol","SMG","Shotgun","Rifle","Sniper","Melee","Lainnya"};
static int gunSel[NCLS]={11,11,11,11,11,8,11}, gunCls=0, gunAxis=0; static float gunSize=1.0f, gunLen=1.0f; static bool skinAnim=true;
static int petSel=0, skySel=0, seenId=0; static bool seenModel=false;
static float petX=0.9f, petY=-0.3f, petZ=0.7f, petSize=1.0f, skyH=2.2f, skySize=1.0f;
static bool menu=false, auraOn[NAURA]={true}, handOn=false, killOn=true, randomFx=false, banner=true;
static float scale=0.26f, dist=0.4f, height=0.0f, handSize=0.10f, handPos=0.06f, kSize=1.0f, kDur=2.5f;
static int color=0, tab=0, sub=0, handModel=0, killSel=0, kills=0;
static ID3DXFont* font=nullptr; static int fontH=0;
typedef HRESULT (WINAPI *EndScene_t)(IDirect3DDevice9*);
typedef HRESULT (WINAPI *Reset_t)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
static EndScene_t oEndScene; static Reset_t oReset;
static void saveCfg();
static void states(IDirect3DDevice9* d){
    d->SetPixelShader(NULL); d->SetVertexShader(NULL); d->SetTexture(0,NULL);
    d->SetFVF(D3DFVF_XYZ|D3DFVF_DIFFUSE);
    const struct { D3DRENDERSTATETYPE s; DWORD v; } rs[]={{D3DRS_LIGHTING,0},{D3DRS_SHADEMODE,D3DSHADE_GOURAUD},{D3DRS_STENCILENABLE,0},
        {D3DRS_FOGENABLE,0},{D3DRS_CULLMODE,D3DCULL_NONE},{D3DRS_ZENABLE,1},{D3DRS_ZFUNC,D3DCMP_LESSEQUAL},{D3DRS_ALPHATESTENABLE,0},{D3DRS_MULTISAMPLEANTIALIAS,1},{D3DRS_DITHERENABLE,1},
        {D3DRS_SCISSORTESTENABLE,0},{D3DRS_COLORWRITEENABLE,15},{D3DRS_SRCBLEND,D3DBLEND_SRCALPHA},{D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA}};
    for(auto& r:rs) d->SetRenderState(r.s,r.v);
    d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1);
    d->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_DIFFUSE);
    d->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
    d->SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_DIFFUSE);
    d->SetTextureStageState(1,D3DTSS_COLOROP,D3DTOP_DISABLE);
}
static BYTE oldPos, oldMouse[5];
static void writeMem(DWORD at,const void* src,size_t n){
    DWORD old; VirtualProtect((void*)at,n,PAGE_EXECUTE_READWRITE,&old);
    memcpy((void*)at,src,n); VirtualProtect((void*)at,n,old,&old);
    FlushInstructionCache(GetCurrentProcess(),(void*)at,n);
}
static void holdMouse(){
    BYTE ret=0xC3, nop[5]={0x90,0x90,0x90,0x90,0x90};
    if(*(BYTE*)0x6194A0!=ret) writeMem(0x6194A0,&ret,1);
    if(*(BYTE*)0x541DD7!=0x90) writeMem(0x541DD7,nop,5);
    ClipCursor(NULL);
}

// ---------- MENU ----------
static float K=1, OX=0, OY=0;          // skala dan posisi kanvas 900x520
static float cx=450, cy=260;           // kursor virtual (koordinat kanvas)
static int drag=0; static bool click=false, hold=false;
static void setMenu(bool on){
    if(on==menu) return;
    menu=on; drag=0;
    if(on){
        oldPos=*(BYTE*)0x6194A0; memcpy(oldMouse,(void*)0x541DD7,5);
        BYTE zero[20]={0}; holdMouse(); writeMem(0xB73418,zero,20);
        cx=450; cy=260;
        HWND w=GetForegroundWindow(); RECT rc; GetClientRect(w,&rc);
        POINT c={rc.right/2,rc.bottom/2}; ClientToScreen(w,&c); SetCursorPos(c.x,c.y);
    } else {
        writeMem(0x6194A0,&oldPos,1); writeMem(0x541DD7,oldMouse,5);
        saveCfg();
    }
}
// gerakan mouse dibaca sebagai selisih dari tengah jendela
static void moveCursor(){
    HWND w=GetForegroundWindow(); RECT rc; GetClientRect(w,&rc);
    POINT c={rc.right/2,rc.bottom/2}; ClientToScreen(w,&c);
    POINT p; if(!GetCursorPos(&p)) return;
    cx+=(p.x-c.x)/K; cy+=(p.y-c.y)/K; SetCursorPos(c.x,c.y);
    if(cx<0)cx=0; if(cx>899)cx=899; if(cy<0)cy=0; if(cy>519)cy=519;
}
static void rect(IDirect3DDevice9* d,float x,float y,float w,float h,DWORD c,DWORD c2=0){
    if(!c2) c2=c;
    float a=OX+x*K, b=OY+y*K, e=a+w*K, f=b+h*K;
    V2 q[4]={{a,b,0,1,c},{e,b,0,1,c2},{a,f,0,1,c},{e,f,0,1,c2}};
    d->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE);
    d->SetRenderState(D3DRS_ZENABLE,FALSE);
    d->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
    d->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,q,sizeof(V2));
}
static void text(const char* s,float x,float y,DWORD col){
    RECT rc={(LONG)(OX+x*K),(LONG)(OY+y*K),(LONG)(OX+x*K)+600,(LONG)(OY+y*K)+60};
    font->DrawTextA(NULL,s,-1,&rc,DT_NOCLIP,col);
}
static bool over(float x,float y,float w,float h){ return cx>=x&&cx<x+w&&cy>=y&&cy<y+h; }
static bool hit(float x,float y,float w,float h){ return click&&over(x,y,w,h); }
static bool makeFont(IDirect3DDevice9* d){
    int h=(int)(17*K); if(font&&h==fontH) return true;
    if(font){ font->Release(); font=nullptr; }
    for(int v=43;v>=24&&!font;v--){
        char n[32]; sprintf(n,"d3dx9_%d.dll",v); HMODULE m=LoadLibraryA(n); if(!m) continue;
        typedef HRESULT (WINAPI *F)(IDirect3DDevice9*,INT,UINT,UINT,UINT,BOOL,DWORD,DWORD,DWORD,DWORD,LPCSTR,ID3DXFont**);
        F mk=(F)GetProcAddress(m,"D3DXCreateFontA");
        if(mk) mk(d,h,0,FW_BOLD,1,FALSE,DEFAULT_CHARSET,0,ANTIALIASED_QUALITY,0,"Segoe UI",&font);
    }
    fontH=h; return font!=nullptr;
}
// ---------- PRIMITIF ----------
static T3 operator+(T3 a,T3 b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
static T3 operator-(T3 a,T3 b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
static T3 operator*(T3 a,float k){return {a.x*k,a.y*k,a.z*k};}
static float len(T3 a){return sqrtf(a.x*a.x+a.y*a.y+a.z*a.z);}
static T3 norm(T3 a){float l=len(a); return l<1e-5f?T3{0,0,1}:a*(1/l);}
static T3 cross(T3 a,T3 b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static T3 bone(BYTE* ped,unsigned id){
    typedef void (__thiscall *F)(void*,T3*,unsigned,bool);
    T3 o={0,0,0}; ((F)0x5E4280)(ped,&o,id,true); return o;
}
static std::vector<V> buf; static T3 camR,camU,camF;
static DWORD argb(u32 rgb,float a){ a=a<0?0:a>1?1:a; return ((DWORD)(a*255)<<24)|(rgb&0xFFFFFF); }
static float rnd(int i){ u32 h=(u32)i*2654435761u; h^=h>>15; h*=2246822519u; h^=h>>13; return (h&0xFFFFFF)/16777216.0f; }
static void tri(T3 a,T3 b,T3 c,DWORD ca,DWORD cb,DWORD cc){
    buf.push_back({a.x,a.y,a.z,ca}); buf.push_back({b.x,b.y,b.z,cb}); buf.push_back({c.x,c.y,c.z,cc});
}
static void disc(T3 p,float R,u32 c,float a){
    T3 prev=p+camR*R;
    for(int i=1;i<=32;i++){
        float s=i*.19635f; T3 n=p+camR*(cosf(s)*R)+camU*(sinf(s)*R);
        tri(p,prev,n,argb(c,a),argb(c,0),argb(c,0)); prev=n;
    }
}
static void dot(T3 p,float R,u32 c,float a){          // pendar lembut berlapis + inti putih
    disc(p,R*3.2f,c,a*.10f); disc(p,R*1.8f,c,a*.30f); disc(p,R,c,a); disc(p,R*.4f,0xFFFFFF,a*.9f);
}
static void line(T3 a,T3 b,float w,u32 c,float al){   // neon 4 lapis
    T3 s=norm(cross(b-a,camF));
    const float W[4]={4.2f,2.2f,1.0f,.30f}, A[4]={.08f,.22f,.80f,.95f};
    for(int pass=0;pass<4;pass++){
        DWORD m=argb(pass==3?0xFFFFFF:c,al*A[pass]), e=argb(c,0);
        for(int sg=-1;sg<=1;sg+=2){ T3 o=s*(w*W[pass]*sg); tri(a,b,b+o,m,m,e); tri(a,b+o,a+o,m,e,e); }
    }
}
static void ring(T3 c,float R,float w,u32 col,float a,float rot=0,int n=128){
    for(int i=0;i<n;i++){
        float s=rot+i*6.283185f/n, t=rot+(i+1)*6.283185f/n;
        line(c+T3{cosf(s)*R,sinf(s)*R,0}, c+T3{cosf(t)*R,sinf(t)*R,0}, w,col,a);
    }
}
static void flushBuf(IDirect3DDevice9* d,bool additive){
    if(buf.empty()) return;
    D3DMATRIX id={}; id._11=id._22=id._33=id._44=1;
    states(d); d->SetTransform(D3DTS_WORLD,&id);
    d->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE); d->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
    d->SetRenderState(D3DRS_DESTBLEND,additive?D3DBLEND_ONE:D3DBLEND_INVSRCALPHA);
    for(size_t i=0;i<buf.size();i+=30000){
        size_t n=buf.size()-i; if(n>30000) n=30000;
        d->DrawPrimitiveUP(D3DPT_TRIANGLELIST,(UINT)(n/3),&buf[i],sizeof(V));
    }
    buf.clear(); d->SetRenderState(D3DRS_ZWRITEENABLE,TRUE);
}
static void camera(IDirect3DDevice9* d){
    D3DMATRIX v; d->GetTransform(D3DTS_VIEW,&v);
    camR={v._11,v._21,v._31}; camU={v._12,v._22,v._32}; camF={v._13,v._23,v._33};
}
// ---------- KILL FX ----------  g = titik di tanah, p = 0..1, t = detik
static void killFx(int type,T3 g,float p,float t,float S){
    float a=p>.7f?(1-p)/.3f:1, grow=p<.08f?.75f+p*3.125f:1;
    u32 c0=COL[color][0], c1=COL[color][1];
    auto at=[&](float x,float y,float z){ return g+T3{x*S,y*S,z*S}; };
    auto L=[&](T3 x,T3 y,float w,u32 c,float al){ line(x,y,w*S,c,al); };
    auto D=[&](T3 x,float r,u32 c,float al){ dot(x,r*S,c,al); };
    auto R=[&](float z,float r,u32 c,float al,float rot){ ring(at(0,0,z),r*S,.035f*S,c,al,rot); };
    {   // kilatan, gelombang kejut, pilar cahaya, percikan, serpihan naik
        float f=p<.18f?1-p/.18f:0, q=p<.35f?p/.35f:1, o=1-(1-q)*(1-q)*(1-q);
        if(f>0) D(at(0,0,1),1.5f*(1.3f-f),0xFFFFFF,f);
        R(.05f,.3f+2.6f*o,c0,(1-q)*a,0); R(.07f,.2f+1.9f*o,0xFFFFFF,(1-q)*.7f,0);
        L(at(0,0,0),at(0,0,4.5f*o),.09f*(1-p),c1,a*.55f);
        D(at(0,0,.06f),.9f,c0,a*.35f);
        for(int i=0;i<60&&t<1.1f;i++){
            float an=rnd(i+300)*6.283f, v=1.2f+2.6f*rnd(i+400), vz=1.5f+3.5f*rnd(i+500);
            auto pos=[&](float u){ float z=1+vz*u-4.9f*u*u; return at(cosf(an)*v*u,sinf(an)*v*u,z<0?0:z); };
            L(pos(t>.07f?t-.07f:0),pos(t),.014f,i&1?c0:0xFFD080,1-t/1.1f);
        }
        for(int i=0;i<70;i++){
            float k=fmodf(rnd(i+600)+t*.45f,1), an=rnd(i+700)*6.283f+t*1.5f, r=.15f+.8f*rnd(i+800);
            D(at(cosf(an)*r,sinf(an)*r,k*2.8f),.022f,i&1?c0:c1,a*sinf(3.14159f*k));
        }
    }
    switch(type){
    case 0: R(.03f,1.5f*grow,c0,a,0); R(.03f,.9f*grow,c1,a,t);
        for(int i=0;i<24;i++){ float q=i*.2618f+t*.6f, h=1+2*rnd(i); L(at(0,0,.9f),at(cosf(q)*1.6f*grow,sinf(q)*1.6f*grow,h),.03f,i&1?c0:c1,a*.8f); }
        L(at(0,0,0),at(0,0,5*grow),.18f,c0,a); D(at(0,0,.9f),.8f,c0,a*.7f); break;
    case 1: { T3 top=at(0,0,.4f+2.0f*grow);
        for(int i=0;i<4;i++){ float q=i*1.5708f+t, r=q+1.5708f; T3 x=at(cosf(q)*1.1f,sinf(q)*1.1f,.1f), y=at(cosf(r)*1.1f,sinf(r)*1.1f,.1f);
            tri(x,y,top,argb(0xFFA000,a*.25f),argb(0xFFA000,a*.25f),argb(0xFFF0A0,a*.55f)); L(x,y,.04f,0xFFC020,a); L(x,top,.04f,0xFFC020,a); }
        D(top,.45f,0xFFE080,a); L(top,top+T3{0,0,2*S},.06f,0xFFE080,a); R(.03f,1.5f,0xFFC020,a*.7f,-t); } break;
    case 2: { float h=.75f, z=1.0f;
        for(int n=0;n<2;n++){ float s=h*(n?.55f:1)*grow, q0=t*(n?-2:1.2f); T3 v[8];
            for(int i=0;i<8;i++){ float q=q0+(i&3)*1.5708f; v[i]=at(cosf(q)*s,sinf(q)*s,z+(i<4?-s*.7f:s*.7f)); }
            for(int i=0;i<4;i++){ L(v[i],v[(i+1)&3],.04f,n?c0:c1,a); L(v[i+4],v[((i+1)&3)+4],.04f,n?c0:c1,a); L(v[i],v[i+4],.04f,n?c0:c1,a); } }
        D(at(0,0,z),.7f,c1,a*.5f); R(.03f,1.2f,c1,a,t); } break;
    case 3: { float z=.5f+2.8f*p;
        D(at(0,0,z+.75f),.22f,0xE8F4FF,a); L(at(0,0,z),at(0,0,z+.55f),.22f,0x90C8FF,a*.7f);
        for(int s=-1;s<=1;s+=2){ L(at(0,0,z+.45f),at(s*.6f,0,z+.15f+.2f*sinf(t*5)),.09f,0x90C8FF,a*.7f); L(at(0,0,z),at(s*.18f,0,z-.6f),.08f,0x90C8FF,a*.5f); }
        ring(at(0,0,z+1.1f),.22f*S,.02f*S,0xFFE890,a); for(int i=0;i<60;i++) D(at((rnd(i)-.5f)*1.2f,(rnd(i+99)-.5f)*1.2f,fmodf(rnd(i+7)*3+t,3)),.045f,0xC0E0FF,a*.8f); } break;
    case 4: { T3 c=at(0,0,1.8f); float r=.75f*grow;
        D(c,r*2.2f,0xFF5010,a*.6f);
        for(int i=0;i<48;i++){ float q=i*.1309f, s=q+.1309f, j=1.25f+.4f*rnd(i+(int)(t*8));
            T3 x=c+(camR*cosf(q)+camU*sinf(q))*(r*S), y=c+(camR*cosf(s)+camU*sinf(s))*(r*S);
            L(x,y,.07f,0xFFB040,a); L(x,c+(camR*cosf(q)+camU*sinf(q))*(r*j*S),.025f,0xFF6020,a*.7f); }
        R(.03f,1.6f,0xFF6020,a*.6f,t); } break;
    case 5: { float z=.6f+2.0f*p, flap=sinf(t*7)*.45f;
        D(at(0,0,z),.45f,0xFFC040,a);
        for(int s=-1;s<=1;s+=2) for(int i=0;i<9;i++){ float k=i/8.0f; T3 base=at(s*(.15f+1.5f*k),0,z+flap*k+.35f*sinf(k*3.14f));
            L(at(0,0,z),base,.035f,0xFF7010,a*.6f); L(base,base+T3{s*.15f*S,0,-(.7f-.3f*k)*S},.08f,i&1?0xFF3000:0xFFA020,a); }
        for(int i=0;i<90;i++){ float k=fmodf(rnd(i)+t*.8f,1); D(at((rnd(i+1)-.5f)*k,(rnd(i+2)-.5f)*k,z-k*1.6f),.09f*(1-k),0xFF8010,a); } } break;
    case 6: { int seed=(int)(t*12);
        for(int b=0;b<5;b++){ T3 prev=at((rnd(seed+b)-.5f)*1.5f,(rnd(seed+b+31)-.5f)*1.5f,6);
            for(int i=1;i<=8;i++){ float k=1-i/8.0f; T3 n=at((rnd(seed*7+b*11+i)-.5f)*1.4f*k,(rnd(seed*13+b*5+i)-.5f)*1.4f*k,6*k); L(prev,n,.07f,b&1?0x40A0FF:0xA070FF,a); prev=n; } }
        D(at(0,0,.2f),1.3f,0x60B0FF,a*.8f); R(.03f,2*fmodf(t*2,1),0x80C0FF,a,0); } break;
    case 7: for(int i=0;i<220;i++){ float k=fmodf(rnd(i)+t*.35f,1), q=rnd(i+5)*6.283f+t*(2-rnd(i+9)), r=.3f+1.4f*rnd(i+3)*grow;
            T3 x=at(cosf(q)*r,sinf(q)*r,k*2.8f); D(x,.07f,i%5?0xFF70B8:0xFFFFFF,a); L(x,x+T3{cosf(q+1.6f)*.1f*S,sinf(q+1.6f)*.1f*S,.04f*S},.03f,0xFF90C8,a*.7f); }
        R(.03f,1.4f*grow,0xFF70B8,a,t); break;
    case 8: for(int i=0;i<7;i++){ float k=fmodf(i/7.0f+t*.6f,1); R(.05f+i*.01f,1.8f*(1-k)*grow,i&1?c0:c1,a*k,t); }
        for(int i=0;i<140;i++){ float k=fmodf(rnd(i)+t*.7f,1), q=rnd(i+2)*6.283f+k*6; D(at(cosf(q)*1.7f*(1-k),sinf(q)*1.7f*(1-k),.1f+k*k*2.2f),.06f,c0,a); }
        L(at(0,0,0),at(0,0,2.5f*grow),.3f,c0,a*.5f); break;
    case 9: for(int j=0;j<4;j++){ T3 prev=at(0,0,0);
            for(int i=1;i<=50;i++){ float k=i/50.0f, q=j*1.5708f+k*14-t*9, r=.2f+1.1f*k; T3 n=at(cosf(q)*r,sinf(q)*r,k*3.4f*grow); L(prev,n,.05f,j&1?c1:0xD0E8FF,a*(1-k*.5f)); prev=n; } } break;
    case 10: { float z=1.4f*grow;
        L(at(0,0,0),at(0,0,z),.16f,0x90A0C0,a); L(at(-.5f,0,z*.7f),at(.5f,0,z*.7f),.16f,0x90A0C0,a);
        for(int i=0;i<70;i++){ float k=fmodf(rnd(i)+t*.4f,1); D(at((rnd(i+1)-.5f)*1.8f,(rnd(i+2)-.5f)*1.8f,k*1.8f),.05f,0x60FFB0,a*(1-k)); }
        R(.03f,1.2f,0x40E890,a,0); } break;
    case 12: { float r=.3f+2.6f*(1-(1-p)*(1-p)); T3 c=at(0,0,1.1f); D(c,1.3f*(1-p),0xFFF4C0,a); 
        for(int i=0;i<160;i++){ float q=rnd(i)*6.283f, z=rnd(i+1)*2-1, m=sqrtf(1-z*z); T3 n=c+T3{cosf(q)*m,sinf(q)*m,z}*(r*S); L(c+(n-c)*.86f,n,.02f,i&1?c0:0xFFC050,a); }
        R(1.1f,r*1.2f,c1,a,0); } break;
    case 13: for(int i=0;i<12;i++){ float k=t*1.6f-rnd(i)*.8f; if(k<0) k=0; if(k>1) k=fmodf(k,1);
        T3 e=at((rnd(i+3)-.5f)*3,(rnd(i+4)-.5f)*3,0), h=e+T3{1.6f*S,0,5*S}*(1-k); L(h,h+T3{.35f*S,0,1.1f*S},.09f,0xFF7020,a); D(h,.16f,0xFFD080,a); } R(.03f,1.8f*grow,0xFF6020,a,t); break;
    case 14: for(int i=0;i<30;i++){ float q=i*.2094f, h=(.6f+1.6f*rnd(i))*grow, r=.3f+rnd(i+1);
        T3 b=at(cosf(q)*r*.4f,sinf(q)*r*.4f,0), tip=at(cosf(q)*r,sinf(q)*r,h); L(b,tip,.08f,0x70D8FF,a*.8f); L(b,tip,.02f,0xFFFFFF,a); }
        for(int i=0;i<80;i++) D(at((rnd(i+40)-.5f)*2.5f,(rnd(i+41)-.5f)*2.5f,fmodf(rnd(i+42)*3-t*.6f+9,3)),.025f,0xE0F8FF,a); break;
    case 15: for(int j=0;j<2;j++){ T3 prev=at(0,0,0); float head=t*1.8f; if(head>1) head=1;
        for(int i=1;i<=60;i++){ float k=i/60.0f*head, q=k*11+j*3.14f+t*3; T3 n=at(cosf(q)*(.9f-.4f*k),sinf(q)*(.9f-.4f*k),k*3.6f); L(prev,n,.05f+.12f*i/60.0f,j?c1:0xFFB020,a); prev=n; } D(prev,.3f,0xFFF0A0,a); } break;
    case 16: for(int i=0;i<34;i++){ float k=.15f+t*(.3f+.3f*rnd(i)), q=rnd(i+2)*6.283f+t, r=.2f+k*1.3f, f=fabsf(sinf(t*14+i))*.14f+.03f;
        T3 c=at(cosf(q)*r,sinf(q)*r,.4f+k*1.8f+rnd(i+5)); for(int m=-1;m<=1;m+=2){ T3 w=c+camR*(m*f*S)+camU*(.09f*S); L(c,w,.04f,i&1?c0:c1,a); D(w,.055f,i&1?c0:c1,a); } } break;
    case 17: for(int i=0;i<8;i++){ float q=i*.785f, k=t*3.5f-i*.12f; if(k>1) k=1; if(k<0) continue;
        T3 b=at(cosf(q)*1.2f,sinf(q)*1.2f,4*(1-k)), top=b+T3{0,0,1.7f*S}; L(b,top,.06f,0xC0E8FF,a); L(b+camR*(-.22f*S)+T3{0,0,1.3f*S},b+camR*(.22f*S)+T3{0,0,1.3f*S},.04f,0xFFD060,a); } R(.03f,1.3f*grow,0xC0E8FF,a,0); break;
    case 18: for(int b=0;b<4;b++){ float u=fmodf(t+b*.23f,1); T3 c=at((rnd(b)-.5f)*2.4f,(rnd(b+9)-.5f)*2.4f,1.6f+1.6f*rnd(b+5)); u32 col=b&1?c0:(b?0xFFD040:0xFF4080);
        for(int i=0;i<60;i++){ float q=rnd(i+b*70)*6.283f, z=rnd(i+b*70+1)*2-1, m=sqrtf(1-z*z), r=1.2f*(1-(1-u)*(1-u)); T3 n=c+T3{cosf(q)*m*r,sinf(q)*m*r,z*r-u*u*.6f}*S; D(n,.03f,col,a*(1-u)); } } break;
    case 19: for(int i=0;i<34;i++){ float q=i*.62f, r=.3f+1.2f*rnd(i), h=4-fmodf(t*(2+2*rnd(i+1))+rnd(i+2)*4,4);
        for(int m=0;m<6;m++){ T3 x=at(cosf(q)*r,sinf(q)*r,h+m*.16f); L(x,x+T3{0,0,.09f*S},.025f,m?0x20E060:0xE0FFE0,a*(1-m/6.0f)); } } break;
    case 20: { float r=(.5f+1.2f*(1-(1-p)*(1-p)))*S; T3 c=at(0,0,1.5f);
        for(int i=0;i<90;i++){ float q=i*.0698f, x=powf(sinf(q),3), y=(13*cosf(q)-5*cosf(2*q)-2*cosf(3*q)-cosf(4*q))/16; T3 n=c+camR*(x*r)+camU*(y*r); D(n,.07f,0xFF3878,a); D(c+(n-c)*.6f,.04f,0xFFA0C0,a); } } break;
    case 21: { int seed=(int)(t*18); T3 first={0,0,0}, prev={0,0,0};
        for(int i=0;i<=7;i++){ float q=i*.8976f+t; T3 n=i==7?first:at(cosf(q)*1.5f,sinf(q)*1.5f,.3f+1.6f*rnd(seed+i));
            if(!i) first=n; else { T3 m=(prev+n)*.5f+T3{0,0,(rnd(seed*3+i)-.5f)*S}; L(prev,m,.05f,0x80B0FF,a); L(m,n,.05f,0x80B0FF,a); L(at(0,0,1),n,.02f,0xD0A0FF,a); } D(n,.12f,c1,a); prev=n; } } break;
    default: { T3 c=at(0,0,1.1f); float r=p<.75f?1.2f*grow*(1-p*.6f):(p-.75f)*9;
        for(int j=0;j<3;j++) for(int i=0;i<40;i++){ float k=i/40.0f, q=j*2.094f+k*5-t*7;
            D(c+(camR*(cosf(q)*r*(1-k*.8f))+camU*(sinf(q)*r*(1-k*.8f)*.45f))*S,.11f*(1-k*.5f),i&1?c0:c1,a); }
        D(c,p<.75f?.35f:2.2f*(1-p)*4,p<.75f?c1:0xFFFFFF,a); R(.03f,3*p,c0,a,0); } }
}
// ---------- FINISHER: salinan tubuh korban ----------
enum { NB=16 };
static const unsigned BID[NB]={2,3,5,8,22,23,24,32,33,34,41,42,43,51,52,53};
static const T3 POSE[NB]={{0,0,.95f},{0,0,1.15f},{0,0,1.5f},{0,0,1.68f},{.2f,0,1.42f},{.34f,0,1.14f},{.4f,0,.86f},{-.2f,0,1.42f},{-.34f,0,1.14f},{-.4f,0,.86f},
    {-.11f,0,.92f},{-.13f,0,.5f},{-.14f,0,.08f},{.11f,0,.92f},{.13f,0,.5f},{.14f,0,.08f}};
static const int LIMB[15][2]={{0,1},{1,2},{2,3},{2,4},{4,5},{5,6},{2,7},{7,8},{8,9},{0,10},{10,11},{11,12},{0,13},{13,14},{14,15}};
static void finisher(int type,T3 g,const T3* b,float p,float t){
    float a=p>.7f?(1-p)/.3f:1; if(a<0) a=0;
    const u32 FC[NFIN]={0x30FF90,0xFFE8B0,COL[color][0],0x80B0FF,0x90E8FF,0xFF6010}; u32 c=FC[type];
    float rise=type==0?p*1.6f:type==1?p*2.4f:0;
    auto P=[&](int i){ T3 v=g+b[i]+T3{0,0,rise};
        if(type==2){ float k=p*p*2.2f; v=v+T3{(rnd(i+11)-.5f)*k,(rnd(i+12)-.5f)*k,(rnd(i+13)-.2f)*k}; }
        if(type==3){ int s=(int)(t*30); v=v+T3{(rnd(s+i)-.5f)*.12f,(rnd(s+i+50)-.5f)*.12f,0}; }
        return v; };
    for(int l=0;l<15;l++){ T3 x=P(LIMB[l][0]), y=P(LIMB[l][1]); float w=l<2?.11f:.06f;
        line(x,y,w,c,a*.55f);
        for(int i=0;i<14;i++){ int k=l*20+i; float u=rnd(k); T3 q=x+(y-x)*u+T3{(rnd(k+1)-.5f)*w*2,(rnd(k+2)-.5f)*w*2,(rnd(k+3)-.5f)*w};
            if(type==2) q=q+T3{(rnd(k+4)-.5f),(rnd(k+5)-.5f),rnd(k+6)}*(p*1.8f);
            if(type==5) q.z+=fmodf(t*.9f+rnd(k+7),1)*.5f;
            dot(q,.018f,type==5&&i&1?0xFFC030:c,a); } }
    dot(P(3),.13f,c,a*.8f);
    if(type==1){ ring(P(3)+T3{0,0,.28f},.2f,.02f,0xFFE060,a);
        for(int s=-1;s<=1;s+=2) for(int i=0;i<14;i++){ float k=i/13.0f; T3 root=P(2)+T3{0,-.1f,-.15f}, tip=root+camR*(s*(.25f+1.3f*k))+T3{0,0,.2f+.6f*sinf(k*2.7f)+sinf(t*6)*.25f*k};
            line(root,tip,.02f,0xFFFFFF,a*.5f); line(tip,tip+T3{0,0,-(.75f-.3f*k)},.05f,i&1?0xFFF0D0:0xFFFFFF,a*.85f); } }
    if(type==3){ int s=(int)(t*20); for(int i=0;i<10;i++){ T3 x=P((int)(rnd(s+i)*NB)), y=P((int)(rnd(s+i+30)*NB)), m=(x+y)*.5f+camR*((rnd(s+i+9)-.5f)*.7f); line(x,m,.015f,0xFFFFFF,a); line(m,y,.015f,0xA0C0FF,a); } }
    if(type==4) for(int i=0;i<26;i++){ T3 x=P(i%NB), d={rnd(i+60)-.5f,rnd(i+61)-.5f,rnd(i+62)-.3f}; line(x,x+d*.55f,.035f,0xC8F4FF,a); }
}
// ---------- AURA TAMBAHAN ----------
static void auraExtra(int n,T3 pv,T3 mid,T3 head,T3 rt,T3 up,T3 fw,float t){
    u32 c0=COL[color][0], c1=COL[color][1];
    T3 foot=pv+T3{0,0,-.95f};
    if(n==8) for(int i=0;i<150;i++){ float k=fmodf(rnd(i)+t*.8f,1), q=rnd(i+1)*6.283f+k*2, r=(.55f-.3f*k)*(.6f+.4f*rnd(i+2)); T3 x=foot+T3{cosf(q)*r,sinf(q)*r,k*2.1f}; line(x,x+T3{0,0,.2f*(1-k)},.04f*(1-k),k<.4f?0xFFD040:0xFF4010,.8f*(1-k)); }
    if(n==9){ for(int i=0;i<110;i++){ float k=fmodf(rnd(i)+t*.2f,1), q=rnd(i+1)*6.283f+t*2, r=.4f+.6f*rnd(i+2); dot(foot+T3{cosf(q)*r,sinf(q)*r,k*2.2f},.018f,0xC0F0FF,sinf(k*3.14f)); } ring(foot+T3{0,0,.05f},.8f,.025f,0x80E0FF,.8f,t); }
    if(n==10){ int s=(int)(t*14); for(int j=0;j<5;j++){ T3 prev=foot; float q=rnd(s+j)*6.283f; for(int i=1;i<=7;i++){ T3 x=foot+T3{cosf(q+i*.5f)*(.45f+.35f*rnd(s*5+j*9+i)),sinf(q+i*.5f)*(.45f+.35f*rnd(s*3+j+i*7)),i*.3f}; line(prev,x,.018f,j&1?0x80C0FF:0xC090FF,.9f); prev=x; } } }
    if(n==11) for(int i=0;i<12;i++){ float q=t*(.6f+rnd(i))+i*.52f, f=fabsf(sinf(t*12+i))*.1f+.025f; T3 x=pv+T3{cosf(q)*.9f,sinf(q)*.9f,(rnd(i+3)-.5f)*1.6f+sinf(t*2+i)*.15f};
        for(int m=-1;m<=1;m+=2){ T3 w=x+camR*(m*f)+camU*.07f; line(x,w,.025f,i&1?c0:c1,.9f); dot(w,.035f,i&1?c0:c1,.9f); } }
    if(n==12) for(int i=0;i<5;i++){ float q=t*(1.4f-.15f*i)+i*1.26f, r=.7f+.12f*i; T3 prev={0,0,0};
        for(int k=0;k<16;k++){ float u=q-k*.09f; T3 x=mid+T3{cosf(u)*r,sinf(u)*r,sinf(u+i)*.35f}; if(k) line(prev,x,.02f,c1,.6f*(1-k/16.0f)); else dot(x,.09f,i&1?c0:c1,1); prev=x; } }
    if(n==13||n==14) for(int s=-1;s<=1;s+=2){ float flap=sinf(t*2.5f)*.18f; T3 root=mid-fw*.18f, prev=root;
        for(int i=0;i<22;i++){ float k=i/21.0f; T3 bn=root+rt*(s*(.12f+1.35f*k))+up*(.15f+.65f*sinf(k*2.5f)+flap*k)-fw*(.25f*k);
            line(prev,bn,.04f,n==13?0xFFF4E0:0xFF2030,.9f); prev=bn;
            if(n==13){ for(int m=0;m<2;m++){ float l=(.8f-.25f*k)*(m?.55f:1); line(bn,bn-up*l+rt*(s*.15f*k),.045f,m?0xFFFFFF:0xD8E8FF,.65f); } }
            else if(i%4==1){ T3 e=bn-up*(.95f-.3f*k)+rt*(s*.1f); line(bn,e,.02f,0xFF3040,.9f); tri(root,bn,e,argb(0x900018,.45f),argb(0xFF2030,.4f),argb(0x400010,.1f)); } } }
    if(n==15){ T3 h=head+T3{0,0,.3f+sinf(t*2)*.03f}; ring(h,.23f,.028f,0xFFE060,1,t); ring(h,.31f,.008f,0xFFFFFF,.6f,-t); for(int i=0;i<20;i++){ float q=i*.314f+t*.5f; line(h+T3{cosf(q)*.34f,sinf(q)*.34f,0},h+T3{cosf(q)*.46f,sinf(q)*.46f,0},.008f,0xFFD040,.7f); } }
}
static void fist(int n,T3 h,float t){
    const u32 c[NFIST]={0xFF5010,0x70A0FF,0x90E8FF,0}; u32 col=n==3?COL[color][0]:c[n];
    dot(h,.07f,col,.75f);
    if(n==0) for(int i=0;i<45;i++){ float k=fmodf(rnd(i)+t*1.6f,1); dot(h+T3{(rnd(i+1)-.5f)*.18f*(1-k),(rnd(i+2)-.5f)*.18f*(1-k),k*.38f},.03f*(1-k),k<.35f?0xFFE060:col,1-k); }
    if(n==1){ int s=(int)(t*18); for(int j=0;j<6;j++){ T3 m=h+T3{rnd(s+j)-.5f,rnd(s+j+20)-.5f,rnd(s+j+40)-.5f}*.28f, e=h+T3{rnd(s+j+60)-.5f,rnd(s+j+80)-.5f,rnd(s+j+90)-.5f}*.5f; line(h,m,.01f,0xFFFFFF,1); line(m,e,.008f,col,.9f); } }
    if(n==2) for(int i=0;i<10;i++){ T3 d=norm({rnd(i+1)-.5f,rnd(i+2)-.5f,rnd(i+3)-.5f}); line(h,h+d*(.17f+.05f*sinf(t*4+i)),.018f,col,.9f); }
    if(n==3) for(int j=0;j<3;j++) for(int i=0;i<14;i++){ float q=t*5+j*2.1f-i*.14f; dot(h+camR*(cosf(q)*.16f)+camU*(sinf(q)*.16f*(j==1?1:.45f)),.018f*(1-i/14.0f),j&1?COL[color][1]:col,1-i/14.0f); }
}
#include "tambahan.h"
static void flushSolid(IDirect3DDevice9* d){
    if(sol.empty()) return;
    D3DMATRIX id={}; id._11=id._22=id._33=id._44=1;
    states(d); d->SetTransform(D3DTS_WORLD,&id);
    d->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE); d->SetRenderState(D3DRS_ZWRITEENABLE,TRUE);
    for(size_t i=0;i<sol.size();i+=30000){
        size_t n=sol.size()-i; if(n>30000) n=30000;
        d->DrawPrimitiveUP(D3DPT_TRIANGLELIST,(UINT)(n/3),&sol[i],sizeof(V));
    }
    sol.clear();
}
// ---------- FX SENJATA (mengelilingi model senjata asli GTA) ----------
static int weaponClass(int id){
    if(id>=22&&id<=24) return 0;
    if(id==28||id==29||id==32) return 1;
    if(id>=25&&id<=27) return 2;
    if(id==30||id==31||(id>=35&&id<=38)) return 3;
    if(id==33||id==34) return 4;
    if(id>=2&&id<=9) return 5;
    return (id>=1&&id<=46)?6:-1;
}
// o = pangkal, f = arah laras, r/u = dua arah tegak lurus, L = panjang
static void gunFx(int n,T3 o,T3 f,T3 r,T3 u,float L,float R,float t){
    if(n<=0) return;
    static const u32 A[NGUN]={0xFF4A08,0x60D8FF,0x6090FF,0x20F0FF,0x8040FF,0xFF60B0,0x50FF30,0xFFB818,0x7010D0,0xFF0040,0x1890FF};
    static const u32 B[NGUN]={0xFFC030,0xE8FBFF,0xD0E8FF,0xFF30E0,0x30A0FF,0xFFD8EC,0xC8FF40,0xFFF0A0,0xE040FF,0x00FFB0,0xA0F0FF};
    u32 a=A[n-1], b=B[n-1];
    if(n==10){ const u32 P[6]={0xFF2040,0xFF9010,0xFFE820,0x20F060,0x20C0FF,0xA040FF}; int k=(int)(t*4); a=P[k%6]; b=P[(k+2)%6]; }
    auto at=[&](float k,float q,float rad){ return o+f*(L*k)+r*(cosf(q)*rad)+u*(sinf(q)*rad); };
    for(int i=0;i<6;i++){ float q=i*1.0472f+t*.6f; T3 prev=at(0,q,R*.6f);          // selubung energi
        for(int k=1;k<=10;k++){ float x=k/10.0f; T3 p=at(x,q,R*(.6f+.12f*sinf(x*14-t*6+i))); line(prev,p,.006f*gunSize,i&1?a:b,.28f); prev=p; } }
    for(int h=0;h<2;h++){ T3 prev=at(0,h*3.14f-t*5,R);                             // spiral ganda
        for(int k=1;k<=48;k++){ float x=k/48.0f; T3 p=at(x,x*16+h*3.14f-t*5,R*(1+.15f*sinf(t*3+k))); line(prev,p,.005f*gunSize,h?b:a,.75f*sinf(3.1f*x+.02f)); prev=p; } }
    for(int k=0;k<5;k++) dot(o+f*(L*(k+.5f)/5),R*.65f,a,.16f+.05f*sinf(t*5+k));
    for(int i=0;i<46;i++){
        float life=fmodf(rnd(i)+t*(.5f+rnd(i+1)),1), x=rnd(i+2), q=rnd(i+3)*6.283f+t*2, al=sinf(3.14159f*life);
        T3 p=at(x,q,R*(.8f+life));
        if(n==1||n==8){ p.z+=life*.22f; line(p,p+T3{0,0,.05f*(1-life)},.007f*(1-life),life<.4f?b:a,al); }
        else if(n==2){ T3 d=norm(p-(o+f*(L*x))); if(i<22) line(at(x,q,R*.5f),at(x,q,R*.5f)+d*(.05f+.05f*rnd(i+4)),.009f,i&1?a:b,.9f); else { p.z-=life*.25f; dot(p,.006f,b,al); } }
        else if(n==6){ p.z-=life*.3f; line(p-camR*.014f,p+camR*.014f,.008f,i&1?a:b,al); }
        else if(n==7){ p.z-=life*.28f; dot(p,.008f*(1-life*.5f),a,al); }
        else if(n==9){ T3 in=at(x,q+life*4,R*2.4f*(1-life)); line(in,at(x,q+life*4+.35f,R*2.4f*(1-life)),.004f,i&1?a:b,al); }
        else dot(p,.005f+.004f*rnd(i+5),i&1?a:b,al);
    }
    if(n==3){ int s=(int)(t*20); for(int j=0;j<5;j++){ T3 prev=at(rnd(s+j),rnd(s+j+9)*6.283f,R*.7f);
        for(int k=1;k<=5;k++){ T3 p=at(rnd(s*3+j*7+k),rnd(s*5+j*11+k)*6.283f,R*(.8f+rnd(s+k+j)*.9f)); line(prev,p,.004f,b,.95f); prev=p; } } }
    if(n==11){                                   // selubung kristal menyala seperti di video
        for(int i=0;i<10;i++){ float q=i*.628f; line(at(0,q,R*.35f),at(1,q,R*.35f),.022f*gunSize,a,.22f); }
        line(o,o+f*L,.04f*gunSize,a,.5f); line(o,o+f*L,.008f*gunSize,0xFFFFFF,.8f);
        for(int i=0;i<14;i++){ float x=rnd(i+90), q=rnd(i+91)*6.283f, tw=fabsf(sinf(t*5+i)); T3 p=at(x,q,R*.9f);
            line(p-camR*(.03f*tw),p+camR*(.03f*tw),.003f,b,tw); line(p-camU*(.03f*tw),p+camU*(.03f*tw),.003f,b,tw); } }
    dot(o+f*L,R*.8f,b,.55f+.25f*sinf(t*9));
}
static bool weaponFrame(BYTE* ped,T3& pos,T3& f,T3& r,T3& u){
    BYTE* obj=*(BYTE**)(ped+0x4F0); if(!obj) return false;
    BYTE* fr=*(BYTE**)(obj+4); if(!fr) return false;
    float* m=((float*(__cdecl*)(void*))0x7F0990)(fr);        // RwFrameGetLTM
    T3 ax[3]={{m[0],m[1],m[2]},{m[4],m[5],m[6]},{m[8],m[9],m[10]}};
    pos={m[12],m[13],m[14]};
    f=norm(ax[gunAxis]); r=norm(ax[(gunAxis+1)%3]); u=norm(ax[(gunAxis+2)%3]);
    return len(pos-bone(ped,25))<1.0f;
}
static void weaponFx(BYTE* ped,float t){
    seenId=0; seenModel=false;
    int slot=*(BYTE*)(ped+0x718); if(slot>12) return;
    int id=*(int*)(ped+0x5A0+slot*0x1C), c=weaponClass(id); if(c<0) return;
    seenId=id;
    T3 o,f,r,u; seenModel=weaponFrame(ped,o,f,r,u);
    if(!seenModel){                       // model tidak terbaca: ikuti tangan kanan
        o=bone(ped,25); f=norm(o-bone(ped,24));
        r=norm(cross(f,fabsf(f.z)>.95f?T3{1,0,0}:T3{0,0,1})); u=cross(r,f);
    }
    static const float LEN[NCLS]={.30f,.46f,.82f,.90f,1.15f,.80f,.55f};
    gunFx(gunSel[c],o-f*.06f,f,r,u,LEN[c]*gunLen,.085f*gunSize,t);
}
// ---------- ANIMASI SKIN KORBAN (skin asli, hanya tampilan di layar kita) ----------
struct Anim { bool on; BYTE* ped; int idx; BYTE flag; float m[16]; DWORD start; int type; };
static Anim anim={};
static BYTE* pedAt(int i,BYTE* flag){
    BYTE* pool=*(BYTE**)0xB74490; if(!pool) return nullptr;
    BYTE* obj=*(BYTE**)pool; BYTE* fl=*(BYTE**)(pool+4);
    if(!obj||!fl||i<0||i>=*(int*)(pool+8)||(fl[i]&0x80)) return nullptr;
    BYTE* ped=obj+i*0x7C4; if(!*(void**)(ped+0x14)||!*(void**)(ped+0x18)) return nullptr;
    if(flag) *flag=fl[i];
    return ped;
}
static void startAnim(int idx,int type){
    BYTE fl=0; BYTE* ped=pedAt(idx,&fl);
    if(!skinAnim||type<0||!ped||ped==*(BYTE**)0xB6F5F0) return;
    anim.on=true; anim.ped=ped; anim.idx=idx; anim.flag=fl; anim.type=type; anim.start=GetTickCount();
    memcpy(anim.m,*(float**)(ped+0x14),64);
}
static void stepAnim(){
    if(!anim.on) return;
    BYTE fl=0; BYTE* ped=pedAt(anim.idx,&fl);
    float t=(GetTickCount()-anim.start)/1000.0f, p=t/kDur;
    if(!ped||ped!=anim.ped||fl!=anim.flag){ anim.on=false; return; }
    if(p>=1){ memcpy(*(float**)(ped+0x14),anim.m,64); ((void(__thiscall*)(void*))0x532B00)(ped); anim.on=false; return; }
    float hp=*(float*)(ped+0x540); int st=*(int*)(ped+0x530);
    if(t>1.0f && hp>0 && st!=54 && st!=55){ anim.on=false; return; }   // sudah respawn
    float* m=*(float**)(ped+0x14); float e=1-(1-p)*(1-p), z=0, spin=0, jx=0;
    switch(anim.type){
        case 0: z=1.6f*e; spin=t*2; break;                 // arwah: melayang berputar
        case 1: z=2.6f*e; spin=t*1.2f; break;              // malaikat: naik
        case 2: z=-1.1f*p*p; spin=t*9*p; break;            // hancur: tenggelam
        case 3: z=.25f; jx=sinf(t*70)*.07f; break;         // petir: kejang
        case 4: z=.05f; break;                             // beku: diam
        default: z=.5f*e; spin=t*5; jx=sinf(t*40)*.04f; }  // terbakar
    float c=cosf(spin), s=sinf(spin);
    for(int k=0;k<3;k++){ float x=anim.m[k*4], y=anim.m[k*4+1]; m[k*4]=x*c-y*s; m[k*4+1]=x*s+y*c; m[k*4+2]=anim.m[k*4+2]; }
    m[12]=anim.m[12]+jx; m[13]=anim.m[13]; m[14]=anim.m[14]+z;
    typedef void (__thiscall *U)(void*);
    ((U)0x532B00)(ped); ((U)0x532B20)(ped);
}
struct Fx { T3 at; DWORD start; int type, fin; T3 b[NB]; };

static std::vector<Fx> fxs;
static void addFx(T3 g,int victim=-1,const T3* pose=nullptr){
    static int seq=0; seq++;
    Fx f; f.at=g; f.start=GetTickCount();
    f.type=randomFx?(int)(rnd(f.start+seq)*NKILL)%NKILL:killSel;
    f.fin=finOn?(randomFx?(int)(rnd(f.start+seq+7)*NFIN)%NFIN:finSel):-1;
    for(int i=0;i<NB;i++) f.b[i]=pose?pose[i]:POSE[i];
    startAnim(victim,f.fin);
    if(fxs.size()>=6) fxs.erase(fxs.begin());
    fxs.push_back(f);
}
static DWORD bannerAt=0;
// ---------- KILL DARI DAFTAR KILL SA-MP + TOMBOL MANUAL ----------
static T3 target; static int tIdx=-1; static BYTE tFlag=0; static DWORD targetAt=0, lastKill=0; static T3 lastKillPos;
static char myName[25]="", sampInfo[64]="SA-MP: belum terbaca";
static void killAt(T3 p,int victim=-1,const T3* pose=nullptr){
    DWORD now=GetTickCount();
    if(lastKill && now-lastKill<700u && len(p-lastKillPos)<1) return;   // jangan dobel
    lastKill=now; lastKillPos=p; addFx(p,victim,pose); kills++; bannerAt=now;
}
static bool pedPos(BYTE* ped,T3& o){
    if(!*(void**)(ped+0x14)) return false;
    T3 w=*(T3*)(*(BYTE**)(ped+0x14)+0x30); o={w.x,w.y,w.z-0.95f}; return true;
}
// sasaran = ped yang paling dekat dengan crosshair saat menembak / memukul
static T3 tPose[16]; static bool tHasPose=false;
static void trackTarget(IDirect3DDevice9* d,BYTE* me){
    if(menu || !((GetAsyncKeyState(VK_LBUTTON)|GetAsyncKeyState(VK_LCONTROL))&0x8000)) return;
    BYTE* pool=*(BYTE**)0xB74490; if(!pool) return;
    BYTE* obj=*(BYTE**)pool; BYTE* flags=*(BYTE**)(pool+4); int n=*(int*)(pool+8);
    if(!obj||!flags||n<=0) return; if(n>2048) n=2048;
    D3DMATRIX v,pr; d->GetTransform(D3DTS_VIEW,&v); d->GetTransform(D3DTS_PROJECTION,&pr);
    T3 mp=bone(me,3); float best=0.35f;
    for(int i=0;i<n;i++){
        BYTE* ped=obj+i*0x7C4; T3 g;
        if((flags[i]&0x80) || ped==me || !pedPos(ped,g) || len(g-mp)>250) continue;
        T3 w={g.x,g.y,g.z+0.95f};
        float x=w.x*v._11+w.y*v._21+w.z*v._31+v._41, y=w.x*v._12+w.y*v._22+w.z*v._32+v._42, z=w.x*v._13+w.y*v._23+w.z*v._33+v._43;
        if(z<0.3f) continue;
        float sx=x*pr._11/z*.5f+.5f, sy=.5f-y*pr._22/z*.5f;
        float a=hypotf(sx-.53f,sy-.42f), b=hypotf(sx-.5f,sy-.5f), q=a<b?a:b;
        if(len(w-mp)<2.5f) q*=.3f;
        if(q<best && *(float*)(ped+0x540)>0){ best=q; target=g; targetAt=GetTickCount(); tIdx=i; tFlag=flags[i]; }
    }
    if(best<0.35f){ BYTE* ped=obj+tIdx*0x7C4; for(int k=0;k<NB;k++) tPose[k]=bone(ped,BID[k])-target; tHasPose=true; }
}
struct KillRow { char killer[25], victim[25]; DWORD c1,c2; char weapon; } __attribute__((packed));
static void scanKillList(BYTE* me){
    BYTE* base=(BYTE*)GetModuleHandleA("samp.dll"); if(!base) return;
    DWORD ep=((IMAGE_NT_HEADERS*)(base+((IMAGE_DOS_HEADER*)base)->e_lfanew))->OptionalHeader.AddressOfEntryPoint;
    DWORD off=ep==0x31DF13?0x21A0EC : ep==0xCC4D0?0x26E8D0 : (ep==0xCBC90||ep==0xFDB60)?0x26EB88 : 0;
    if(!off){ sprintf(sampInfo,"Versi SA-MP belum didukung (%X)",(unsigned)ep); return; }
    BYTE* dw=*(BYTE**)(base+off); if(!dw||IsBadReadPtr(dw,4+5*sizeof(KillRow))) return;
    sprintf(sampInfo,"SA-MP terbaca, nama: %s",myName);
    static KillRow old[5]; static bool ready=false;
    KillRow now[5]; memcpy(now,dw+4,sizeof(now));
    if(ready){
        int k=0; while(k<5 && memcmp(old+k,now,(5-k)*sizeof(KillRow))) k++;   // jumlah baris baru
        for(int i=5-k;i<5;i++) if(myName[0] && !strncmp(now[i].killer,myName,24) && strncmp(now[i].victim,myName,24)){
            T3 p;
            if(targetAt && GetTickCount()-targetAt<8000) p=target;
            else { pedPos(me,p); float* m=*(float**)(me+0x14); p=p+T3{m[4]*4,m[5]*4,0}; }
            bool have=targetAt && GetTickCount()-targetAt<8000;
            killAt(p,have?tIdx:-1,have&&tHasPose?tPose:nullptr);
        }
    }
    memcpy(old,now,sizeof(now)); ready=true;
}
static void findName(){
    std::string ini=dir+"config.ini";
    GetPrivateProfileStringA("fx","nama","",myName,25,ini.c_str());
    if(myName[0]) return;
    const char* c=strstr(GetCommandLineA()," -n ");
    if(c){ sscanf(c+4,"%24s",myName); return; }
    DWORD size=24;
    RegGetValueA(HKEY_CURRENT_USER,"Software\\SAMP","PlayerName",RRF_RT_REG_SZ,NULL,myName,&size);
}
// hanya untuk single player (tanpa samp.dll): kill = ped mati dan pukulan terakhirnya dari kita
static void scanSingle(BYTE* me){
    static BYTE alive[2048];
    BYTE* pool=*(BYTE**)0xB74490; if(!pool) return;
    int n=*(int*)(pool+8); if(n>2048) n=2048;
    for(int i=0;i<n;i++){
        BYTE* ped=pedAt(i,nullptr); if(!ped||ped==me){ alive[i]=0; continue; }
        int st=*(int*)(ped+0x530); bool live=*(float*)(ped+0x540)>0 && st!=54 && st!=55;
        T3 g; if(live){ alive[i]=1; continue; }
        if(alive[i] && *(BYTE**)(ped+0x764)==me && pedPos(ped,g)){ T3 b[NB]; for(int k=0;k<NB;k++) b[k]=bone(ped,BID[k])-g; killAt(g,i,b); }
        alive[i]=0;
    }
}
// ---------- AURA ----------
static void attached(IDirect3DDevice9* d,BYTE* ped){
    DWORD ms=GetTickCount(); float t=(ms%3600000)/1000.0f;
    T3 pelvis=bone(ped,2), neck=bone(ped,5), spine=bone(ped,3);
    T3 up=norm(neck-pelvis), rt=bone(ped,22)-bone(ped,32);
    rt=norm(rt-up*(rt.x*up.x+rt.y*up.y+rt.z*up.z));
    T3 fw=cross(up,rt), mid=(spine+neck)*.5f;
    if(handOn){
        camera(d);
        T3 wrist=bone(ped,24), h=bone(ped,25), o=h+norm(h-wrist)*handPos; float k=handSize;
        D3DMATRIX b={}; b._11=camR.x*k; b._12=camR.y*k; b._13=camR.z*k; b._21=camU.x*k; b._22=camU.y*k; b._23=camU.z*k;
        b._31=-camF.x*k; b._32=-camF.y*k; b._33=-camF.z*k; b._41=o.x; b._42=o.y; b._43=o.z; b._44=1;
        states(d); tangan_render(d,&b._11,handModel,color?COL[color][1]:0,ms);
    }
    for(int m=1;m<=3;m++) if(auraOn[m]){
        T3 o=mid-fw*(dist+(m-1)*.02f)+up*height; float k=scale;
        D3DMATRIX b={}; b._11=rt.x*k; b._12=rt.y*k; b._13=rt.z*k; b._21=up.x*k; b._22=up.y*k; b._23=up.z*k;
        b._31=-fw.x*k; b._32=-fw.y*k; b._33=-fw.z*k; b._41=o.x; b._42=o.y; b._43=o.z; b._44=1;
        states(d); hd_model(d,&b._11,m-1,COL[color],ms);
    }
    if(auraOn[0]){ states(d); hd_aura(d,spine,COL[color],ms); }
    if(auraOn[4]){
        typedef float (__cdecl *Ground)(float,float,float,bool*,void**);
        bool found=false; void* ent=nullptr; float gz=((Ground)0x5696C0)(pelvis.x,pelvis.y,pelvis.z,&found,&ent);
        states(d); hd_glow(d,pelvis,found,gz,COL[color],ms);
    }
    camera(d);
    u32 c0=COL[color][0], c1=COL[color][1];
    if(auraOn[5]){
        float flap=sinf(t*2.5f)*.15f;
        for(int s=-1;s<=1;s+=2) for(int i=0;i<10;i++){
            float k=i/9.0f;
            T3 root=mid-fw*.15f, tip=root+rt*(s*(.2f+1.0f*k))+up*(.25f+.5f*sinf(k*2.6f)+flap*k)-fw*(.2f*k);
            line(root,tip,.018f,c1,.35f); line(tip,tip-up*(.55f-.2f*k)+rt*(s*.12f),.045f,i&1?c0:c1,.8f);
        }
    }
    if(auraOn[6]) for(int i=0;i<3;i++){
        float z=sinf(t*1.6f+i*2.1f)*.75f;
        ring(pelvis+T3{0,0,z},.55f+.08f*i,.02f,i&1?c1:c0,.8f,t*(i+1));
    }
    if(auraOn[7]) for(int i=0;i<40;i++){
        float k=fmodf(rnd(i)+t*.35f,1), q=rnd(i+3)*6.283f+t*.4f, r=.35f+.7f*rnd(i+8), R=.03f+.05f*rnd(i+4);
        T3 p=pelvis+T3{cosf(q)*r,sinf(q)*r,1.3f-2.1f*k}; float a=sinf(3.14159f*k);
        line(p-camR*R,p+camR*R,.012f,0xFFFFFF,a); line(p-camU*(R*1.6f),p+camU*(R*1.6f),.012f,0xFFFFFF,a); dot(p,R*1.5f,c1,a*.6f);
    }
    T3 head=bone(ped,8);
    for(int i=8;i<NAURA;i++) if(auraOn[i]) auraExtra(i,pelvis,mid,head,rt,up,fw,t);
    for(int i=0;i<NFIST;i++) if(fistOn[i]){ fist(i,bone(ped,25),t); fist(i,bone(ped,35),t+.37f); }
    weaponFx(ped,t);
    {
        static T3 pc={0,0,0}, sc={0,0,0}; static DWORD last=0;
        float dt=(ms-last)/1000.0f; last=ms; if(dt<0||dt>.1f) dt=.1f;
        float* m=*(float**)(ped+0x14);
        T3 pr={m[0],m[1],0}, pf={m[4],m[5],0}, ps={m[12],m[13],m[14]}, Z={0,0,1};
        pf=norm(pf); pr=norm(pr);
        if(auraOn[16]) dragon(pelvis+T3{0,0,-.95f},1.0f,t);
        if(petSel){
            T3 c=follow(pc,ps+pr*petX+pf*petY+Z*(petZ+sinf(t*2.5f)*.08f),dt,3.5f);
            if(petSel==1) phoenix(c,pf,petSize,t); else dragon(c+T3{0,0,-.5f*petSize},.5f*petSize,t);
        }
        if(skySel) skyObj(skySel,follow(sc,ps+Z*skyH,dt,2.5f),skySize,t);
    }
    flushSolid(d);
    flushBuf(d,true);
}
static void renderEffect(IDirect3DDevice9* d){
    BYTE* ped=*(BYTE**)0xB6F5F0; if(!ped) return;
    if(!*(void**)(ped+0x14) || !*(void**)(ped+0x18)) return;
    IDirect3DStateBlock9* sb=nullptr;
    if(FAILED(d->CreateStateBlock(D3DSBT_ALL,&sb))) return;
    D3DMATRIX world; d->GetTransform(D3DTS_WORLD,&world);
    if(killOn){
        trackTarget(d,ped); if(GetModuleHandleA("samp.dll")) scanKillList(ped); else scanSingle(ped);
        static bool was=false;
        bool key=!menu && ((GetAsyncKeyState(VK_MBUTTON)|GetAsyncKeyState(VK_NUMPAD0))&0x8000);
        if(key&&!was&&targetAt){ lastKill=0; killAt(target,tIdx,tHasPose?tPose:nullptr); }
        was=key;
    }
    stepAnim();
    attached(d,ped);
    camera(d);
    DWORD now=GetTickCount();
    for(size_t i=0;i<fxs.size();){
        float t=(now-fxs[i].start)/1000.0f, p=t/kDur;
        if(p>=1){ fxs.erase(fxs.begin()+i); continue; }
        killFx(fxs[i].type,fxs[i].at,p,t,kSize); if(fxs[i].fin>=0) finisher(fxs[i].fin,fxs[i].at,fxs[i].b,p,t); i++;
    }
    flushBuf(d,true);
    sb->Apply(); sb->Release(); d->SetTransform(D3DTS_WORLD,&world);
}
// ---------- SIMPAN ----------
static void cfg(bool save){
    std::string ini=dir+"config.ini";
    auto io=[&](const char* k,float& v){
        if(save){ char b[32]; sprintf(b,"%d",(int)lroundf(v*100)); WritePrivateProfileStringA("fx",k,b,ini.c_str()); }
        else { char b[32]; GetPrivateProfileStringA("fx",k,"",b,32,ini.c_str()); int n; if(sscanf(b,"%d",&n)==1) v=n/100.0f; }
    };
    auto ib=[&](const char* k,bool& v){ float f=v; io(k,f); v=f>.5f; };
    auto ii=[&](const char* k,int& v,int n){ float f=(float)v; io(k,f); v=(int)f; if(v<0||v>=n) v=0; };
    for(int i=0;i<NAURA;i++){ char k[8]; sprintf(k,"aura%d",i); ib(k,auraOn[i]); }
    ib("finisher",finOn); ib("skin",skinAnim); io("senjataUkuran",gunSize); io("senjataPanjang",gunLen); ii("senjataSumbu",gunAxis,3);
    for(int i=0;i<NCLS;i++){ char k[12]; sprintf(k,"senjata%d",i); ii(k,gunSel[i],NGUN+1); } ii("finisherEfek",finSel,NFIN); for(int i=0;i<NFIST;i++){ char k[8]; sprintf(k,"tinju%d",i); ib(k,fistOn[i]); }
    ib("tangan",handOn); ib("kill",killOn); ib("acak",randomFx); ib("tulisan",banner);
    io("ukuran",scale); io("jarak",dist); io("tinggi",height); io("tanganUkuran",handSize); io("tanganPosisi",handPos);
    io("killUkuran",kSize); io("killDurasi",kDur);
    ii("warna",color,8); ii("pet",petSel,3); ii("objek",skySel,6);
    io("petX",petX); io("petY",petY); io("petZ",petZ); io("petUkuran",petSize); io("objekTinggi",skyH); io("objekUkuran",skySize); ii("tanganModel",handModel,3); ii("killEfek",killSel,NKILL);
}
static void saveCfg(){ cfg(true); }
// ---------- TAMPILAN MENU ----------
static void rrect(IDirect3DDevice9* d,float x,float y,float w,float h,DWORD c,float r=9){
    V2 v[40]; int n=0; v[n++]={OX+(x+w/2)*K,OY+(y+h/2)*K,0,1,c};
    const float X[4]={x+w-r,x+r,x+r,x+w-r}, Y[4]={y+h-r,y+h-r,y+r,y+r};
    for(int q=0;q<4;q++) for(int i=0;i<=6;i++){ float an=(q+i/6.0f)*1.570796f; v[n++]={OX+(X[q]+cosf(an)*r)*K,OY+(Y[q]+sinf(an)*r)*K,0,1,c}; }
    v[n]=v[1]; n++;
    d->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE); d->SetRenderState(D3DRS_ZENABLE,FALSE); d->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
    d->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,n-2,v,sizeof(V2));
}
static bool button(IDirect3DDevice9* d,const char* s,float x,float y,float w,float h,bool on){
    bool o=over(x,y,w,h), c=hit(x,y,w,h);
    if(on) rrect(d,x-1,y-1,w+2,h+2,0xFF000000|COL[color][0]);
    rrect(d,x,y,w,h,on?0xFF2C2350:o?0xFF262A3E:0xFF191C2A);
    if(on) rrect(d,x+7,y+h/2-3,6,6,0xFF000000|COL[color][1],3);
    RECT rc={(LONG)(OX+(x+(on?12:0))*K),(LONG)(OY+y*K),(LONG)(OX+(x+w)*K),(LONG)(OY+(y+h)*K)};
    font->DrawTextA(NULL,s,-1,&rc,DT_CENTER|DT_VCENTER|DT_SINGLELINE,on?0xFFFFFFFF:0xFFAEB4CC);
    return c;
}
static void sw(IDirect3DDevice9* d,const char* s,float x,float y,bool& v){
    if(hit(x,y,370,22)) v=!v;
    rrect(d,x,y+2,38,18,v?0xFF000000|COL[color][0]:0xFF2A2E42,9); rrect(d,x+(v?22:2),y+4,14,14,0xFFFFFFFF,7);
    text(s,x+48,y+2,0xFFE4E6F4);
}
static void sld(IDirect3DDevice9* d,int sid,const char* s,float x,float y,float& v,float lo,float hi){
    if(hit(x,y,190,22)) drag=sid;
    if(drag==sid&&hold){ float f=(cx-x)/190; f=f<0?0:f>1?1:f; v=lo+f*(hi-lo); }
    float f=(v-lo)/(hi-lo); f=f<0?0:f>1?1:f;
    rrect(d,x,y+8,190,6,0xFF242838,3); rrect(d,x,y+8,190*f+6,6,0xFF000000|COL[color][0],3); rrect(d,x+184*f-1,y+3,16,16,0xFFFFFFFF,8);
    char b[64]; sprintf(b,"%.2f  %s",v,s); text(b,x+206,y+1,0xFFAEB4CC);
}
static void preview(IDirect3DDevice9* d,const D3DSURFACE_DESC& s){
    float x=576,y=68,w=308,h=372;
    rrect(d,x-2,y-2,w+4,h+4,0xFF000000|COL[color][0],12); rrect(d,x,y,w,h,0xFF07080F,11);
    D3DVIEWPORT9 vp={(DWORD)(OX+(x+4)*K),(DWORD)(OY+(y+4)*K),(DWORD)((w-8)*K),(DWORD)((h-8)*K),0,1};
    d->SetViewport(&vp); d->Clear(0,NULL,D3DCLEAR_ZBUFFER,0,1.0f,0);
    T3 eye={0,-6.5f,3.0f}, at={0,0,1.2f}, f=norm(at-eye), r=norm(cross(f,T3{0,0,1})), u=cross(r,f);
    D3DMATRIX v={}; v._11=r.x; v._21=r.y; v._31=r.z; v._12=u.x; v._22=u.y; v._32=u.z; v._13=f.x; v._23=f.y; v._33=f.z;
    v._41=-(r.x*eye.x+r.y*eye.y+r.z*eye.z); v._42=-(u.x*eye.x+u.y*eye.y+u.z*eye.z); v._43=-(f.x*eye.x+f.y*eye.y+f.z*eye.z); v._44=1;
    D3DMATRIX p={}; p._22=2.2f; p._11=2.2f*h/w; p._33=100.0f/99.9f; p._43=-0.1f*p._33; p._34=1;
    d->SetTransform(D3DTS_VIEW,&v); d->SetTransform(D3DTS_PROJECTION,&p);
    camera(d);
    DWORD ms=GetTickCount(); float t=(ms%3000)/1000.0f, tt=(ms%3600000)/1000.0f;
    ring({0,0,0},1.4f,.015f,0x343A60,.8f);
    if(tab==0) killFx(killSel,{0,0,0},t/3,t,1.0f);
    else if(tab==1) finisher(finSel,{0,0,0},POSE,t/3,t);
    else if(tab==5){ line({-.9f,0,1.2f},{.9f,0,1.2f},.05f,0x586088,.9f); gunFx(gunSel[gunCls],{-.9f,0,1.2f},{1,0,0},{0,1,0},{0,0,1},1.8f,.28f,tt); }
    else if(tab==6){ if(petSel==1) phoenix({0,0,1.3f},{.8f,-.6f,0},1.7f,tt); else if(petSel==2) dragon({0,0,.3f},1.0f,tt); }
    else if(tab==7){ if(skySel) skyObj(skySel,{0,0,1.5f},1.3f,tt); }
    else {
        for(int l=0;l<15;l++) line(POSE[LIMB[l][0]],POSE[LIMB[l][1]],.05f,0x586088,.8f);
        dot(POSE[3],.11f,0x586088,.9f);
        if(tab==2){ for(int i=8;i<NAURA;i++) if(auraOn[i]) auraExtra(i,POSE[0],{0,0,1.35f},POSE[3],{1,0,0},{0,0,1},{0,-1,0},tt);
            for(int m=1;m<=3;m++) if(auraOn[m]){ D3DMATRIX b={}; b._11=.75f; b._23=.75f; b._32=-.75f; b._42=.3f; b._43=1.3f; b._44=1; states(d); hd_model(d,&b._11,m-1,COL[color],ms); }
            if(auraOn[0]){ states(d); hd_aura(d,{0,0,1.3f},COL[color],ms); }
            camera(d); if(auraOn[16]) dragon({0,0,0},1.0f,tt); }
        if(tab==3) for(int i=0;i<NFIST;i++) if(fistOn[i]){ fist(i,POSE[6],tt); fist(i,POSE[9],tt+.37f); }
    }
    flushSolid(d); flushBuf(d,true);
}
static void drawMenu(IDirect3DDevice9* d,const D3DSURFACE_DESC& s){
    if(!makeFont(d)) return;
    states(d);
    rrect(d,-2,-2,904,524,0xFF000000|COL[color][0],18);
    rrect(d,0,0,900,520,0xFA0D0F18,16);
    rrect(d,8,8,144,504,0xFF131622,12);
    text("JEPANG CEPUY",22,20,0xFFFFFFFF); text("FX  v7",22,40,0xFF000000|COL[color][1]);
    static const char* TAB[8]={"Kill FX","Finisher","Aura","Aura Tinju","Pengaturan","FX Senjata","Pet","Objek Atas"};
    for(int i=0;i<8;i++) if(button(d,TAB[i],18,76+i*46.0f,124,36,tab==i)) tab=i;
    text("ALT+Z tutup",22,486,0xFF6C728C);
    text(TAB[tab],168,22,0xFFFFFFFF); text("Pratinjau",576,42,0xFF8A90AC);
    if(button(d,"X",856,12,30,26,false)){ click=false; setMenu(false); }
    if(tab==0){ for(int i=0;i<NKILL;i++) if(button(d,KILL[i],168+(i%2)*198.0f,56+(i/2)*35.0f,190,28,killSel==i)) killSel=i; }
    else if(tab==1){ for(int i=0;i<NFIN;i++) if(button(d,FIN[i],168,56+i*44.0f,388,34,finSel==i)){ finSel=i; finOn=true; }
        sw(d,"Finisher pada korban",168,336,finOn); sw(d,"Animasikan skin korban",168,368,skinAnim); }
    else if(tab==2){ for(int i=0;i<NAURA;i++) if(button(d,AURA[i],168+(i%2)*198.0f,56+(i/2)*32.0f,190,27,auraOn[i])) auraOn[i]=!auraOn[i];
        sld(d,1,"Ukuran",168,356,scale,0.15f,1.0f); sld(d,2,"Jarak",168,384,dist,0.15f,1.5f); sld(d,3,"Tinggi",168,412,height,-1.0f,1.0f); }
    else if(tab==3){ for(int i=0;i<NFIST;i++) if(button(d,FIST[i],168+(i%2)*198.0f,56+(i/2)*40.0f,190,32,fistOn[i])) fistOn[i]=!fistOn[i];
        sw(d,"Black hole di tangan",168,150,handOn);
        for(int i=0;i<3;i++) if(button(d,HANDS[i],168+i*132.0f,184,124,30,handModel==i)){ handModel=i; handOn=true; }
        sld(d,4,"Ukuran",168,232,handSize,0.04f,0.30f); sld(d,5,"Geser",168,262,handPos,-0.15f,0.30f); }
    else if(tab==5){
        for(int i=0;i<NCLS;i++) if(button(d,CLS[i],168+(i%4)*99.0f,56+(i/4)*36.0f,93,29,gunCls==i)) gunCls=i;
        for(int i=0;i<=NGUN;i++) if(button(d,GUN[i],168+(i%2)*198.0f,136+(i/2)*34.0f,190,28,gunSel[gunCls]==i)) gunSel[gunCls]=i;
        sld(d,9,"Tebal",168,350,gunSize,0.5f,2.0f); sld(d,10,"Panjang",168,380,gunLen,0.5f,1.8f);
        static const char* AX[3]={"Arah X","Arah Y","Arah Z"};
        for(int i=0;i<3;i++) if(button(d,AX[i],168+i*132.0f,412,124,28,gunAxis==i)) gunAxis=i;
        char w[96]; sprintf(w,"Senjata ID %d (%s) - %s",seenId,seenId?CLS[weaponClass(seenId)]:"tangan kosong",seenModel?"model terbaca":"ikut tangan");
        text(w,168,444,0xFF8A90AC); }
    else if(tab==6){ static const char* PET[3]={"Tanpa Pet","Phoenix Api","Naga Mini"};
        for(int i=0;i<3;i++) if(button(d,PET[i],168+i*132.0f,56,124,32,petSel==i)) petSel=i;
        sld(d,11,"Kiri/Kanan",168,120,petX,-2.5f,2.5f); sld(d,12,"Belakang/Depan",168,152,petY,-2.5f,2.5f);
        sld(d,13,"Tinggi",168,184,petZ,-0.5f,2.5f); sld(d,14,"Ukuran",168,216,petSize,0.4f,2.5f); }
    else if(tab==7){ static const char* SKY[6]={"Tanpa Objek","Awan","Pulau Melayang","Jamur Raksasa","Bulan Sabit","Kristal"};
        for(int i=0;i<6;i++) if(button(d,SKY[i],168+(i%2)*198.0f,56+(i/2)*40.0f,190,32,skySel==i)) skySel=i;
        sld(d,15,"Tinggi",168,200,skyH,1.2f,6.0f); sld(d,16,"Ukuran",168,232,skySize,0.4f,3.0f); }
    else { sw(d,"Kill FX aktif",168,60,killOn); sw(d,"Acak efek tiap kill",168,90,randomFx);
        sw(d,"Tulisan KILL di layar",168,150,banner);
                sld(d,6,"Ukuran FX",168,252,kSize,0.4f,2.0f); sld(d,7,"Durasi (dtk)",168,282,kDur,1.0f,5.0f);
        char b[48]; sprintf(b,"Kill sesi ini: %d",kills); text(b,168,326,0xFF8A90AC); text(sampInfo,168,348,0xFF8A90AC); text("Manual: klik tengah / Numpad 0",168,370,0xFF8A90AC); }
    if(button(d,"TES DI GAME",576,452,308,34,true)){
        BYTE* ped=*(BYTE**)0xB6F5F0;
        if(ped&&*(BYTE**)(ped+0x14)){ float* m=*(float**)(ped+0x14); T3 w={m[12]+m[4]*4,m[13]+m[5]*4,m[14]-0.95f}; click=false; setMenu(false); addFx(w); }
    }
    text("Warna",168,470,0xFF8A90AC);
    for(int i=0;i<8;i++){ float x=232+i*40.0f; if(hit(x,466,26,26)) color=i; if(color==i) rrect(d,x-3,463,32,32,0xFFFFFFFF,16); rrect(d,x,466,26,26,0xFF000000|COL[i][0],13); }
    D3DVIEWPORT9 full={0,0,s.Width,s.Height,0,1};
    preview(d,s);
    d->SetViewport(&full); states(d);
    V2 c[3]={{OX+cx*K,OY+cy*K,0,1,0xFFFFFFFF},{OX+(cx+17)*K,OY+(cy+13)*K,0,1,0xFFFFFFFF},{OX+(cx+4)*K,OY+(cy+20)*K,0,1,0xFFFFFFFF}};
    d->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE); d->SetRenderState(D3DRS_ZENABLE,FALSE);
    d->DrawPrimitiveUP(D3DPT_TRIANGLELIST,1,c,sizeof(V2));
}
static bool pressed(int vk){
    static bool down[256]; bool now=(GetAsyncKeyState(vk)&0x8000)!=0, h=now&&!down[vk];
    down[vk]=now; return h;
}
typedef void (__cdecl *Hud_t)();
static Hud_t oHud=nullptr;
static void __cdecl hkHud(){
    IDirect3DDevice9* d=*(IDirect3DDevice9**)0xC97C28;
    if(d) renderEffect(d);
    oHud();
}
static void hookHud(){
    BYTE* at=(BYTE*)0x53E4FF; if(*at!=0xE8) return;
    oHud=(Hud_t)(0x53E4FF+5+*(int*)(at+1));
    int rel=(int)((DWORD)&hkHud-(0x53E4FF+5));
    writeMem(0x53E500,&rel,4);
}
typedef HRESULT (WINAPI *Present_t)(IDirect3DDevice9*,const RECT*,const RECT*,HWND,const RGNDATA*);
static Present_t oPresent;
static HRESULT WINAPI hkEndScene(IDirect3DDevice9* d){
    if(!oHud) renderEffect(d);
    return oEndScene(d);
}
static void menuFrame(IDirect3DDevice9* d){
    DWORD pid=0; GetWindowThreadProcessId(GetForegroundWindow(),&pid);
    bool z=pressed('Z'); click=pressed(VK_LBUTTON); hold=(GetAsyncKeyState(VK_LBUTTON)&0x8000)!=0;
    D3DSURFACE_DESC vp={}; IDirect3DSurface9* bb=nullptr;
    if(FAILED(d->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&bb))) return;
    bb->GetDesc(&vp); bb->Release();
    K=vp.Width/1100.0f; if(vp.Height/640.0f<K) K=vp.Height/640.0f;
    OX=(vp.Width-900*K)/2; OY=(vp.Height-520*K)/2;
    if(pid==GetCurrentProcessId()){
        if(z&&(GetAsyncKeyState(VK_MENU)&0x8000)) setMenu(!menu);
        if(menu){ holdMouse(); moveCursor(); }
    } else if(menu) setMenu(false);
    if(!hold&&drag){ drag=0; saveCfg(); }
    bool show=banner&&bannerAt&&GetTickCount()-bannerAt<2000;
    if(!menu&&!show) return;
    IDirect3DSurface9 *back=nullptr,*prev=nullptr,*depth=nullptr;
    IDirect3DStateBlock9* sb=nullptr;
    if(FAILED(d->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back))) return;
    if(SUCCEEDED(d->CreateStateBlock(D3DSBT_ALL,&sb)) && SUCCEEDED(d->BeginScene())){
        D3DMATRIX w,v,p; d->GetTransform(D3DTS_WORLD,&w); d->GetTransform(D3DTS_VIEW,&v); d->GetTransform(D3DTS_PROJECTION,&p);
        D3DVIEWPORT9 oldVp; d->GetViewport(&oldVp);
        d->GetRenderTarget(0,&prev); d->GetDepthStencilSurface(&depth);
        d->SetRenderTarget(0,back);
        D3DVIEWPORT9 full={0,0,vp.Width,vp.Height,0,1}; d->SetViewport(&full);
        if(menu) drawMenu(d,vp);
        else if(makeFont(d)){ char b[48]; sprintf(b,"KILL!  x%d",kills); text(b,410,70,0xFFFFD86B); }
        if(prev) d->SetRenderTarget(0,prev);
        oEndScene(d);
        sb->Apply(); d->SetViewport(&oldVp);
        d->SetTransform(D3DTS_WORLD,&w); d->SetTransform(D3DTS_VIEW,&v); d->SetTransform(D3DTS_PROJECTION,&p);
        if(click&&menu) saveCfg();
    }
    if(sb) sb->Release(); if(prev) prev->Release(); if(depth) depth->Release(); back->Release();
}
static HRESULT WINAPI hkPresent(IDirect3DDevice9* d,const RECT* a,const RECT* b,HWND w,const RGNDATA* r){
    menuFrame(d);
    return oPresent(d,a,b,w,r);
}
static HRESULT WINAPI hkReset(IDirect3DDevice9* d,D3DPRESENT_PARAMETERS* pp){
    if(font){ font->Release(); font=nullptr; }
    HRESULT hr=oReset(d,pp);
    return hr;
}

static void* patch(void** vt,int i,void* fn){
    DWORD old; void* prev=vt[i];
    VirtualProtect(&vt[i],4,PAGE_EXECUTE_READWRITE,&old); vt[i]=fn; VirtualProtect(&vt[i],4,old,&old);
    return prev;
}

static DWORD WINAPI start(LPVOID){
    if(IsBadReadPtr((void*)0x82457C,4) || *(DWORD*)0x82457C!=0x94BF) return 0;  // hanya 1.0 US
    while(!*(IDirect3DDevice9**)0xC97C28) Sleep(100);
    Sleep(3000);
    CreateDirectoryA(dir.c_str(),NULL); cfg(false); findName();
    void** vt=*(void***)*(IDirect3DDevice9**)0xC97C28;
    oReset=(Reset_t)vt[16]; oEndScene=(EndScene_t)vt[42];
    hookHud();
    patch(vt,16,(void*)hkReset); patch(vt,42,(void*)hkEndScene);
    oPresent=(Present_t)vt[17]; patch(vt,17,(void*)hkPresent);
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE h,DWORD why,LPVOID){
    if(why==DLL_PROCESS_ATTACH){
        DisableThreadLibraryCalls(h);
        char p[MAX_PATH]; GetModuleFileNameA(h,p,MAX_PATH);
        std::string s=p; dir=s.substr(0,s.find_last_of('\\')+1)+"ModFX\\";
        CloseHandle(CreateThread(NULL,0,start,NULL,0,NULL));
    }
    return TRUE;
}
