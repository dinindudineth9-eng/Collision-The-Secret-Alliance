#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstring>
using V=Vector3;
using namespace std;
Color gold={250,195,112,255},ice={103,233,232,255},ink={8,14,23,233};
struct Surface{vector<float> pos,norm,uv;Mesh m{};Material mat{};
 void quad(V a,V b,V c,V d,float scale){V n=Vector3Normalize(Vector3CrossProduct(b-a,c-a));float u=Vector3Distance(a,b)/scale,v=Vector3Distance(b,c)/scale;
 int j=0;for(V p:{a,b,c,a,c,d}){pos.insert(pos.end(),{p.x,p.y,p.z});norm.insert(norm.end(),{n.x,n.y,n.z});uv.insert(uv.end(),{(j==1||j==2||j==4)?u:0.f,(j==2||j>=4)?v:0.f});j++;}}
 void finish(const char*file,Shader sh){m.vertexCount=pos.size()/3;m.triangleCount=m.vertexCount/3;m.vertices=pos.data();m.normals=norm.data();m.texcoords=uv.data();UploadMesh(&m,false);mat=LoadMaterialDefault();mat.shader=sh;auto t=LoadTexture(file);GenTextureMipmaps(&t);SetTextureFilter(t,TEXTURE_FILTER_TRILINEAR);mat.maps[0].texture=t;}
} s[3];
struct Block{float x,z,w,d;};vector<Block> walls;
void stone(float x,float y,float z,float w,float h,float d,int k=2,bool solid=false){if(solid)walls.push_back({x,z,w,d});V a{x-w/2,y-h/2,z-d/2},b{x+w/2,y+h/2,z+d/2};V i{w,0,0},j{0,h,0},l{0,0,d};float r=k==0?4:3;
 auto &t=s[k];t.quad(a,a+j,a+j+i,a+i,r);t.quad(b,b-i,b-i-j,b-j,r);t.quad(a,a+l,a+l+j,a+j,r);t.quad(b,b-j,b-j-l,b-l,r);t.quad(a,a+i,a+i+l,a+l,r);t.quad(b,b-l,b-l-i,b-i,r);}
void pillar(float x,float z){walls.push_back({x,z,1.5,1.5});float last=0,r=.94;
 for(auto [y,rad]:vector<pair<float,float>>{{.17,.94},{.21,.82},{.39,.81},{.45,.71},{.56,.74},{.65,.59},{4.7,.49},{4.76,.56},{4.84,.56},{4.89,.51},{5.34,.89},{5.5,.94}}){
 for(int i=0;i<40;i++){auto p=[&](int n,float h,float rr){float t=PI*n/20;return V{x+rr*cosf(t),h,z+rr*sinf(t)};};s[2].quad(p(i,last,r),p(i,y,rad),p(i+1,y,rad),p(i+1,last,r),2);}
 last=y;r=rad;}stone(x,5.6,z,2,.27,2);}
