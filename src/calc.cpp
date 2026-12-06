#ifndef	UNICODE
#define	UNICODE 
#endif	/* UNICODE */
#ifndef	_UNICODE
#define	_UNICODE
#endif	/* _UNICODE */
#define	STRICT
#include <windows.h>
#include <commctrl.h>
#include	<commdlg.h>
#include <wingdi.h>
#include "resource.h" 
#include <Winbase.h>
#include "jzpaint.h"

//TCHAR	Message[256];
extern OBJ		object[MAX_OBJ];

void calc_move(int set,int mark,int dx,int dy,int disp_sx,int disp_sy,int disp_ex,int disp_ey,RECT *rc)
{
	int		x,y,n;
	BYTE	d;
	int		cc;
	int		sx,sy,ex,ey;
	int		sx2,sy2,ex2,ey2;
	int		px,py;

	sx=9999;
	sy=9999;
	ex=-1;
	ey=-1;
	for (n=0;n<cell_max;n++) {
		if (cell[n].mark!=mark) continue;
		if (cell[n].set[set]!=TRUE) continue;
		px=cell[n].x_offset+object[cell[n].mark].x[set];
		py=cell[n].y_offset+object[cell[n].mark].y[set];
		if (px<sx) sx=px;
		if (py<sy) sy=py;
		if (ex<px+cell[n].width) ex=px+cell[n].width;
		if (ey<py+cell[n].height) ey=py+cell[n].height;
		if (dx<0)	sx+=dx;
		else		ex+=dx;
		if (dy<0)	sy+=dy;
		else		ey+=dy;
	}

	if (sx<disp_sx) sx=disp_sx;
	if (sy<disp_sy) sy=disp_sy;
	if (disp_ex<ex) ex=disp_ex;
	if (disp_ey<ey) ey=disp_ey;

	if (bitspixel==2) {
		if (bg_num==4) {
			BitBlt(baseDC, sx,sy,ex-sx+1,ey-sy+1, bgDC, sx,sy, SRCCOPY);
		} else {
			for (y=sy;y<=ey;y++)
				for (x=sx;x<=ex;x++) 
					set_pixel(baseBuf,x,y,bg_num);
		}
	} else {
		cc=pal[0].data[0][0];
		for (y=sy;y<=ey;y++)
			for (x=sx;x<=ex;x++) 
				set_pixel(baseBuf,x,y,cc);
	}

	for (n=cell_max-1;n>=0;n--) {
		if (cell[n].set[set]!=TRUE) continue;
		px=cell[n].x_offset+object[cell[n].mark].x[set];
		py=cell[n].y_offset+object[cell[n].mark].y[set];
		if (px+cell[n].width<sx) continue;
		if (py+cell[n].height<sy) continue;
		if (ex<px) continue;
		if (ey<py) continue;
		sx2=0;
		sy2=0;
		ex2=cell[n].width-1;
		ey2=cell[n].height-1;

		if (px<sx) sx2=sx-px;
		if (py<sy) sy2=sy-py;
		if (ex<px+cell[n].width)	ex2=ex-px;
		if (ey<py+cell[n].height)	ey2=ey-py;

		for (y=sy2;y<=ey2;y++) {
			for (x=sx2;x<=ex2;x++) {
				d=cell[n].data[y*cell[n].width+x];			
				if (d!=0) {
					if (bitspixel==24)
						cc=pal[cell[n].pal].data[cnf.pal[set]][d];
					set_pixel(baseBuf,x+px,y+py,bitspixel==2 ? d : cc);
				}
			}
		}
	}
	rc->top=sy-disp_sy;
	rc->bottom=ey-disp_sy;
	rc->left=sx-disp_sx;
	rc->right=ex-disp_sx;
}

