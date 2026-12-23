/* ARM Linux framebuffer prototype, no libc dependency. */
void *memset(void *p,int c,unsigned n){volatile unsigned char *q=p;while(n--)*q++=c;return p;}
typedef unsigned int U; typedef unsigned short S;
static long sc(long n,long a,long b,long c,long d,long e,long f){register long r0 asm("r0")=a,r1 asm("r1")=b,r2 asm("r2")=c,r3 asm("r3")=d,r4 asm("r4")=e,r5 asm("r5")=f,r7 asm("r7")=n;asm volatile("svc 0":"+r"(r0):"r"(r1),"r"(r2),"r"(r3),"r"(r4),"r"(r5),"r"(r7):"memory");return r0;}
#define C(n,a,b,c) sc(n,(long)(a),(long)(b),(long)(c),0,0,0)
static S screen[240][320]; static int boards[4][99],active,x,y,target,left=396,miss,quit,bx[4],by[4],initial[4],target_initial[99],rot[4][99],style[4][99],pack=2,menu=1,choice,quick,grid=11,rows=9,nb=4,difficulty,quicksize=7,boardcount=4,timed=0,clearfound=1,musicmode=0,musicvol=50,soundvol=50,elapsed,found[4][99],customtypes=30,customrot=2,customstyle=4; static U rng=12345;
#define board boards[active]
static U rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void rect(int x,int y,int w,int h,S c){for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)if(i>=0&&i<320&&j>=0&&j<240)screen[j][i]=c;}
static const unsigned char font[36][5]={{7,5,5,5,7},{2,6,2,2,7},{7,1,7,4,7},{7,1,7,1,7},{5,5,7,1,1},{7,4,7,1,7},{7,4,7,5,7},{7,1,1,1,1},{7,5,7,5,7},{7,5,7,1,7},{2,5,7,5,5},{6,5,6,5,6},{7,4,4,4,7},{6,5,5,5,6},{7,4,6,4,7},{7,4,6,4,4},{7,4,5,5,7},{5,5,7,5,5},{7,2,2,2,7},{1,1,1,5,7},{5,5,6,5,5},{4,4,4,4,7},{5,7,7,5,5},{5,7,7,7,5},{7,5,5,5,7},{7,5,7,4,4},{7,5,5,7,1},{6,5,6,5,5},{7,4,7,1,7},{7,2,2,2,2},{5,5,5,5,7},{5,5,5,5,2},{5,5,7,7,5},{5,5,2,5,5},{5,5,2,2,2},{7,1,2,4,7}};
static void glyph(int x,int y,char ch,int z,S c){int n=ch>='0'&&ch<='9'?ch-'0':ch>='A'&&ch<='Z'?ch-'A'+10:-1;if(n<0)return;for(int j=0;j<5;j++)for(int i=0;i<3;i++)if(font[n][j]&(4>>i))rect(x+i*z,y+j*z,z,z,c);}
static void text(int x,int y,const char *s,S c){for(;*s;s++,x+=4)glyph(x,y,*s,1,c);}
static void number(int cx,int y,int n,int z,S c){char b[10];int k=0;do{b[k++]='0'+n%10;n/=10;}while(n);int x=cx-(k*4*z-z)/2;while(k) {glyph(x,y,b[--k],z,c);x+=4*z;}}
static void surround(int x,int y,int w,int h,int n,int max,S c){int total=2*w+2*h-4,k=0,limit=max?total*n/max:0;for(int i=0;i<w;i++,k++)rect(x+i,y,1,1,k<limit?c:0x2104);for(int j=1;j<h;j++,k++)rect(x+w-1,y+j,1,1,k<limit?c:0x2104);for(int i=w-2;i>=0;i--,k++)rect(x+i,y+h-1,1,1,k<limit?c:0x2104);for(int j=h-2;j>0;j--,k++)rect(x,y+j,1,1,k<limit?c:0x2104);}
#include "assets.h"
#include "hudnames.h"
#include "newpacks.h"
#define PACK_COUNT 6
static const char *packnames[]={"ORIGINAL","ALT","OG REMIX","EMOJI","ICONIC OLD","ICONIC"};
#define SPR(p,t,i) ((p)>=3?newsprites[(p)-3][t][i]:sprites[p][t][i])
#define HNAME(p,t) ((p)>=3?newnames[(p)-3][t]:hudnames[(p)==1?1:0][t])
#include "defaultcolors.h"
#include "audio_assets.h"
#include "game_music_fast.h"
#include "adpcm.h"
static unsigned game_track=14, game_music_pos;
static const S colors[]={0xffff,0xffe0,0x07ff,0xf81f,0x07e0,0xf800,0xfd20,0x7bef,0x7dff};
static void scaledicon(int x,int y,int t,int mono,int r,int st,int size){for(int j=0;j<size;j++)for(int i=0;i<size;i++){int u=i*26/size,v=j*26/size, a=u,b=v;if(r==1){u=b;v=25-a;}if(r==2){u=25-a;v=25-b;}if(r==3){u=25-b;v=a;}S c=SPR(pack,t,v*26+u);if(c){int px=x+i-size/2,py=y+j-size/2; S ink=mono?(pack?c:defaults[t]):pack?c:st?colors[(t+st)%9]:defaults[t]; if(pack>=3 && px>=0 && px<320 && py>=0 && py<240){S bg=screen[py][px]; int l=((ink>>11)&31)*2+((ink>>5)&63)*5+(ink&31), bl=((bg>>11)&31)*2+((bg>>5)&63)*5+(bg&31); if(l<bl+65 && l>bl-65){int rr=(ink>>11)&31,gg=(ink>>5)&63,bb=ink&31; if(bl<210){rr=(rr+31)/2;gg=(gg+63)/2;bb=(bb+31)/2;}else{rr/=2;gg/=2;bb/=2;}ink=(rr<<11)|(gg<<5)|bb;}}rect(px,py,1,1,ink);}}}
static void icon(int x,int y,int t,int mono,int r,int st){scaledicon(x,y,t,mono,r,st,26);}
#include "hudfont.h"
static void bigglyph(int x,int y,char ch,int w,int h,S c,int gradient){int n=ch>='0'&&ch<='9'?ch-'0':ch>='A'&&ch<='Z'?ch-'A'+10:-1;if(ch=='-'){rect(x,y+h/2,w,1,c);return;}if(ch=='.'){rect(x+w/2,y+h-2,2,2,c);return;}if(ch=='/'){for(int j=0;j<h;j++)rect(x+w-1-j*(w-1)/h,y+j,1,1,c);return;}if(ch=='!'){rect(x+w/2,y,2,h-3,c);rect(x+w/2,y+h-2,2,2,c);return;}if(n<0)return;int fi=-1;for(unsigned k=0;k<sizeof(hudfonts)/sizeof(hudfonts[0]);k++)if(hudfonts[k].w==w&&hudfonts[k].h==h){fi=k;break;}for(int j=0;j<h;j++){S col=c;if(gradient){int f=31*(h-1-j)/(h-1);int r=(c>>11)&31,g=(c>>5)&63,b=c&31;col=((r+(31-r)*f/31)<<11)|((g+(63-g)*f/31)<<5)|(b+(31-b)*f/31);}for(int i=0;i<w;i++)if(fi>=0?(hudfonts[fi].bits[n][j]&(1U<<i)):(font[n][j*5/h]&(4>>(i*3/w))))rect(x+i,y+j,1,1,col);}}
static int hudtheme=1,missflash;
static const char *themes[]={"BLACK","WHITE"};
static S hudbg(void){return hudtheme?0xffff:0;}
static S hc(S dark,S light){return hudtheme?light:dark;}
static void hudicon(int t){if(hudtheme){for(int j=0;j<26;j++)for(int i=0;i<26;i++)if(SPR(pack,t,j*26+i)){rect(289+i,32+j,3,3,0x2104);}}icon(303,46,t,1,0,0);}
/* 33px HUD: two 15px digits with a 1px gap, 12px high each. */
static void timerdigit(int x,int y,int d,int h,S c){static const unsigned char bits[10][7]={{14,17,17,17,17,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}};for(int j=0;j<h;j++)for(int i=0;i<15;i++)if(bits[d][j*7/h]&(16>>(i/3)))rect(x+i,y+j,1,1,c);}
static void hudtimer(void){
 if(timed){int m=(elapsed/60)%100,sec=elapsed%60;timerdigit(288,1,m/10,12,hc(0xffff,0x18c3));timerdigit(304,1,m%10,12,hc(0xffff,0x18c3));timerdigit(288,15,sec/10,12,hc(0x07ff,0x0237));timerdigit(304,15,sec%10,12,hc(0x07ff,0x0237));}
 else {for(int j=-8;j<=8;j++)for(int i=-15;i<=15;i++){int u=i<0?i+7:i-7;int d=u*u+j*j;if(d>=25&&d<=64)rect(303+i,14+j,1,1,hc(0xffff,0x18c3));}}
}
static void vertical(int x,int y,int n,S c){char b[3];int k=0;do{b[k++]='0'+n%10;n/=10;}while(n&&k<3);while(k){bigglyph(x,y,b[--k],15,17,c,!hudtheme);y+=18;}}
static int count_target(void){int n=0;if(target<0)return 0;for(int b=0;b<nb;b++)for(int i=0;i<grid*rows;i++)n+=boards[b][i]==target&&!found[b][i];return n;}
static int remaining(int b){int n=0;for(int i=0;i<grid*rows;i++)n+=boards[b][i]>=0&&!found[b][i];return n;}
static void next(void){if(count_target())return;for(int t=0;t<99;t++){target=t;if(count_target())return;}target=-1;}
static void switchboard(int d){bx[active]=x;by[active]=y;active=(active+d+nb)%nb;x=bx[active];y=by[active];}
/* Shared wide HUD for all small grids. */
static int wide_left,wide_center;
static S misscolor(void){int f=miss>10?10:miss;S a=hc(0x8410,0x4208),b=hc(0xf800,0xa004);return (((((a>>11)&31)*(10-f)+((b>>11)&31)*f)/10)<<11)|(((((a>>5)&63)*(10-f)+((b>>5)&63)*f)/10)<<5)|(((a&31)*(10-f)+(b&31)*f)/10);}