const char*vs=R"(#version 330
in vec3 vertexPosition,vertexNormal; in vec2 vertexTexCoord; uniform mat4 mvp;out vec3 P,N;out vec2 uv;
void main(){P=vertexPosition;N=vertexNormal;uv=vertexTexCoord;gl_Position=mvp*vec4(P,1);})";
const char*fs=R"(#version 330
in vec3 P,N;in vec2 uv;uniform vec3 eye;uniform sampler2D texture0;out vec4 color;
vec3 lamp(vec3 p,vec3 rgb,vec3 n){vec3 d=p-P;return rgb*(.15+max(0.,dot(normalize(d),n)))/(1.+dot(d,d)*.27);}
void main(){vec3 v=texture(texture0,uv).rgb;vec3 n=normalize(N);vec3 l=vec3(.17,.19,.23);
float z=clamp(round((P.z-1.)/6.)*6.+1.,-17.,13.);
for(int i=-1;i<=1;i+=2){l+=lamp(vec3(7.65*i,2.9,z),vec3(4.,1.8,.49),n);l+=lamp(vec3(4.*i,5.,z-1.),vec3(1.75,.88,.38),n);}
l+=lamp(vec3(0,3,1),vec3(.3,2.,3.),n)+lamp(vec3(0,2,-18),vec3(.25,3.,4.),n);
float sun=exp(-.2*pow(abs(P.x-.58*P.y+2.),2.))*exp(-.045*pow(abs(P.z+4.),2.));l+=sun*vec3(1.8,1.35,.77);
vec3 c=v*l; c=c/(.78+c);float fog=1.-exp(-.019*distance(P,eye));color=vec4(mix(c,vec3(.12,.16,.21),fog),1);})";
V altar[]={{0,0,1},{-7,0,7},{7,0,1},{-7,0,-6},{0,0,-18},{0,0,14}};
Shader sh;int loc;
void build(){stone(0,-.25,-4,19,.5,41,1);stone(0,10,-4,19,.4,41);for(int i:{-1,1}){stone(9.5*i,5,-4,1,10,41,0);stone(5.5*i,3,-11,7,6,1,0,true);
 for(int j=-17;j<=13;j+=6){pillar(i*5,j);stone(8.9*i,3,j,.6,6,1);stone(8.5*i,2.5,j,.95,.2,.8);}
 for(float y:{.23f,.55f,5.f,5.4f})stone(i*8.86,y,-4,.6,.23,40);
 stone(i*6.95,5.9,-4,4.1,.45,40);stone(i*5,5.99,-4,1.8,.69,40);}
 for(int j=-23;j<=13;j+=6)for(int a=0;a<32;a++){auto arc=[&](int q,float z,float r){float t=q*PI/32;return V{r*cosf(t),5.96f+.74f*r*sinf(t),z};};for(float r:{5.f,4.67f}){float end=j+(r==5?6:.48f);s[2].quad(arc(a,j,r),arc(a+1,j,r),arc(a+1,end,r),arc(a,end,r),3);s[2].quad(arc(a,j,r),arc(a,j+.0f,r+.35f),arc(a+1,j,r+.35f),arc(a+1,j,r),2);}}
 stone(0,5,-23.5,19,10,1,0);stone(0,5,16.5,19,10,1,0);stone(0,7.4,-11,18,5,1,0);
 for(V p:altar){stone(p.x,.16,p.z,1.7,.32,1.7,2,true);stone(p.x,.75,p.z,1.15,.95,1.15);stone(p.x,1.27,p.z,1.53,.18,1.53);}
 sh=LoadShaderFromMemory(vs,fs);loc=GetShaderLocation(sh,"eye");int i=0;for(auto file:{"sandstone_blocks_05","monastery_stone_floor","old_sandstone_02"})s[i++].finish(TextFormat("data/%s.jpg",file),sh);}
Font font,title;Sound talk[2][5],fx[4];Texture2D subs[2][5];Music music;bool audio;int lang=0,line=-1;float timer=0;
const char*who[]={"NILA","ZAYN","ARCHIVIST","NILA","ZAYN"};
void sound(int i){if(audio)PlaySound(fx[i]);}
void say(int i){if(audio&&line>=0)StopSound(talk[lang][line]);line=i;timer=0;if(i>=0){timer=5;if(audio){Sound a=talk[lang][i];PlaySound(a);timer=float(a.frameCount)/a.stream.sampleRate;}}}
int mode=0,stage=0,hero=0,seq=0,hp=100;float yaw=0,pitch=0,vy=0,clockT=0,escapeT=55,step=0,hit=0,flash=0,gate=0;V pos{0,0,12};bool grounded=true;int order[]={1,3,2};
void reset(bool checkpoint){stage=checkpoint?3:0;seq=checkpoint?3:0;gate=checkpoint?5:0;hero=0;hp=100;escapeT=55;pos=checkpoint?V{0,0,-16}:V{0,0,12};yaw=checkpoint?PI:0;pitch=vy=hit=flash=0;mode=1;DisableCursor();say(checkpoint?4:0);}
bool valid(V p){if(abs(p.x)>8.48||p.z>15.48||p.z< -22.48||(gate<2.4&&abs(p.z+11)<1))return false;for(auto b:walls)if(abs(p.x-b.x)<b.w*.5+.32&&abs(p.z-b.z)<b.d*.5+.32)return false;return true;}
int nearest(){for(int i=0;i<6;i++)if(hypotf(pos.x-altar[i].x,pos.z-altar[i].z)<2.7)return i;return -1;}
void act(int i){if(i<0)return;
 if(stage==0&&i==0){stage=1;say(1);}
 else if(stage==1&&i>=1&&i<=3){if(hero==0)return;if(order[seq]!=i){seq=0;flash=1;sound(1);return;}seq++;if(seq==1)say(2);if(seq==3)stage=2;}
 else if(stage==2&&i==4){stage=3;hp=100;say(3);sound(2);}
 else if(stage==3&&i==5){stage=4;}
 else if(stage==4&&i==0){mode=4;EnableCursor();say(-1);}else return;sound(0);}
