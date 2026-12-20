#include<stdio.h>
#include<X11/Xlib.h>
#include<unistd.h>	

Display *d;
static int src;
static Window w;

int main(){
	printf("Hello World!\n");
	d = XOpenDisplay(NULL);
	Window win;
	XSetWindowAttributes *et;
	
	if (d == NULL){
		printf("there is problem");
		return 1;
	}
	src = XDefaultScreen(d);
	w = RootWindow(d,src);
	win = XCreateSimpleWindow(d,w,500,500,500,500,10,BlackPixel(d,src),0x00FF0000);

	printf("see this man:%lu",win);
	XMapWindow(d,win);
	XSync(d,False);
	sleep(40);
	// while(1){
// }

	XUnmapWindow(d,win);
	XDestroyWindow(d,win);
	XCloseDisplay(d);
	return 0;
}