static void wide_text(int y,const char *s,int w,int h,S c){int n=0;while(s[n])n++;int a=wide_center-(n*(w+1)-1)/2;for(int i=0;i<n;i++)bigglyph(a+i*(w+1),y,s[i],w,h,c,0);}
static void wide_count(int y,const char *label,int n,S c){wide_text(y,label,6,9,c);char b[3];int k=0;if(n>=10)b[k++]='0'+n/10;b[k++]='0'+n%10;b[k]=0;wide_text(y+14,b,15,22,c);}
static void wide_hud(int row_y,int cell){S ink=hc(0xffff,0x18c3),cyan=hc(0x07ff,0x0237);wide_left=grid*cell;wide_center=wide_left+(320-wide_left)/2;rect(wide_left,0,320-wide_left,240,hudbg());rect(wide_left,row_y,2,cell,hc(0xffe0,0xb440));if(timed){int m=(elapsed/60)%100,s=elapsed%60;timerdigit(wide_center-35,5,m/10,17,ink);timerdigit(wide_center-18,5,m%10,17,ink);rect(wide_center-1,9,3,3,ink);rect(wide_center-1,16,3,3,ink);timerdigit(wide_center+4,5,s/10,17,cyan);timerdigit(wide_center+21,5,s%10,17,cyan);}else{for(int j=-9;j<=9;j++)for(int i=-17;i<=17;i++){int u=i<0?i+8:i-8,d=u*u+j*j;if(d>=42&&d<=81)rect(wide_center+i,14+j,1,1,ink);}}if(target>=0){if(hudtheme)for(int j=0;j<44;j++)for(int i=0;i<44;i++)if(SPR(pack,target,(j*26/44)*26+i*26/44))rect(wide_center-23+i,32+j,3,3,0x2104);scaledicon(wide_center,55,target,1,0,0,44);const char *name=HNAME(pack,target);int n=0;while(name[n])n++;wide_text(83,name,n>8?7:9,13,hc(0xfc1a,0x900b));}wide_count(105,"REMAINING",count_target(),hc(0xffe0,0x9320));rect(wide_center-35,146,70,40,hudtheme?(missflash?0xfbcf:0xfdb9):(missflash?0xf81f:0x780c));wide_text(149,"MISSES",6,9,hc(0xfc1a,0xa004));if(miss){char b[3];int n=miss>99?99:miss;if(n>=10){b[0]='0'+n/10;b[1]='0'+n%10;b[2]=0;}else{b[0]='0'+n;b[1]=0;}wide_text(163,b,15,22,hc(0xfc1a,0xa004));}wide_count(193,"TOTAL",left,cyan);}
static void draw(unsigned frame){rect(0,0,320,240,0);int cell=quick?234/grid:26, art=quick?cell-2:26;int wide=quick;int ox=wide?0:(286-grid*cell)/2,oy=(240-rows*cell)/2;for(int i=0;i<grid*rows;i++){int a=ox+(i%grid)*cell,b=oy+(i/grid)*cell;if(clearfound&&found[active][i])continue;int st=style[active][i];if(st>=2)rect(a+1,b+1,cell-2,cell-2,(colors[st]&0xe79c)>>2);if(board[i]>=0&&(!clearfound||!found[active][i]))scaledicon(a+cell/2,b+cell/2,board[i],0,rot[active][i],st,art);}int a=ox+x*cell,b=oy+y*cell;for(int j=0;j<2;j++)for(int i=0;i<2;i++){int xx=a+i*(cell-1),yy=b+j*(cell-1);rect(xx-(i?5:0),yy,6,1,0xffe0);rect(xx,yy-(j?5:0),1,6,0xffe0);}rect(a,oy-3,cell,3,0xffe0);rect(a,oy+rows*cell,cell,3,0xffe0);rect(ox+grid*cell,b,1,cell,0xffe0);if(wide){wide_hud(b,cell);return;}rect(287,0,33,240,hudbg());hudtimer();if(target>=0){hudicon(target);const char *s=HNAME(pack,target);int n=0;while(s[n])n++;int h=126/n-1;if(h>20)h=20;int w=h>=14?12:9;for(int i=0;i<n;i++)bigglyph(288,65+i*(h+1),s[i],w,h,hc(0xfc1a,0x900b),0);vertical(304,65,count_target(),hc(0xffe0,0x9320));}int mh=miss>=10?36:18,my=(65+(count_target()>=10?36:18)+147-mh)/2;rect(303,my,17,mh,hudtheme?(missflash?0xfbcf:0xfdb9):(missflash?0xf81f:0x780c));if(miss)vertical(304,my,miss>99?99:miss,hc(0xfc1a,0xa004));vertical(304,147,left,hc(0x07ff,0x0237));if(nb>1)for(int i=0;i<nb;i++){int xx=288+(i%2)*16,yy=206+(i/2)*16;int h=14*remaining(i)/(grid*rows);rect(xx,yy,14,14,0x1082);rect(xx,yy+14-h,14,h,i==active?0xb500:0x6b4d);bigglyph(xx+3,yy+2,'1'+i,8,10,65535,0);}}

struct event{long sec,usec;unsigned short type,code;int value;};