float hazard(int i){return -8+6*i;}
void move(float dt,float f,float r,bool jump){V d=Vector3Normalize(V{sinf(yaw)*f+cosf(yaw)*r,0,-cosf(yaw)*f+sinf(yaw)*r})*dt*(IsKeyDown(KEY_LEFT_SHIFT)?7.f:4.2f);V q=pos;q.x+=d.x;if(valid(q))pos=q;q=pos;q.z+=d.z;if(valid(q))pos=q;
 if(grounded&&jump){vy=6.3;grounded=false;}vy-=15*dt;pos.y+=vy*dt;if(pos.y<=0){pos.y=vy=0;grounded=true;}
 if(grounded&&(f||r)){step-=Vector3Length(d);if(step<=0){sound(3);step=1.95;}}
 hit-=dt;if(stage>=2)gate=min(5.f,gate+3*dt);
 if(stage==3){escapeT-=dt;if(escapeT<54&&escapeT+dt>=54&&line<0)say(4);if(line==3&&timer<=0)say(4);
 for(int i=0;i<4;i++)if(abs(pos.z-hazard(i))<.28&&pos.y<.55&&hit<=0){hp-=26;hit=.85;sound(1);}if(hp<=0||escapeT<=0){mode=3;EnableCursor();say(-1);}}}
void ring(V p,float r,float tilt,float a,Color col){V prev{};for(int j=0;j<=64;j++){float u=j*PI/32;V v=p+V{cosf(u)*r,sinf(u)*r*sinf(tilt),sinf(u)*r*cosf(tilt)};v=Vector3RotateByAxisAngle(v-p,{0,1,0},a)+p;if(j)DrawLine3D(prev,v,col);prev=v;}}
void scene(Camera3D cam){BeginMode3D(cam);SetShaderValue(sh,loc,&cam.position,SHADER_UNIFORM_VEC3);for(auto &t:s)DrawMesh(t.m,t.mat,MatrixIdentity());
 for(int i:{-1,1})for(int j=-17;j<=13;j+=6){V p{8.24f*i,2.65f,(float)j};DrawCylinder(p,.36,.14,.3,16,BROWN);for(int k=0;k<7;k++){float x=k*2.4;V a=p+V{.18f*sinf(x),.09,.18f*cosf(x)};DrawCylinderEx(a,a+V{.04f*cosf(clockT*7+x),.29f+.13f*sinf(clockT*9+x),0},.098,0,8,k%2?ORANGE:gold);}}
 if(gate<5){for(int i=-4;i<=4;i++)DrawCylinder({i*.46f,gate+2.45f,-11},.083,.083,4.9,12,BROWN);for(float y:{.18f,2.35f,4.75f})DrawCube({0,gate+y,-11},4.2,.13,.22,gold);}
 for(int i=0;i<6;i++){V p=altar[i]+V{0,1.94f+.07f*sinf(clockT*2+i),0};Color c=i==0?ice:gold;bool on=false;for(int j=0;j<seq;j++)if(i==order[j])on=true;if(on)c=ice;
 float r=i==0?1.35f:.48f;for(int j=0;j<5;j++){float a=clockT*.4+j;ring(p,r*(1-j*.09),a*.72,a,c);V u=p+V{r*cosf(a),.22f*sinf(a*3),r*sinf(a)};DrawSphereEx(u,.044,6,8,c);}DrawSphereEx(p,.12,12,12,c);
 if(on)DrawLine3D(p,{0,3,1},ice);if(i==0)for(int j=0;j<100;j++){float a=j*2.45f+clockT*.2f;DrawPoint3D(p+V{cosf(a),sinf(j*4.f),sinf(a)}*(.75f+j*.008f),WHITE);}}
 if(stage==3)for(int i=0;i<4;i++)for(int k=0;k<6;k++)DrawCylinderEx({-9,.08f*k,hazard(i)},{9,.08f*k,hazard(i)},.021,.021,6,k%2?RED:ORANGE);
 for(int j=0;j<650;j++){float t=j*76.31f;V p{8*sinf(t),fmodf(t+clockT*.24f,7.f),-3+19*cosf(t*3.1f)};DrawLine3D(p,p+V{0,.021f,0},Fade(gold,.6));}
 EndMode3D();}
