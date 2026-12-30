#include<stdio.h>
#include<string.h>
#include<X11/Xlib.h>
#include<X11/Xutil.h>
#include<unistd.h>	
#include<stdlib.h>
#include <sys/types.h>
#include <dirent.h>

Display *d;
static int src;
static Window w;
static Window win;
static XWindowAttributes wa;//give the current windows attributes like height width.etc
// static Screen sc;//not required for now;
// XWindowChanges ch;//not required for now;
DIR *opendir(const char *dirname);
GC gc;
KeySym key;
XGCValues value;

void initx();	
void closex();
void drawx();
// void cleaner();
void drawrect();
void getdir();
char text[0]; 
// char searchbuf[255];
int N=255;
char searchbuf[255];

int n=0;
char welcometext[]="Search";
char warning1[]="stupid!!";



typedef struct{
	int x ;
	int y ;
}position;
typedef struct{
	int h ;
	int w ;
}size;

int BackgroundColor 	= 	0x92097D;
int SearchBoxBackground = 	0xbd3dde;

position window		=	{.x=500		,.y=500};
position welcome	= 	{.x=922/2	,.y=149};
position search		=	{.x=92		,.y=119};
position searchtextposition= 	{.x=92		,.y=149};
position notify 	=	{.x=459		,.y=50};

size searchbox 		=	{.w=1727 ,.h=37}; 
int main(){
	

	initx();

			
	// printf("see this man:%lu",win);
	//
	// if(XDrawString(d, win, gc, 10, 100, text,strlen(text)-1)){	
	// 	printf("text drawn!!");
	// printf("%ld",win);
	// }
while(1){
	// int H = XDisplayHeight(d,win);//not what i intented;
	// printf("%d\n",ch.height);//this is also not what i inteded;
	
	XGetWindowAttributes(d,win,&wa);
	int H = wa.height;
	int W = wa.width;
	position window		=	{.x=500		,.y=500};
	position welcome	= 	{.x=(W/2)-3,.y=149};
	
	if(searchbuf[0]=='\0')	

		XDrawString(d,win,gc,welcome.x,welcome.y,welcometext,strlen(welcometext));
	XEvent x;
	// printf("%c",text[0]);
	
	XNextEvent(d,&x);
		
	if(x.type==Expose && x.xexpose.count==0){

		// XDrawString(d,win,gc,welcome.x,welcome.y,welcometext,strlen(welcometext));
		drawx();
	}
	if(x.type == KeyPress && XLookupString(&x.xkey,text,255,&key,0)==1){
		if(text[0]=='q'){
			closex();
		}
		if(text[0]!='\0' && text[0]!= '\b'){
			// printf("buf size:%zu",strlen(searchbuf));
			// printf("n=%d",n);
			drawx();
			if(n<=N){
			searchbuf[n]=text[0];
			XDrawString(d,win,gc,searchtextposition.x,searchtextposition.y,searchbuf,strlen(searchbuf));
			n++;
			}else{
				XDrawString(d,win,gc,searchtextposition.x,searchtextposition.y,searchbuf,strlen(searchbuf));
				drawrect();
				XSetForeground(d,gc,BlackPixel(d,src));
				XFillRectangle(d,w,gc,notify.x,notify.y,100,100);
				XDrawString(d,win,gc,notify.x,notify.y,warning1,strlen(warning1));

			}
			// if(search.x>=window.x){//old code;	
			// // search.x=200;
			// search.y+=8;
			// }// }else{
			// 	search.x+=8;
			// }	
			}}
		if(text[0]=='\b'){
			// text[0] = 'b';
			// printf("%d\n",n);
			text[0]='\0';
			if(n<=0){
			drawrect();
			XSetForeground(d,gc,BlackPixel(d,src));
			XFillRectangle(d,w,gc,notify.x,notify.y,100,100);
			XDrawString(d,win,gc,notify.x,notify.y,warning1,strlen(warning1));
			XFlush(d);
			XSync(d,False);
			}else{
			// printf("removed char: %c\n",searchbuf[n-1]);
			searchbuf[--n]='\0';
			drawx();

			// cleaner();
			XDrawString(d,win,gc,searchtextposition.x,searchtextposition.y,searchbuf,strlen(searchbuf));
			// printf("%s\n",searchbuf);
			// printf("0th position:%c\n",searchbuf[0]);
			// XDrawString(d,win,gc,search.x,search.y,&searchbuf[n],strlen(searchbuf));
			}	
			
			if(search.x>=window.x){	
			search.x=200;
			search.y+=8;
			

			
		}

	}	
}

}

void initx(){
	d = XOpenDisplay(NULL);

	if (d == NULL){
		printf("there is problem");
		exit(0);
	}
	src = XDefaultScreen(d);
	// printf("%d", src);
	w = DefaultRootWindow(d);
	// printf("%p",&gc);
	win = XCreateSimpleWindow(d,w,500,500,500,500,10,BlackPixel(d,src),BackgroundColor);
	XSelectInput(d,win,ExposureMask | ButtonPressMask | KeyPressMask);
	gc = DefaultGC(d,src);	
	// printf("GC inside initx:%p\n",gc);
	XSync(d,False);
	XClearWindow(d,win);
	XMapWindow(d,win);
}
void drawx(){
	//XSync(d,False);//i dont know why i wrote this here my be amnesia!!!
	XClearWindow(d,win);
	//value.foreground = 0xFF0000; //this is not working i guess
	
	XGetWindowAttributes(d,win,&wa);
	int H = wa.height;
	int W = wa.width;
	position window		=	{.x=500		,.y=500};
	position welcome	= 	{.x=(W/2)-3,.y=149};
	position search		=	{.x=(W/20),.y=119};
	position searchtextposition= 	{.x=92		,.y=149};
	position notify 	=	{.x=459		,.y=50};

	size searchbox 		=	{.w=W-(W/10),.h=37}; 


	// printf("height:%d\n",H);
	// printf("width:%d\n",W);
	// printf("welcome prints at:%d and %d\n",welcome.x,welcome.y);
	// printf("searchbox starts at:%d and %d\n",search.x,search.y);
	// printf("searchbox is of the size:%d and %d\n",searchbox.w,searchbox.h);
	XSetForeground(d,gc,SearchBoxBackground);
	XFillRectangle(d, win, gc, search.x, search.y, searchbox.w, searchbox.h);	
	XSetForeground(d,gc,WhitePixel(d,src));
	// printf("%c\n",searchbuf[0]);


	XDrawString(d,win,gc,searchtextposition.x,searchtextposition.y,searchbuf,strlen(searchbuf));
	XSync(d,False);
	XSync(d,False);
}
void closex(){
	
	XUnmapWindow(d,win);
	XDestroyWindow(d,win);
	XCloseDisplay(d);
	exit(0);

 }
// void cleaner(){
//
// 	drawx();
// 	// search.x-=1;
// 	// search.y-=1; you stupid why are you trying to change the height.!!
// }
void drawrect(){
	
	// printf("GC inside drawrect:%p\n",gc);
	XSetForeground(d,gc,0xFFFF00);
	// printf("%d",XSetForeground(d,gc,0xFF0F00));
	XDrawRectangle(d, win, gc, notify.x-10, notify.y-10, 100, 20);		
	XFillRectangle(d,win,gc,notify.x-10,notify.y-10,100,20);
	XSync(d,False);
	XSynchronize(d,False);
}


void getdir(){
	DIR *opendir(const char *dirname);
	struct dirent *readdir(DIR *dirp);
int readdir_r(DIR *dirp, struct dirent *entry, struct dirent **result);
}
