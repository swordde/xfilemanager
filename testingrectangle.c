#include<X11/Xlib.h>

#include<unistd.h>	
Display *d;
GC gc;
Window win;
Window w;

int main(){
	d = XOpenDisplay(NULL);
	int src = XDefaultScreen(d);
	// printf("%d", src);
	w = DefaultRootWindow(d);
	// printf("%d", src);
	w = DefaultRootWindow(d);

	gc = DefaultGC(d,src);	
	// printf("%p",&gc);
	win = XCreateSimpleWindow(d,w,500,500,500,500,10,BlackPixel(d,src),WhitePixel(d,src));
	XSelectInput(d,win,ExposureMask | ButtonPressMask | KeyPressMask);
	XMapWindow(d,win);
XSetForeground(d,gc,BlackPixel(d,src));
			XDrawRectangle(d, w, gc,100 , 100, 100, 100);
			
			
	XSync(d,False);			
	sleep(8);

	

}