void text(const char*str,float x,float y,float h,Color c=WHITE,bool center=false,bool big=false){Font a=big?title:font;float w=MeasureTextEx(a,str,h,1).x;DrawTextEx(a,str,{x-(center?w*.5f:0),y},h,1,c);}
void hud(Camera3D cam){const char*names[]={"STAR MAP","SUN","STAR","MOON","ARCHIVE","UPLINK"};int target=stage==1?order[seq]:stage==2?4:stage==3?5:0;
 if(hit>0)DrawRectangleLinesEx({0,0,1280,720},13,Fade(RED,hit));DrawRectangle(24,24,750,95,ink);DrawRectangle(24,24,4,95,gold);
 text("05    /    CAIRO      +      THE SECRET ALLIANCE",46,36,18,gold);
 const char*obj[]={"Inspect the moving star map","Zayn: ignite three seals in the order Nila reveals","Pass the gate and recover the archive data","Escape to the uplink  /  Jump the energy waves","Return to the star map to locate the next activation"};
 text(obj[stage],46,70,22);if(stage==1){DrawRectangle(24,125,575,42,ink);text(hero?TextFormat("ZAYN    /    %d of 3 aligned    /    TAB for Nila's vision",seq):"NILA    /    SUN   >   MOON   >   STAR     /     TAB to switch",41,136,18,ice);}
 if(stage==3){DrawRectangle(1000,25,252,65,ink);text(TextFormat("COLLAPSE    %02d s",int(escapeT)+1),1020,43,24,ORANGE);}
 for(int i=0;i<6;i++){if(stage==1?(i==0||i>3):i!=target)continue;V d=altar[i]-pos;float dist=hypotf(d.x,d.z);float angle=atan2f(d.x,-d.z)-yaw;float dx=sinf(angle);Vector2 p=GetWorldToScreen(altar[i]+V{0,2.72,0},cam);if(cosf(angle)<.2||p.x<85||p.x>1195){p.x=dx<0?85:1195;p.y=330;}p.y=clamp(p.y,188.f,485.f);DrawRectangle(p.x-78,p.y-4,156,31,ink);text(TextFormat("%s  %.0fm",names[i],dist),p.x,p.y,17,gold,true);}
 DrawCircleLines(640,360,5,WHITE);int close=nearest();if(close>=0&&(close==target||(stage==1&&close>0&&close<4))){DrawRectangle(460,442,360,39,ink);text(stage==1&&!hero?"TAB   /   Switch to Zayn":TextFormat("E   /   %s",names[close]),640,451,20,ice,true);}
 if(flash>0)text("Sequence reset",640,410,22,ORANGE,true);
 DrawRectangle(24,636,1232,62,ink);text(TextFormat("%s   /   %d HP",hero?"ZAYN":"NILA",hp),44,654,22,ice);text("WASD  Move     SHIFT  Sprint     SPACE  Jump     TAB  Switch     E  Use     ESC  Pause",325,657,18);
}
void menu(){DrawRectangle(0,0,1280,720,Fade(BLACK,.34));DrawRectangle(0,0,665,720,Fade(ink,.87));DrawRectangle(65,106,65,3,gold);text("C A I R O     /     E G Y P T                                      05",65,133,19,gold);text(mode==0?"COLLISION":mode==2?"PAUSED":mode==3?"SIGNAL LOST":"TRANSMITTED",60,189,65,WHITE,false,true);
 text(mode==4?"The engine draws power from a broken realm.":mode==3?"The archive has fallen.":"The Secret Alliance",67,287,24,ice);
 text(mode==4?"NEXT SIGNAL    /    SHATTERED OUTPOST":mode==3?"Checkpoint saved at the data chamber.":"Beneath the observatory, two worlds overlap.",67,337,19);
 DrawRectangle(66,421,500,65,gold);text(mode==0?"ENTER      Begin mission":mode==2?"ENTER      Resume":mode==3?"ENTER      Retry checkpoint":"ENTER      Replay mission",87,440,24,ink);
 if(mode==0)text(lang?"L     Dialogue: Sinhala":"L     Dialogue: English",68,514,22);else text("M     Return to title",68,514,22);text("Q     Quit to desktop",68,563,22);text("FIRST PERSON    /    HEADPHONES RECOMMENDED",68,663,15,gold);}
