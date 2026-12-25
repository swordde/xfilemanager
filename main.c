#include<stdio.h>
#include<string.h>
#include<X11/Xlib.h>
#include<X11/Xutil.h>
#include<unistd.h>	
#include<stdlib.h>

Display *d;
static int src;
static Window w;
static Window win;
static XSetWindowAttributes *et;
GC gc;
KeySym key;

void initx();	
void closex();
void drawx();
void cleaner();
char text[288]; 
char searchbuf[30];
int n=0;
char welcometext[]="Welcome to xfilemanger";
char warning1[]="stupid!!";



typedef struct{
	int x ;
	int y ;
}position;

position window		=	{.x=500,.y=500};
position welcome	= 	{.x=100,.y=100};
position search		=	{.x=200,.y=200};
position notify 	=	{.x=459,.y=50};
int main(){

	initx();

			
	// printf("see this man:%lu",win);
	//
	// if(XDrawString(d, win, gc, 10, 100, text,strlen(text)-1)){	
	// 	printf("text drawn!!");
	// }
while(1){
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
			searchbuf[n]=text[0];

			XDrawString(d,win,gc,search.x,search.y,searchbuf,strlen(searchbuf));
			n++;
			if(search.x>=window.x){	
			// search.x=200;
			search.y+=8;
			}// }else{
			// 	search.x+=8;
			// }	
			}}
		if(text[0]=='\b'){
			// text[0] = 'b';
			printf("%d",n);
			if(n<=0){
			XSetBackground(d,gc,BlackPixel(d,src));
			XDrawRectangle(d, w, gc, notify.x, notify.y, 100, 100);		
			XFillRectangle(d,w,gc,notify.x,notify.y,100,100);
			XDrawString(d,win,gc,notify.x,notify.y,warning1,strlen(warning1));
			XFlush(d);
			XSync(d,False);
			}else{
			searchbuf[n--]='\0';
			cleaner();
			XDrawString(d,win,gc,search.x,search.y,searchbuf,strlen(searchbuf));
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
	win = XCreateSimpleWindow(d,w,500,500,500,500,10,BlackPixel(d,src),WhitePixel(d,src));
	XSelectInput(d,win,ExposureMask | ButtonPressMask | KeyPressMask);
	gc = DefaultGC(d,src);	

	XSetForeground(d,gc,0x00000000);
	// XClearWindow(d,win);
	XMapWindow(d,win);
}
void drawx(){
	XClearWindow(d,win);
	XDrawString(d,win,gc,welcome.x,welcome.y,welcometext,strlen(welcometext));

	XSetForeground(d,gc,BlackPixel(d,src));
	XFillRectangle(d,w,gc,notify.x,notify.y,100,100);
	XSync(d,False);
}
void closex(){
	
	XUnmapWindow(d,win);
	XDestroyWindow(d,win);
	XCloseDisplay(d);
	exit(0);

}
void cleaner(){
	
	drawx();
	// search.x-=1;
	// search.y-=1; you stupid why are you trying to change the height.!!



}