void calc_area(int set,int disp_x,int disp_y,int dx,int dy)
{
	int		x,y,n;
	BYTE	d;
	int		cc;
	int		sx,sy,ex,ey;
	int		sx2,sy2,ex2,ey2;
	int		px,py;

	sx=disp_x;
	sy=disp_y;
	ex=disp_x+dx-1;
	ey=disp_y+dy-1;

	if (bitspixel==2) {
		if (bg_num==4) {
			memcpy(baseBuf,bgBuf,MAX_WIDTH*MAX_HEIGHT/4);
		} else {
			for (y=sy;y<=ey;y++)
				for (x=sx;x<=ex;x++) 
					set_pixel(baseBuf,x,y,bg_num);
		}
	} else {
		cc=pal[0].data[0][0];
		for (y=sy;y<=ey;y++)
			for (x=sx;x<=ex;x++) 
				set_pixel(baseBuf,x,y,cc);
	}

	for (n=cell_max-1;n>=0;n--) {
		if (cell[n].set[set]!=TRUE) continue;
		px=cell[n].x_offset+object[cell[n].mark].x[set];
		py=cell[n].y_offset+object[cell[n].mark].y[set];
		if (px+cell[n].width<sx) continue;
		if (py+cell[n].height<sy) continue;
		if (ex<px) continue;
		if (ey<py) continue;
		sx2=0;
		sy2=0;
		ex2=cell[n].width-1;
		ey2=cell[n].height-1;

		if (px<sx) sx2=sx-px;
		if (py<sy) sy2=sy-py;
		if (ex<px+cell[n].width)	ex2=ex-px;
		if (ey<py+cell[n].height)	ey2=ey-py;

		for (y=sy2;y<=ey2;y++) {
			for (x=sx2;x<=ex2;x++) {
				d=cell[n].data[y*cell[n].width+x];			
				if (d!=0) {
					if (bitspixel==24)
						cc=pal[cell[n].pal].data[cnf.pal[set]][d];
					set_pixel(baseBuf,x+px,y+py,bitspixel==2 ? d : cc);
				}
			}
		}
	}
}

void calc_all(int set)
{
	int		x,y,n;  
	BYTE	d;
	int		cc;
	
	if (bitspixel==2) {
		if (bg_num==4) {
			memcpy(baseBuf,bgBuf,MAX_WIDTH*MAX_HEIGHT/4);
		} else {
			for (y=0;y<cnf.height;y++)
				for (x=0;x<cnf.width;x++) 
					set_pixel(baseBuf,x,y,bg_num);
		}
	} else {
		cc=pal[0].data[0][0];
		for (y=0;y<cnf.height;y++)
			for (x=0;x<cnf.width;x++) 
				set_pixel(baseBuf,x,y,cc);
	}
	for (n=cell_max-1;n>=0;n--) {
		if (cell[n].set[set]!=TRUE) continue;
		for (y=0;y<cell[n].height;y++) {
			for (x=0;x<cell[n].width;x++) {
				d=cell[n].data[y*cell[n].width+x];			
				if (d!=0) {
					if (bitspixel==24) {
						cc=pal[cell[n].pal].data[cnf.pal[set]][d];
					}
					set_pixel(baseBuf,x+cell[n].x_offset+object[cell[n].mark].x[set],y+cell[n].y_offset+object[cell[n].mark].y[set],bitspixel==2 ? d : cc);
				}
			}
		}
	}
}

int	detect_pos(int set,int mx,int my,int disp_x,int disp_y)
{
	int n;
	int	px,py,sx,sy;
	int	mark;

	px=mx+disp_x;
	py=my+disp_y;

	for (n=0;n<cell_max;n++) {
		if (cell[n].set[set]!=TRUE) continue;
		mark=cell[n].mark;
		sx=cell[n].x_offset+object[mark].x[set];
		sy=cell[n].y_offset+object[mark].y[set];
		if (px<sx) continue;;
		if (py<sy) continue;;
		if (px>=sx+cell[n].width) continue;;
		if (py>=sy+cell[n].height) continue;
		if (cell[n].data[(py-sy)*cell[n].width+(px-sx)]!=0) return n;
	}
	return -1;
}