int main(int argc,char**argv){SetConfigFlags(FLAG_MSAA_4X_HINT);InitWindow(1280,720,"Collision | The Secret Alliance");ChangeDirectory(GetApplicationDirectory());SetExitKey(KEY_NULL);SetTargetFPS(60);InitAudioDevice();audio=IsAudioDeviceReady();build();font=LoadFontEx("data/sans.ttf",42,nullptr,0);title=LoadFontEx("data/serif.ttf",88,nullptr,0);SetTextureFilter(font.texture,TEXTURE_FILTER_BILINEAR);SetTextureFilter(title.texture,TEXTURE_FILTER_BILINEAR);
 for(int l=0;l<2;l++)for(int i=0;i<5;i++){subs[l][i]=LoadTexture(TextFormat("data/M05_%s_00%d_%s.png",who[i],i+1,l?"SI":"EN"));if(audio)talk[l][i]=LoadSound(TextFormat("data/M05_%s_00%d_%s.wav",who[i],i+1,l?"SI":"EN"));}
 if(audio){int k=0;for(auto f:{"chime","pulse","quake","step"})fx[k++]=LoadSound(TextFormat("data/%s.wav",f));music=LoadMusicStream("data/vault.wav");PlayMusicStream(music);}
 bool test=argc>1&&!strcmp(argv[1],"--test");int frame=0;
 while(!WindowShouldClose()){float dt=min(.05f,GetFrameTime());clockT+=dt;if(audio)UpdateMusicStream(music);
 if(mode!=1){if(IsKeyPressed(KEY_Q))break;if(mode==0&&IsKeyPressed(KEY_L))lang^=1;if(IsKeyPressed(KEY_M)){mode=0;say(-1);}if(IsKeyPressed(KEY_ENTER)){if(mode==2){mode=1;DisableCursor();}else reset(mode==3);}}
 else{if(IsKeyPressed(KEY_ESCAPE)){mode=2;EnableCursor();}auto m=GetMouseDelta();yaw+=clamp(m.x,-140.f,140.f)*.0027f+dt*2*(IsKeyDown(KEY_RIGHT)-IsKeyDown(KEY_LEFT));pitch=clamp(pitch-m.y*.0027f,-1.3f,1.3f);flash-=dt;timer-=dt;
 move(dt,IsKeyDown(KEY_W)-IsKeyDown(KEY_S),IsKeyDown(KEY_D)-IsKeyDown(KEY_A),IsKeyPressed(KEY_SPACE));if(IsKeyPressed(KEY_TAB)){hero^=1;sound(1);}if(IsKeyPressed(KEY_E))act(nearest());}
 V eye=pos+V{0,1.65,0};if(mode==0)eye={2.5f+.5f*sinf(clockT*.3f),2.3f,8};V look=mode==0?V{-2,2,0}:eye+V{sinf(yaw)*cosf(pitch),sinf(pitch),-cosf(yaw)*cosf(pitch)};Camera3D cam{eye,look,{0,1,0},66,CAMERA_PERSPECTIVE};
 BeginDrawing();ClearBackground(ink);scene(cam);if(mode!=1)menu();else{hud(cam);if(timer>0&&line>=0){DrawRectangle(50,505,1180,114,ink);text(who[line],640,515,19,gold,true);DrawTexture(subs[lang][line],65,537,WHITE);}}EndDrawing();
 if(test){frame++;if(frame==2){TakeScreenshot("menu.png");reset(false);}if(frame==4){TakeScreenshot("play.png");for(int i=0;i<300;i++)move(.016,1,0,false);if(nearest()!=0||pos.z<2)return 11;act(nearest());hero=1;act(2);if(seq)return 12;for(int i:order){pos=altar[i]+V{1.6,0,0};act(nearest());}if(stage!=2)return 13;for(int i=0;i<130;i++)move(.016,0,0,false);pos={0,0,-9};for(int i=0;i<100;i++)move(.016,1,0,false);if(nearest()!=4)return 14;act(nearest());yaw=PI;for(int i=0;i<465;i++)move(.016,1,i>=150&&i<195?1:0,false);if(mode!=3)return 15;reset(true);for(int i=0;i<445;i++){bool jump=false;for(int j=0;j<4;j++)if(abs(pos.z-hazard(j)+1.7)<.05)jump=true;move(.016,1,i>=150&&i<195?1:0,jump);}if(nearest()!=5||hp!=100)return 16;act(nearest());for(int i=0;i<180;i++)move(.016,-1,0,false);act(nearest());if(mode!=4)return 17;}if(frame==6)break;}}
 if(audio)CloseAudioDevice();CloseWindow();return 0;}
