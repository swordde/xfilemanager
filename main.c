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
char text[288]; 
char welcometext[]="Welcome to xfilemanger";

typedef struct{
	int x ;
	int y ;
}position;

position window={.x=500,.y=500};
position welcome= {.x=100,.y=100};
int main(){

	initx();

	position search= {.x=200,.y=200};
	
	// printf("see this man:%lu",win);
	//
	// if(XDrawString(d, win, gc, 10, 100, text,strlen(text)-1)){	
	// 	printf("text drawn!!");
	// }
while(1){
	XEvent x;
	printf("%c",text[0]);
	XNextEvent(d,&x);
	if(x.type==Expose && x.xexpose.count==0){

		XDrawString(d,win,gc,welcome.x,welcome.y,welcometext,strlen(welcometext));
		// drawx();
	}
	if(x.type == KeyPress && XLookupString(&x.xkey,text,255,&key,0)==1){
		if(text[0]=='q'){
			closex();
		}
		if(text[0]!='\n'){
			XDrawString(d,win,gc,search.x,search.y,text,strlen(text));
			if(search.x>=window.x){	
			search.x=200;
			search.y+=8;
			}else{
				search.x+=8;
			}	

			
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
	printf("%d", src);
	w = DefaultRootWindow(d);
	// printf("%p",&gc);
	win = XCreateSimpleWindow(d,w,500,500,500,500,10,BlackPixel(d,src),0x00FF0000);
	XSelectInput(d,win,ExposureMask | ButtonPressMask | KeyPressMask);
	gc = DefaultGC(d,src);	

	XSetForeground(d,gc,0xFF000000);
	XClearWindow(d,win);
	XMapWindow(d,win);
}
void drawx(){
	XClearWindow(d,win);
	XDrawString(d,win,gc,welcome.x,welcome.y,welcometext,strlen(welcometext));
}
void closex(){
	
	XUnmapWindow(d,win);
	XDestroyWindow(d,win);
	XCloseDisplay(d);
	exit(0);

}