static S saved[240][320];
static void logstr(const char *s){(void)s;}
static void lognum(unsigned n){(void)n;}
static void logevent(int i,struct event *e){logstr("event");lognum(i);logstr(" type=");lognum(e->type);logstr(" code=");lognum(e->code);logstr(" value=");if(e->value<0){logstr("-");lognum(0U-(U)e->value);}else lognum(e->value);logstr("\n");}
static void copyout(long m,unsigned stride,unsigned *v,S src[240][320]){for(int j=0;j<240;j++){volatile S *p=(S*)(m+(j+v[5])*stride+v[4]*2);for(int i=0;i<320;i++)p[i]=src[j][i];}}
static int fx, tone, music=1, pressed[128], streak; static unsigned fxpos; static int effect=-1; static void play(int e){if(effect==7 && e>=3 && e<=5)return;effect=e;fxpos=0;}
static int customsize=11;
static int mode, page, paused, completed, ticks, beststreak, groups, totalgroups, attempts; static int queuedfx=-1; static unsigned anim;
static const int types[]={15,30,45,65,90}, rotations[]={1,2,3,4,4}, styles[]={2,4,6,7,9};
static const char *diffs[]={"EASY","NORMAL","TRICKY","TOUGH","INSANE"};
static U game_seed, replay_seed;
#define RECORD_MAX 256
struct rec {U seed; int mode,diff,size,boards,pack,clear,time,miss,streak;};
static struct {U magic, count; int settings[12]; struct rec r[RECORD_MAX];} data;
static char initials[4]="AAA", entry[4]="AAA";
struct score {int time,miss,streak; char name[4];};
static struct {U magic; char name[4]; struct score extra[RECORD_MAX][3]; int counts[RECORD_MAX];} scores;
static int pending=-1, editing=0, letter=0, settings_edit=0;
static int record_mode,record_diff,record_index,record_detail,save_error;
static void save_data(void){data.magic=0x39390201;int v[]={pack,hudtheme,musicmode,musicvol,soundvol,timed,clearfound,quicksize,boardcount,difficulty,customsize,customtypes};for(int i=0;i<12;i++)data.settings[i]=v[i];int f=C(5,"GAME.TMP",577,0644);if(f<0){save_error=1;return;}int n=C(4,f,&data,sizeof data);scores.magic=0x39390301;for(int i=0;i<4;i++)scores.name[i]=initials[i];int sn=C(4,f,&scores,sizeof scores);int ok=C(118,f,0,0);C(6,f,0,0);save_error=sn!=sizeof scores||n!=sizeof data||ok<0||C(38,"GAME.TMP","GAME.DAT",0)<0;}
static void load_data(void){int legacy=0;int f=C(5,"GAME.DAT",0,0);if(f==-2){legacy=1;f=C(5,"99things.dat",0,0);}if(f<0)return;int n=C(3,f,&data,sizeof data);int sn=C(3,f,&scores,sizeof scores);C(6,f,0,0);if(n!=sizeof data||data.magic!=0x39390201||data.count>RECORD_MAX){memset(&data,0,sizeof data);return;}if(sn!=sizeof scores||scores.magic!=0x39390301){memset(&scores,0,sizeof scores);for(unsigned i=0;i<data.count;i++){scores.counts[i]=1;scores.extra[i][0]=(struct score){data.r[i].time,data.r[i].miss,data.r[i].streak,"AAA"};}}else {for(int i=0;i<3;i++)if(scores.name[i]>='A'&&scores.name[i]<='Z')initials[i]=scores.name[i];for(unsigned i=0;i<data.count;i++)if(scores.counts[i]<1||scores.counts[i]>3)scores.counts[i]=1;}int *v=data.settings;if(v[0]>=0&&v[0]<PACK_COUNT)pack=v[0]==4?5:v[0];if(v[1]>=0&&v[1]<2)hudtheme=v[1];if(v[2]>=0&&v[2]<4)musicmode=v[2];if(v[3]>=0&&v[3]<=100)musicvol=v[3];if(v[4]>=0&&v[4]<=100)soundvol=v[4];timed=!!v[5];clearfound=!!v[6];if(v[7]>=4&&v[7]<=7)quicksize=v[7];if(v[8]>=1&&v[8]<=4)boardcount=v[8];if(v[9]>=0&&v[9]<5)difficulty=v[9];if((v[10]>=4&&v[10]<=7)||v[10]==11)customsize=v[10];if(v[11]>=5&&v[11]<=90)customtypes=v[11];if(legacy){save_data();if(!save_error)C(10,"99things.dat",0,0);}}
static int better(int t,int m,struct score *q){return t<q->time||(t==q->time&&m<q->miss);}
static int puzzle_index(void){for(unsigned i=0;i<data.count;i++){struct rec *r=&data.r[i];if(r->seed==game_seed&&r->mode==mode&&r->diff==difficulty&&r->size==grid&&r->boards==nb&&r->pack==pack&&r->clear==clearfound)return i;}return -1;}
static int rank_score(int i){if(i<0)return 0;int n=scores.counts[i];for(int j=0;j<n;j++){struct score *q=&scores.extra[i][j];if(q->time==elapsed&&q->miss==miss)return -1;if(better(elapsed,miss,q))return j;}return n<3?n:-1;}
static void record_game(void){pending=-1;editing=0;if(!timed||mode==2)return;int i=puzzle_index();if(i<0&&data.count>=RECORD_MAX){save_error=1;return;}pending=rank_score(i);for(int j=0;j<4;j++)entry[j]=initials[j];}
static void commit_score(void){if(pending<0)return;int i=puzzle_index();if(i<0){i=data.count++;data.r[i]=(struct rec){game_seed,mode,difficulty,grid,nb,pack,clearfound,elapsed,miss,beststreak};scores.counts[i]=0;}int n=scores.counts[i];if(n<3)n++;for(int j=n-1;j>pending;j--)scores.extra[i][j]=scores.extra[i][j-1];struct score *q=&scores.extra[i][pending];*q=(struct score){elapsed,miss,beststreak,"AAA"};for(int j=0;j<4;j++)q->name[j]=entry[j];scores.counts[i]=n;data.r[i].time=scores.extra[i][0].time;data.r[i].miss=scores.extra[i][0].miss;data.r[i].streak=scores.extra[i][0].streak;pending=-1;save_data();}
static struct rec *record_at(int n){for(unsigned i=0;i<data.count;i++)if(data.r[i].mode==record_mode&&data.r[i].diff==record_diff){if(!n--)return &data.r[i];}return 0;}
static void startgame(void){long ts[2]={0};C(263,1,ts,0);game_seed=replay_seed?replay_seed:(rnd()^(U)ts[0]^(U)ts[1]^anim);if(!game_seed)game_seed=1;replay_seed=0;rng=game_seed;game_track=(game_track+1)%(sizeof(game_lengths)/sizeof(game_lengths[0]));game_music_pos=0;music=1;effect=-1;streak=0;missflash=0;quick=mode==0||(mode==2&&customsize!=11);grid=quick?(mode==2?customsize:quicksize):11;rows=quick?grid:9;nb=quick?1:boardcount;left=nb*grid*rows;miss=active=x=y=elapsed=ticks=paused=completed=beststreak=groups=attempts=0;queuedfx=-1;int pool[99];for(int t=0;t<99;t++){target_initial[t]=0;pool[t]=t;}for(int t=98;t>0;t--){int j=rnd()%(t+1),v=pool[t];pool[t]=pool[j];pool[j]=v;}int n=mode==2?customtypes:types[difficulty];if(n<(quick?5:15))n=quick?5:15;if(n>90)n=90;if(quick&&n>grid*rows)n=grid*rows;int slot=0;for(int b=0;b<nb;b++){bx[b]=by[b]=0;for(int i=0;i<grid*rows;i++){int t=pool[slot<n?slot:rnd()%n];slot++;while(target_initial[t]>=99)t=pool[rnd()%n];boards[b][i]=t;found[b][i]=0;target_initial[t]++;rot[b][i]=rnd()%(mode==2?customrot:rotations[difficulty]);style[b][i]=rnd()%(mode==2?customstyle:styles[difficulty]);}}totalgroups=n;for(int b=0;b<nb;b++)for(int i=grid*rows-1;i>0;i--){int j=rnd()%(i+1),v=boards[b][i];boards[b][i]=boards[b][j];boards[b][j]=v;}target=pool[0];next();menu=0;streak=0;play(mode==1&&difficulty==4?10:2);}
static void large(int x,int y,const char*s,int z,S c){for(;*s;s++,x+=(z==2?9:4*z)) {if(z==2)bigglyph(x,y,*s,8,10,c,0);else glyph(x,y,*s,z,c);}}
static void line(int i,const char *s,const char *v){int yy=page==4?56+i*18:page==3?56+i*20:65+i*24;S c=i==choice?0xffe0:65535;if(i==choice){int a=22+(anim/4)%4;for(int j=0;j<7;j++)rect(a,yy+j,7-j,1,c);}large(40,yy,s,2,c);if(v){large(200,yy,v,2,c);if(page==3){for(int j=0;j<5;j++){rect(190+j,yy+5-j,1,2*j+1,c);rect(300-j,yy+5-j,1,2*j+1,c);}}}}
static const char *onoff(int v){return v?"ON":"OFF";}
static const char *numstr(int n){static char b[4];int i=3;b[i]=0;do{b[--i]='0'+n%10;n/=10;}while(n);return b+i;}
static int lines(void){return page==0?6:page==1?6:page==2?6:page==3?9:page==4?9:2;}
#include "logo.h"
static void draw_brand(void){for(int j=0;j<40;j++)for(int i=0;i<40;i++)screen[184+j][270+i]=menu_logo_small[j][i];for(int j=0;j<9;j++)for(int i=0;i<88;i++)if(brand_caption[j][i])screen[230+j][224+i]=0xffff;}
static void title_logo(void){const char *t="99THINGS!";for(int k=0;k<9;k++){int n=t[k]=='!'?-1:t[k]>='A'?t[k]-'A'+10:t[k]-'0';if(t[k]=='N'){for(int j=0;j<5;j++)for(int i=0;i<5;i++)if(i==0||i==4||i==j){S c=colors[(anim/8+k+j/2)%9];rect(17+k*32+i*5,10+j*8,5,7,c);}continue;}for(int j=0;j<5;j++)for(int i=0;i<3;i++){int on=n<0?(i==1&&j!=3):((t[k]=='N'?( (j==2?7:j==1?7:5)&(4>>i)):font[n][j]&(4>>i)));if(on){int xx=17+k*32+i*9,yy=10+j*8;S c=colors[(anim/8+k+j/2)%9];rect(xx,yy,8,7,c);rect(xx+7,yy,1,7,(c&0xe79c)>>1);rect(xx,yy+6,8,1,(c&0xe79c)>>1);}}}}
static int audio_status, audio_fd=-1, test_frames, channels=1,rate=22050, write_result;
static int aerr[3],oerr[3],astage[3],ostage[3],mixerr[2];
static int audio_open(void);
static void signednum(int x,int y,int n){if(n<0){rect(x,y+2,3,1,0xffff);n=-n;}number(x+17,y,n,1,0xffff);}


