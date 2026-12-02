#include "planner.h"
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define W 1080
#define H 700
static Display *d;static Window w;static GC gc;static int screen;
static unsigned long ink,muted,accent,white,panel,orange;
static int source=0,target=1,range=50,mode=1,budget=3;static Route result;
static char status[200]="Select endpoints and click PLAN ROUTE";
static int px[N]={200,350,280,390,110,260,510,410,540};
static int py[N]={220,120,310,380,410,510,200,250,460};
static unsigned long color(const char *name){XColor a,b;Colormap cmap=DefaultColormap(d,screen);XAllocNamedColor(d,cmap,name,&a,&b);return a.pixel;}
static void rect(int x,int y,int ww,int hh,unsigned long c){XSetForeground(d,gc,c);XFillRectangle(d,w,gc,x,y,ww,hh);}
static void txt(int x,int y,const char *s,unsigned long c){XSetForeground(d,gc,c);XDrawString(d,w,gc,x,y,s,(int)strlen(s));}
static void button(int x,int y,int ww,const char *s){rect(x,y,ww,40,accent);txt(x+12,y+25,s,ink);}
static void draw(void){char buf[256];rect(0,0,W,H,ink);rect(0,0,W,78,panel);
 txt(32,33,"EV CHARGING STATION & TRIP PLANNER",white);txt(32,55,"PROJECT 33  |  C + X11  |  DAA DEMONSTRATOR",muted);
 rect(28,98,640,565,panel);txt(48,125,"ROAD NETWORK / SIMULATED DATA",white);
 for(int i=0;i<N;i++)for(int j=i+1;j<N;j++)if(road[i][j]){XSetForeground(d,gc,muted);XDrawLine(d,w,gc,px[i],py[i]+45,px[j],py[j]+45);}
 if(result.feasible)for(int k=1;k<result.length;k++){int i=result.path[k-1],j=result.path[k];XSetForeground(d,gc,accent);XSetLineAttributes(d,gc,5,LineSolid,CapRound,JoinRound);XDrawLine(d,w,gc,px[i],py[i]+45,px[j],py[j]+45);XSetLineAttributes(d,gc,1,LineSolid,CapButt,JoinMiter);}
 for(int i=0;i<N;i++){unsigned long c=i==source?orange:(i==target?accent:(chargers[i]?accent:muted));
 XSetForeground(d,gc,c);XFillArc(d,w,gc,px[i]-10,py[i]+35,20,20,0,360*64);txt(px[i]-25,py[i]+25,city[i],white);}
 rect(690,98,360,565,panel);txt(715,132,"TRIP CONTROLS",white);
 snprintf(buf,sizeof(buf),"FROM: %s",city[source]);txt(715,168,buf,white);
 button(715,183,145,"PREVIOUS");button(875,183,145,"NEXT");
 snprintf(buf,sizeof(buf),"TO: %s",city[target]);txt(715,255,buf,white);
 button(715,270,145,"PREVIOUS");button(875,270,145,"NEXT");
 snprintf(buf,sizeof(buf),"Battery range: %d km",range);txt(715,344,buf,white);
 button(715,360,145,"- 10 KM");button(875,360,145,"+ 10 KM");
 button(715,430,305,"PLAN ROUTE");button(715,482,305,"SUGGEST STATIONS");
 txt(715,558,status,white);
 if(result.feasible){snprintf(buf,sizeof(buf),"DISTANCE: %d km   STOPS: %d",result.distance,result.stops);txt(715,590,buf,accent);
 char path[220]="";for(int i=0;i<result.length;i++){if(i)strcat(path," > ");strcat(path,city[result.path[i]]);}txt(715,618,"Route shown in green on map",muted);}
 txt(30,685,"Click: source/target controls | Charging nodes are green | All data is illustrative",muted);
 XFlush(d);}
static int hit(int x,int y,int bx,int by,int bw){return x>=bx&&x<=bx+bw&&y>=by&&y<=by+40;}
int main(void){d=XOpenDisplay(NULL);if(!d){fprintf(stderr,"Cannot open X11 display. On macOS install and launch XQuartz.\n");return 1;}
 screen=DefaultScreen(d);w=XCreateSimpleWindow(d,RootWindow(d,screen),0,0,W,H,0,0,0);
 XStoreName(d,w,"EV Project 33 - Pure C X11 GUI");XSelectInput(d,w,ExposureMask|ButtonPressMask|KeyPressMask|StructureNotifyMask);XMapWindow(d,w);gc=XCreateGC(d,w,0,NULL);
 ink=color("#101b2a");panel=color("#1d3042");accent=color("#5ff0b1");white=color("#f3f7fb");muted=color("#9db0c0");orange=color("#ffbd69");
 for(;;){XEvent e;XNextEvent(d,&e);if(e.type==Expose){if(e.xexpose.count==0)draw();}
 if(e.type==KeyPress){KeySym k=XLookupKeysym(&e.xkey,0);if(k==XK_Escape||k==XK_q)break;}
 if(e.type==ButtonPress){int x=e.xbutton.x,y=e.xbutton.y;
 if(hit(x,y,715,183,145))source=(source+N-1)%N;
 else if(hit(x,y,875,183,145))source=(source+1)%N;
 else if(hit(x,y,715,270,145))target=(target+N-1)%N;
 else if(hit(x,y,875,270,145))target=(target+1)%N;
 else if(hit(x,y,715,360,145)){if(range>10)range-=10;}
 else if(hit(x,y,875,360,145)){if(range<150)range+=10;}
 else if(hit(x,y,715,430,305)){result=battery_route(source,target,range);snprintf(status,sizeof(status),"%s",result.feasible?"Route found":"No feasible route for this range");}
 else if(hit(x,y,715,482,305)){int s[N];int n=greedy_placement(budget,s);snprintf(status,sizeof(status),"%d suggested stations (see CLI)",n);}
 draw();}}
 XFreeGC(d,gc);XDestroyWindow(d,w);XCloseDisplay(d);return 0;}