static int max_types(void){return customsize==11?90:customsize*customsize;}
static int min_types(void){return customsize==11?15:5;}
static void clamp_types(void){if(customtypes<min_types())customtypes=min_types();if(customtypes>max_types())customtypes=max_types();}
static int setup_y(int i){return 59+i*17+((page==1||page==2)&&i>=2?39:0);}
static void outline(int x,int y,int w,int h,S c){rect(x,y,w,1,c);rect(x,y+h-1,w,1,c);rect(x,y,1,h,c);rect(x+w-1,y,1,h,c);}
static void setup(int i,const char *label,const char *v,int kind,int val,int lo,int hi,int enabled){int y=setup_y(i);S c=!enabled?0x630c:i==choice?0xffe0:0xffff;if(i==choice){int x=5+(anim/4)%3;for(int j=0;j<7;j++)rect(x,y+j,7-j,1,c);}large(18,y,label,2,c);if(kind==1){outline(164,y-2,151,14,c);for(int j=0;j<5;j++){rect(168+j,y+4-j,1,2*j+1,c);rect(310-j,y+4-j,1,2*j+1,c);}large(179,y,v,2,c);}else if(kind==2){outline(164,y,76,10,c);rect(166,y+2,72*(val-lo)/(hi-lo),6,enabled?0xffe0:0x630c);large(249,y,v,2,c);}else if(kind==3){outline(166,y-1,12,12,c);if(val){rect(169,y+4,3,3,c);rect(172,y+1,3,6,c);}large(185,y,v,2,c);}}
static const char *sizes[]={"4X4  16","5X5  25","6X6  36","7X7  49","11X9 99"};
static const char *rotlabels[]={"UP","UP LEFT","UP LEFT DOWN","ALL FOUR"};
static void startrow(int i){setup(i,"START GAME",0,0,0,0,0,1);int y=setup_y(i)+4+(anim/3)%3;S c=colors[(anim/8)%9];if(page==1){for(int j=0;j<9;j++)rect(280-j/2,y-7+j,j+1,1,c);rect(278,y+2,3,4,0xf800);}else if(page==2){rect(274,y-7,2,17,c);for(int j=0;j<3;j++)for(int k=0;k<4;k++)rect(276+k*4,y-7+j*4,4,4,(j+k)%2?0xffff:0x4208);}else{rect(282,y-6,2,13,c);for(int j=0;j<7;j++){int w=3+(anim/3)%4;rect(282-w,y-5+j,w,1,c);rect(284,y-5+j,w,1,c);}}}
static void menubg(void){for(int j=0;j<240;j++)rect(0,j,320,1,((j/80)<<11)|((2+j/40)<<5)|(5+j/20));for(int i=0;i<70;i++){int xx=(i*73+13+(anim/(8+i%5)))%320,yy=(i*47+9)%240;rect(xx,yy,1,1,((i+anim/12)%7==0)?0x39e7:0x18c8);}}
static void recname(struct rec *r,char *out){const char *a[]={"SILVER","GOLDEN","COSMIC","ELECTRIC","PURPLE","LUCKY","BLUE","CRIMSON"},*b[]={"BUTTERFLY","MANGO","PENGUIN","COMET","STAR","ROBOT","FLOWER","ROCKET"};const char *p=a[r->seed&7];while(*p)*out++=*p++;*out++=' ';p=b[(r->seed>>3)&7];while(*p)*out++=*p++;*out=0;}
static void recgrade(struct rec *r,char *g){int i=r-data.r;for(int j=0;j<4;j++)g[j]=scores.extra[i][0].name[j];}
static void rectime(int x,int y,int t,S c){number(x,y,t/60,2,c);rect(x+20,y+3,2,2,c);rect(x+20,y+7,2,2,c);glyph(x+25,y,'0'+t%60/10,2,c);glyph(x+33,y,'0'+t%10,2,c);}
static void score_rows(int i,int y,int preview){int n=i<0?0:scores.counts[i];for(int j=0;j<3;j++){int k=j;struct score temp={elapsed,miss,beststreak,"AAA"};for(int z=0;z<4;z++)temp.name[z]=entry[z];struct score *q=0;if(preview&&pending==j)q=&temp;else {if(preview&&pending>=0&&j>pending)k--;if(k<n)q=&scores.extra[i][k];}S c=preview&&pending==j?0xffe0:0xffff;number(16,y+j*15,j+1,2,c);if(q){large(48,y+j*15,q->name,2,c);rectime(108,y+j*15,q->time,c);number(252,y+j*15,q->miss,2,c);}else large(48,y+j*15,"---",2,c);}}
static void records_screen(void){rect(0,52,320,188,0x0845);large(12,56,"RECORDS",2,0xffe0);large(12,72,record_mode?"99THINGS":"QUICK GAME",2,0xffff);large(220,72,diffs[record_diff],2,0xffe0);struct rec *r=record_at(record_index);if(!r){large(12,115,"NO RECORDS",2,0xffff);large(12,210,"B BACK",2,0xffff);return;}char name[32],g[4];if(!record_detail){large(12,90,"GAME NAME",2,0x9cf3);large(193,90,"BEST",2,0x9cf3);large(260,90,"TIME",2,0x9cf3);int first=record_index/6*6;for(int i=0;i<6;i++){struct rec *q=record_at(first+i);if(!q)break;int y=105+i*17;S c=first+i==record_index?0xffe0:0xffff;if(first+i==record_index)rect(4,y-2,312,15,0x294b);recname(q,name);recgrade(q,g);large(12,y,name,2,c);large(193,y,g,2,0x87f0);rectime(260,y,q->time,c);}large(12,211,"A DETAILS  B BACK",2,0xffff);text(12,227,"UP DOWN LIST  LEFT RIGHT LEVEL  L R TYPE",0xffe0);return;}recname(r,name);recgrade(r,g);large(12,90,name,2,0xffe0);large(245,90,g,2,0x87f0);large(12,106,"GRID",2,0xffff);large(65,106,r->size==11?"11X9":sizes[r->size-4],2,0xffff);large(180,106,"BOARDS",2,0xffff);number(275,106,r->boards,2,0xffff);large(12,122,"TIME",2,0xffff);rectime(260,122,r->time,0xffe0);large(12,138,"MISSES",2,0xffff);number(110,138,r->miss,2,0xffff);large(160,138,"STREAK",2,0xffff);number(280,138,r->streak,2,0xffff);large(12,154,"CLEAR",2,0xffff);large(75,154,onoff(r->clear),2,0xffff);large(160,154,packnames[r->pack>=0&&r->pack<PACK_COUNT?r->pack:0],2,0xffff);large(12,170,"ROTATE",2,0xffff);number(85,170,rotations[r->diff],2,0xffff);large(160,170,"STYLE",2,0xffff);number(230,170,styles[r->diff],2,0xffff);rect(0,120,320,88,0x0845);large(12,122,"TOP 3   TIME      MISSES",2,0xffe0);score_rows(r-data.r,137,0);large(12,185,packnames[r->pack>=0&&r->pack<PACK_COUNT?r->pack:0],2,0xffff);large(150,185,r->clear?"CLEAR ON":"CLEAR OFF",2,0xffff);large(12,210,"A REPLAY  B LIST",2,0xffe0);}
static int brand_focus;
static void aboutline(int y,const char *s,S c){int n=0;while(s[n])n++;large((320-n*9)/2,y,s,2,c);}
static void aboutscreen(void){rect(0,52,320,188,0);aboutline(56,"ABOUT",0xffe0);aboutline(72,"CREATED USING CHATGPT",0xffff);aboutline(86,"BASED ON THE DOS GAME 99THINGS!",0xffff);aboutline(100,"AVAILABLE AT 4AM.ORG/99",0x67ff);aboutline(118,"ART AND MUSIC CREDITS",0xffe0);aboutline(132,"SIMPLE ICONS AND COREUI - CC0",0xffff);aboutline(145,"MICROSOFT FLUENT EMOJI - MIT",0xffff);aboutline(158,"DUCKHIVE - CC0 GAME MUSIC VOL 1",0xffff);aboutline(171,"ORIGINAL MUSIC AND FX - CHATGPT",0xffff);aboutline(190,"THIS IS A FUN REMIX PROJECT AND",0xfbf0);aboutline(203,"IS NOT INTENDED TO BE A",0xfbf0);aboutline(216,"COMMERCIAL RELEASE",0xfbf0);text(144,232,"B BACK",0xffff);}
static void drawmenu(void){menubg();title_logo();if(page==6){aboutscreen();return;}if(page==5){records_screen();if(save_error)text(18,232,"RECORD STORAGE FULL OR SAVE FAILED",0xf800);return;}const char *help="LEFT RIGHT TO CHANGE";if(page==0){int saved_choice=choice;if(brand_focus)choice=-1;line(0,"QUICK GAME",0);line(1,"99THINGS GAME",0);line(2,"CUSTOM GAME",0);line(3,"RECORDS",0);line(4,"SETTINGS",0);line(5,"EXIT",0);choice=saved_choice;int old=pack;for(int i=0;i<3;i++){int q=(anim/3+i*11)%32;if(q>16)q=32-q;pack=1+(i+anim/160)%(PACK_COUNT-1);scaledicon(245+(i%2)*42,82+i*34+q/2,(i*29+anim/160*7)%99,1,(anim/40+i)%4,0,34);}pack=old;draw_brand();if(brand_focus){rect(267,181,46,2,0xffe0);rect(267,225,46,2,0xffe0);rect(267,181,2,46,0xffe0);rect(311,181,2,46,0xffe0);}else text(252,174,"RIGHT ABOUT",0xffff);return;}if(page==1||page==2){setup(0,page==1?"BOARD SIZE":"BOARDS",page==1?sizes[quicksize-4]:numstr(boardcount),1,0,0,0,1);setup(1,"DIFFICULTY",diffs[difficulty],1,0,0,0,1);setup(2,"TIMED GAME",onoff(timed),3,timed,0,0,1);setup(3,"CLEAR FOUND",onoff(clearfound),3,clearfound,0,0,1);startrow(4);setup(5,"BACK",0,0,0,0,0,1);{int n=types[difficulty];if(page==1&&n>quicksize*quicksize)n=quicksize*quicksize;rect(18,91,297,32,0x2104);large(76,94,numstr(n),2,0xffff);large(103,94,"DIFFERENT THINGS",2,0xffff);large(72,109,numstr(rotations[difficulty]),2,0xffe0);large(81,109,"X ROTATE",2,0xffe0);large(171,109,numstr(styles[difficulty]),2,0xffe0);large(180,109,"X STYLE",2,0xffe0);}if(choice==0)help=page==1?"CHOOSE GRID SIZE":"CHOOSE NUMBER OF BOARDS";}else if(page==3){setup(0,"BOARD SIZE",sizes[customsize==11?4:customsize-4],1,0,0,0,1);setup(1,"THINGS",numstr(customtypes),2,customtypes,min_types(),max_types(),1);setup(2,"BOARDS",numstr(customsize==11?boardcount:1),1,0,0,0,customsize==11);setup(3,"ROTATIONS",rotlabels[customrot-1],1,0,0,0,1);setup(4,"STYLES",numstr(customstyle),2,customstyle,1,9,1);setup(5,"TIMED GAME",onoff(timed),3,timed,0,0,1);setup(6,"CLEAR FOUND",onoff(clearfound),3,clearfound,0,0,1);startrow(7);setup(8,"BACK",0,0,0,0,0,1);if(choice==1)help="CHOOSE NUMBER OF DIFFERENT THINGS";if(choice==2&&customsize!=11)help="MULTIPLE BOARDS ONLY IN 99THINGS";}else if(page==4){const char *m[]={"ALL","MENU","GAME","OFF"};setup(0,"TIMED GAME",onoff(timed),3,timed,0,0,1);setup(1,"CLEAR FOUND",onoff(clearfound),3,clearfound,0,0,1);setup(2,"MUSIC",m[musicmode],1,0,0,0,1);setup(3,"MUSIC VOL",numstr(musicvol),2,musicvol,0,100,1);setup(4,"SOUND VOL",numstr(soundvol),2,soundvol,0,100,1);setup(5,"ART",packnames[pack],1,0,0,0,1);setup(6,"HUD THEME",themes[hudtheme],1,0,0,0,1);setup(7,"PLAYER INITIALS",initials,1,0,0,0,1);setup(8,"BACK",0,0,0,0,0,1);if(settings_edit){rect(0,224,320,16,0x2104);large(20,224,"EDIT INITIALS  A OK",2,0xffe0);rect(179+letter*9,setup_y(7)+10,8,2,0xffe0);return;}}rect(0,224,320,16,0x2104);text(8,229,help,0xffe0);}
static void center(int y,const char *s,S c){int n=0;while(s[n])n++;large((320-n*9)/2,y,s,2,c);}
static void pause_screen(void){rect(0,0,320,240,0);title_logo();int dy=(anim/3)%24;if(dy>12)dy=24-dy;int y=70+dy;rect(133,y,54,4,0xffff);rect(133,y+62,54,4,0xffff);for(int j=0;j<58;j++){int w=j<29?26-j*24/29:2+(j-29)*24/29;rect(160-w,y+4+j,2,1,0xffff);rect(159+w,y+4+j,2,1,0xffff);}for(int j=0;j<22;j++){int w=1+j*20/22;if(j>(anim/3)%22)rect(160-w,y+40+j,w*2,1,0xffff);}rect(160,y+32+(anim%12),1,2,0xffff);center(155,"PAUSED",0xffe0);center(185,"START TO RESUME",0xffff);center(207,"BACK TO MENU",0x7bef);}
static void stat(int y,const char *label,int value){large(20,y,label,2,0xffff);number(270,y,value,2,0xffe0);}
static void results(void){rect(0,0,320,240,0x0010);center(8,"PUZZLE COMPLETE",0xffe0);int a=(anim/3)%20;if(a>10)a=20-a;int x=160,y=28+a;S gold=0xffe0;rect(x-24,y,48,5,gold);for(int j=0;j<27;j++)rect(x-23+j/3,y+5+j,46-2*(j/3),1,j%5?gold:0xfda0);rect(x-32,y+4,8,18,gold);rect(x+24,y+4,8,18,gold);rect(x-29,y+7,5,10,0x0010);rect(x+24,y+7,5,10,0x0010);rect(x-4,y+32,8,12,gold);rect(x-18,y+44,36,5,gold);rect(x-24,y+49,48,5,0xfda0);for(int i=0;i<5;i++){int xx=95+i*32,yy=30+(anim+i*13)%44;rect(xx-3,yy,7,1,0xffff);rect(xx,yy-3,1,7,0xffff);}if(timed&&mode!=2){struct rec tmp={game_seed};char name[32];recname(&tmp,name);center(85,name,0x07ff);large(12,100,"TIME",2,0xffff);rectime(60,100,elapsed,0xffe0);large(116,100,"MISS",2,0xffff);number(180,100,miss,2,0xffe0);large(195,100,"STREAK",2,0xffff);number(310,100,beststreak,2,0xffe0);center(115,pending>=0?"NEW RECORD!":"TOP 3 RECORDS",0xffe0);score_rows(puzzle_index(),132,1);if(pending>=0){large(138,180,entry,3,0xffff);if(editing)rect(138+letter*13,196,12,2,0xffe0);center(204,editing?"ARROWS EDIT  A DONE":"A OK   B CHANGE INITIALS",0xffe0);}else center(220,"A PLAY AGAIN  B MENU",0xffff);return;}center(90,mode==0?"QUICK GAME":mode==1?diffs[difficulty]:"CUSTOM GAME",0x07ff);stat(106,"THINGS FOUND",nb*grid*rows-left);stat(122,"TARGET GROUPS",groups);stat(138,"MISSES",miss);stat(154,"BEST STREAK",beststreak);stat(170,"ACCURACY PCT",attempts?(nb*grid*rows-left)*100/attempts:0);if(timed){large(20,186,"TIME",2,0xffff);number(248,186,elapsed/60,2,0xffe0);rect(260,189,2,2,0xffe0);rect(260,194,2,2,0xffe0);glyph(267,186,'0'+elapsed%60/10,2,0xffe0);glyph(275,186,'0'+elapsed%10,2,0xffe0);stat(202,"THINGS PER MIN",elapsed?(nb*grid*rows-left)*60/elapsed:0);}else center(190,"UNTIMED GAME",0xffff);center(224,"A PLAY AGAIN  B MENU",0xffff);}
static void key(int k,int down){if(k<0||k>=128)return;if(!down){pressed[k]=0;return;}if(pressed[k])return;pressed[k]=1;if(completed){if(pending>=0){if(editing){if(k==105||k==106)letter=(letter+(k==105?2:1))%3;else if(k==103||k==108)entry[letter]='A'+(entry[letter]-'A'+(k==103?1:25))%26;else if(k==28||k==56||k==29||k==30||k==1)editing=0;}else if(k==1||k==105||k==106){editing=1;letter=0;}else if(k==28||k==56||k==29||k==30)commit_score();return;}if(k==56||k==29||k==30){replay_seed=game_seed;startgame();}else if(k==28||k==1){completed=0;menu=1;page=0;choice=0;}return;}if(paused){if(k==28){paused=0;}else if(k==1){paused=0;menu=1;page=0;choice=0;}return;}if(menu){if(page==6){if(k==1||k==28||k==56||k==29||k==30||k==105){page=0;brand_focus=0;}return;}if(page==0){if(k==106){brand_focus=1;play(0);return;}if(brand_focus){if(k==105||k==103||k==108||k==1){brand_focus=0;return;}if(k==28||k==56||k==29||k==30){page=6;play(1);return;}}}if(settings_edit){if(k==105||k==106)letter=(letter+(k==105?2:1))%3;else if(k==103||k==108)initials[letter]='A'+(initials[letter]-'A'+(k==103?1:25))%26;else if(k==28||k==56||k==29||k==30||k==1){settings_edit=0;save_data();}return;}if(page==5){if(k==1){if(record_detail)record_detail=0;else{page=0;choice=3;}}else if(record_detail&&!(k==28||k==56||k==29||k==30)){}else if(k==105||k==106){record_diff=(record_diff+(k==105?4:1))%5;record_index=0;}else if(k==15||k==42||k==54||k==104||k==109){record_mode^=1;record_index=0;}else if(k==103){if(record_index)record_index--;}else if(k==108){if(record_at(record_index+1))record_index++;}else if(k==28||k==56||k==29||k==30){struct rec *r=record_at(record_index);if(r&&!record_detail){record_detail=1;return;}if(r&&r->size>=4&&r->size<=11&&r->boards>=1&&r->boards<=4&&r->pack>=0&&r->pack<PACK_COUNT){mode=r->mode;difficulty=r->diff;quicksize=mode?quicksize:r->size;boardcount=r->boards;pack=r->pack;clearfound=r->clear;timed=1;replay_seed=r->seed;startgame();}}return;}if(k==103||k==108)play(0);else if(k==56||k==29||k==30||k==28||k==105||k==106)play(1);int d=k==105?-1:1,ok=k==56||k==29||k==30||k==28;if(k==103)choice=(choice+lines()-1)%lines();else if(k==108)choice=(choice+1)%lines();else if(k==1){if(page){page=0;choice=0;}else quit=1;}else if(ok||k==105||k==106){if(page==0&&ok){if(choice==5)quit=1;else{page=choice==3?5:choice==4?4:choice+1;choice=0;record_detail=0;}}else if(page==1||page==2){if(choice==0){if(page==1)quicksize=4+(quicksize-4+d+4)%4;else boardcount=1+(boardcount-1+d+4)%4;}else if(choice==1){difficulty=(difficulty+d+5)%5;timed=difficulty!=0;clearfound=difficulty<3;}else if(choice==2)timed^=1;else if(choice==3)clearfound^=1;else if(ok&&choice==4){mode=page-1;startgame();}else if(ok&&choice==5){page=0;choice=0;}}else if(page==3){if(choice==0){int z=customsize==11?4:customsize-4;z=(z+d+5)%5;customsize=z==4?11:z+4;clamp_types();}else if(choice==1){customtypes+=d;clamp_types();}else if(choice==2&&customsize==11)boardcount=1+(boardcount-1+d+4)%4;else if(choice==3)customrot=1+(customrot-1+d+4)%4;else if(choice==4){customstyle+=d;if(customstyle<1)customstyle=1;if(customstyle>9)customstyle=9;}else if(choice==5)timed^=1;else if(choice==6)clearfound^=1;else if(ok&&choice==7){mode=2;clamp_types();startgame();}else if(ok&&choice==8){page=0;choice=0;}}else if(page==4){if(choice==0)timed^=1;else if(choice==1)clearfound^=1;else if(choice==2)musicmode=(musicmode+d+4)%4;else if(choice==3){musicvol+=15*d;if(musicvol<0)musicvol=0;if(musicvol>100)musicvol=100;}else if(choice==4){soundvol+=15*d;if(soundvol<0)soundvol=0;if(soundvol>100)soundvol=100;}else if(choice==5){pack=(pack+d+PACK_COUNT)%PACK_COUNT;if(pack==4)pack=(pack+d+PACK_COUNT)%PACK_COUNT;}else if(choice==6)hudtheme=(hudtheme+d+2)%2;else if(choice==7&&ok){settings_edit=1;letter=0;}else if(choice==8&&ok){page=0;choice=0;}}if(page==4||page==0)save_data();}return;}switch(k){case 103:y=(y+rows-1)%rows;break;case 108:y=(y+1)%rows;break;case 105:x=(x+grid-1)%grid;break;case 106:x=(x+1)%grid;break;case 15:case 42:case 104:switchboard(-1);break;case 54:case 109:switchboard(1);break;case 56:case 29:case 30:attempts++;if(board[y*grid+x]==target&&target>=0&&!found[active][y*grid+x]){found[active][y*grid+x]=1;left--;streak++;if(streak>beststreak)beststreak=streak;play(streak>10?5:streak>1?4:3);if(!count_target()){groups++;play(7);queuedfx=-1;}if(!remaining(active)&&queuedfx<0)queuedfx=8;if(!left){completed=1;record_game();play(9);queuedfx=-1;}next();}else{if(miss<2147483647)miss++;missflash=5;streak=0;play(6);}break;case 57:break;case 28:paused=1;break;case 1:paused=1;break;}}
/* Direct kernel ALSA ABI, ARM 32-bit. */
struct interval {U min,max,flags;};
struct hwparams {U flags, masks[8][8];struct interval iv[21];U rmask,cmask,info,msbits,rate_num,rate_den,fifo;unsigned char sync[16],reserved[48];};
struct swparams {U v[12];unsigned char reserved[56];};
struct transfer {long result;void *buf;U frames;};
#define AIO(n,t) (0xc0004100U|((U)sizeof(t)<<16)|(n))
_Static_assert(sizeof(struct hwparams)==604,"ARM ALSA HW ABI");
_Static_assert(sizeof(struct swparams)==104,"ARM ALSA SW ABI");
static unsigned audio_buffer; static int pcm_pending, sent;
static int alsa_try(const char *path,int ch,int hz,int p){int fd=C(5,path,2050,0);int r=fd,stage=1;if(fd<0)goto done;struct hwparams h={0};for(int i=0;i<3;i++)for(int j=0;j<8;j++)h.masks[i][j]=~0U;for(int i=0;i<12;i++)h.iv[i].max=~0U;h.masks[0][0]=8;h.masks[1][0]=4;h.masks[2][0]=1;for(int i=0;i<3;i++)for(int j=1;j<8;j++)h.masks[i][j]=0;h.iv[2]=(struct interval){ch,ch,4};h.iv[3]=(struct interval){hz,hz,4};h.iv[5]=(struct interval){256,4096,4};h.iv[9]=(struct interval){1024,16384,4};h.rmask=~0U;stage=2;r=C(54,fd,AIO(0x11,struct hwparams),&h);if(r<0)goto done;struct swparams w={0};U buf=h.iv[9].min;if(!buf){r=-22;goto done;}w.v[1]=1;w.v[3]=h.iv[5].min;w.v[4]=1;w.v[5]=buf/2<(U)hz/10?buf/2:(U)hz/10;w.v[6]=buf;w.v[9]=buf;while(w.v[9]<=((0x7fffffffU-buf)/2))w.v[9]*=2;w.v[10]=0x0002000e;stage=3;r=C(54,fd,AIO(0x13,struct swparams),&w);if(r<0)goto done;stage=4;r=C(54,fd,0x4140,0);if(r<0)goto done;audio_buffer=buf;channels=ch;rate=hz;audio_status=2;astage[p]=5;aerr[p]=0;return fd;done:if(stage>=astage[p]){astage[p]=stage;aerr[p]=r;}if(fd>=0)C(6,fd,0,0);return -1;}
static int audio_open(void){audio_status=0;write_result=0;pcm_pending=sent=0;for(int i=0;i<3;i++)aerr[i]=oerr[i]=astage[i]=ostage[i]=0;const char *mix[]={"/dev/snd/controlC0","/dev/mixer"};for(int i=0;i<2;i++){int f=C(5,mix[i],2048,0);mixerr[i]=f<0?f:0;if(f>=0)C(6,f,0,0);}const char *paths[]={"/dev/snd/pcmC0D0p","/dev/snd/pcmC0D1p","/dev/snd/pcmC1D0p"};int rates[]={22050,44100,48000,32000,16000};for(int p=0;p<3;p++)for(int r=0;r<5;r++)for(int ch=2;ch>=1;ch--){int fd=alsa_try(paths[p],ch,rates[r],p);if(fd>=0)return fd;}const char *oss[]={"/dev/dsp","/dev/dsp0","/dev/sound/dsp"};for(int p=0;p<3;p++){int fd=C(5,oss[p],2049,0);ostage[p]=1;oerr[p]=fd<0?fd:0;if(fd<0)continue;int fmt=16,ch=2,hz=22050;ostage[p]=2;int r=C(54,fd,0xc0045005,&fmt);if(r>=0&&fmt==16){ostage[p]=3;r=C(54,fd,0xc0045006,&ch);if(r>=0&&(ch==1||ch==2)){ostage[p]=4;r=C(54,fd,0xc0045002,&hz);if(r>=0&&hz>=8000&&hz<=48000){channels=ch;rate=hz;audio_status=1;ostage[p]=5;return fd;}}}oerr[p]=r<0?r:-22;C(6,fd,0,0);}return -1;}
/* Keep generated PCM until the kernel accepts it; refill independently of drawing. */
static void audio(int fd,unsigned frame){
 static unsigned pos,phase,testphase;static short pcm[4800];
 if(fd<0)return;
 for(int pass=0;pass<12;pass++){
  if(!pcm_pending){
   int n=rate/100; if(audio_status==2){long delay=0;int r=C(54,fd,0x80044121,&delay);if(r==-32){C(54,fd,0x4140,0);delay=0;}else if(r<0)delay=0;unsigned goal=audio_buffer*3/4;if(goal>(unsigned)rate/8)goal=rate/8;if(delay>=(long)goal)return;if(delay>0&&n>(int)goal-delay)n=goal-delay;if(n<=0)return;}
   int enabled=!paused&&!completed&&music&&(musicmode==0||(menu?musicmode==1:musicmode==2));
   for(int i=0;i<n;i++){
    int a=enabled?(menu?music_sample(menu_song,pos)/2:music_sample(game_songs[game_track],game_music_pos)*95/256)*musicvol/100:0; if(effect==7||effect==9)a/=3;
    if(effect>=0)a+=effects[effect][fxpos]*120*soundvol/100;
    phase+=22050;while(phase>=(U)rate){phase-=rate;if(enabled){if(menu){if(++pos>=MENU_LENGTH)pos=0;}else if(++game_music_pos>=game_lengths[game_track])game_music_pos=0;}if(effect>=0&&++fxpos>=effectlen[effect]){effect=queuedfx;queuedfx=-1;fxpos=0;}}
    if(test_frames){testphase+=880;if(testphase>=2U*rate)testphase-=2U*rate;a=testphase>=(U)rate?8000:-8000;}
    for(int ch=0;ch<channels;ch++)pcm[i*channels+ch]=a;
   }
   pcm_pending=n;sent=0;
  }
  int done;
  if(audio_status==2){struct transfer t={0,pcm+sent*channels,pcm_pending};long r=C(54,fd,0x400c4150,&t);done=r<0?r:t.result;}
  else {done=C(4,fd,pcm+sent*channels,pcm_pending*channels*2);if(done>0)done/=channels*2;}
  write_result=done;
  if((done==-32||done==-86)&&audio_status==2){C(54,fd,0x4140,0);return;}
  if(done<=0)return;
  if(done>pcm_pending)done=pcm_pending;sent+=done;pcm_pending-=done;
  if(audio_status!=2)return;
 }
}
/* Linux ARM kernel termios ABI (TCGETS/TCSETS), not libc termios. */
struct kterm { unsigned iflag,oflag,cflag,lflag; unsigned char line,cc[19]; };
static struct kterm oldterm;
static int tty=-1,oldmode,oldkd,term_saved,kd_saved;
static int console_try(const char *path){
 int t=C(5,path,0x902,0); /* RDWR | NONBLOCK | NOCTTY */
 if(t<0)return 0;
 struct kterm raw;
 if(C(54,t,0x4b44,&oldmode)<0||C(54,t,0x5401,&oldterm)<0){C(6,t,0,0);return 0;}
 raw=oldterm;raw.iflag=0;raw.oflag=0;raw.lflag=0;raw.cflag=(raw.cflag&~0x130)|0x30;raw.cc[5]=0;raw.cc[6]=0;
 if(C(54,t,0x5402,&raw)<0){C(6,t,0,0);return 0;}
 if(C(54,t,0x4b45,2)<0){C(54,t,0x5402,&oldterm);C(6,t,0,0);return 0;}
 tty=t;term_saved=1;kd_saved=C(54,t,0x4b3b,&oldkd)>=0;
 C(4,t,"\033[?25l",6);
 if(kd_saved)C(54,t,0x4b3a,1);
 return 1;
}
static void console_open(void){
 /* tty0 identifies the active VT; do not prefer an unrelated controlling tty. */
 int t=C(5,"/dev/tty0",0x902,0);unsigned short vt[3]={0};
 if(t>=0){int ok=C(54,t,0x5603,vt);C(6,t,0,0);if(ok>=0&&vt[0]>0&&vt[0]<64){char p[12]="/dev/tty00";int n=vt[0];p[8]='0'+n/10;p[9]='0'+n%10;if(n<10){p[8]='0'+n;p[9]=0;}if(console_try(p))return;}}
 const char *paths[]={"/dev/tty0","/dev/tty","/dev/tty1","/dev/tty2","/dev/console"};
 for(int i=0;i<5;i++)if(console_try(paths[i]))return;
}
static void console_close(void){if(tty<0)return;C(54,tty,0x4b45,oldmode);if(term_saved)C(54,tty,0x5402,&oldterm);if(kd_saved)C(54,tty,0x4b3a,oldkd);if(!kd_saved||oldkd==0)C(4,tty,"\033[?25h",6);C(6,tty,0,0);}
void _start(void){
 unsigned sigmask[2]={ (1U<<20)|(1U<<21),0 };sc(175,0,(long)sigmask,0,8,0,0);
 int fb=C(5,"/dev/fb0",2,0);if(fb<0)C(1,1,0,0);
 unsigned v[40]={0},fix[24]={0};if(C(54,fb,0x4600,v)<0||C(54,fb,0x4602,fix)<0)C(1,2,0,0);
 if(v[0]!=320||v[1]!=240||v[6]!=16)C(1,3,0,0);unsigned stride=fix[11];if(stride<640||stride>4096)C(1,4,0,0);
 unsigned len=stride*v[3];if(len<stride*240)len=stride*240;if(v[5]+240>len/stride||v[4]+320>stride/2)C(1,6,0,0);
 long m=sc(192,0,len,3,1,fb,0);if((unsigned long)m>=0xfffff001UL)C(1,5,0,0);
 for(int j=0;j<240;j++){volatile S *p=(S*)(m+(j+v[5])*stride+v[4]*2);for(int i=0;i<320;i++)saved[j][i]=p[i];}
 int fd[32],opened=0,last=0,typ=0,dev=0;char path[]="/dev/input/event00";
 for(int i=0;i<32;i++){path[16]='0'+i/10;path[17]='0'+i%10;if(i<10){path[16]='0'+i;path[17]=0;}fd[i]=C(5,path,2048,0);if(fd[i]<0){char alt[]="/dev/event00";alt[10]='0'+i/10;alt[11]='0'+i%10;if(i<10){alt[10]='0'+i;alt[11]=0;}fd[i]=C(5,alt,2048,0);}if(fd[i]>=0){char name[128]={0};C(54,fd[i],0x80804506,name);name[127]=0;logstr("opened ");logstr(path);logstr(" ");logstr(name);logstr("\n");opened++;}}
 logstr("devices=");lognum(opened);logstr("\n");
 char exepath[512];int plen=C(85,"/proc/self/exe",exepath,sizeof(exepath)-1);if(plen>0){while(plen>0&&exepath[plen-1]!='/')plen--;if(plen){exepath[plen]=0;C(12,exepath,0,0);}}load_data();console_open();audio_fd=audio_open();fx=4;tone=660;

 for(unsigned frame=0;!quit;frame++){

 for(int i=0;i<32;i++)if(fd[i]>=0){struct event e;for(int k=0;k<32;k++){if(C(3,fd[i],&e,sizeof e)!=sizeof e)break;if(e.type!=1&&e.type!=3)continue;logevent(i,&e);last=e.code;typ=e.type;dev=i;if(e.type==1)key(e.code,e.value!=0);}}
 if(tty>=0){unsigned char buf[64];int n=C(3,tty,buf,sizeof buf);for(int i=0;i<n;i++){int k=buf[i]&127;if(k)key(k,!(buf[i]&128));}}
 if(test_frames)test_frames--;audio(audio_fd,frame);
 anim=frame;if(missflash)missflash--;if(menu)drawmenu();else if(completed)results();else if(paused)pause_screen();else {if(++ticks%20==0)elapsed++;draw(frame);}copyout(m,stride,v,screen);for(int slice=0;slice<5;slice++){audio(audio_fd,frame);long ts[2]={0,10000000};C(162,ts,0,0);}
 }
 save_data();if(audio_fd>=0)C(6,audio_fd,0,0);copyout(m,stride,v,saved);for(int i=0;i<32;i++)if(fd[i]>=0)C(6,fd[i],0,0);console_close();C(91,m,len,0);C(6,fb,0,0);C(1,0,0,0);
}
unsigned __aeabi_uidiv(unsigned a,unsigned b){unsigned q=0,r=0; if(!b)return 0;for(int i=31;i>=0;i--){unsigned carry=r>>31;r=(r<<1)|((a>>i)&1);if(carry||r>=b){r-=b;q|=1U<<i;}}return q;}
int __aeabi_idiv(int a,int b){unsigned u=a<0?0U-(unsigned)a:a,v=b<0?0U-(unsigned)b:b;unsigned q=__aeabi_uidiv(u,v);return (a<0)!=(b<0)?0U-q:q;}
__attribute__((naked)) void __aeabi_uidivmod(void){asm volatile("push {r0,r1,r4,lr}\n bl __aeabi_uidiv\n pop {r2,r3,r4,lr}\n mul r1,r0,r3\n sub r1,r2,r1\n bx lr");}
__attribute__((naked)) void __aeabi_idivmod(void){asm volatile("push {r0,r1,r4,lr}\n bl __aeabi_idiv\n pop {r2,r3,r4,lr}\n mul r1,r0,r3\n sub r1,r2,r1\n bx lr");}
