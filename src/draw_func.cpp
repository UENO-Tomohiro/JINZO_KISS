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

BYTE	get_pixel(BYTE *buf,int x,int y)
{
	BYTE shift[4]={6,4,2,0};
	return (buf[((PIC_HEIGHT_MAX-1-y)*PIC_WIDTH_MAX+x)/4]>>shift[x%4])&3; 
}

void set_pixel(BYTE *buf,int x,int y,int c)
{
	if (bitspixel==2) {
		static BYTE and_mask[4]={0x3f,0xcf,0xf3,0xfc};
		static BYTE shift[4]={6,4,2,0};
		c&=3;
		if (x<0 || MAX_WIDTH<=x || y<0 || MAX_HEIGHT<=y) {
//			wsprintf(Message,TEXT("%d %d %d"),x,y,c);
//			MessageBox( NULL, Message, TEXT("Error"), MB_OK ) ;
			return;
		}
		int k=((MAX_HEIGHT-1-y)*MAX_WIDTH+x)/4;
		buf[k]&=and_mask[x%4];
		buf[k]|=c<<shift[x%4];
	}
	if (bitspixel==24) {
		if (x<0 || MAX_WIDTH<=x || y<0 || MAX_HEIGHT<=y) return;
		int k=((MAX_HEIGHT-1-y)*MAX_WIDTH+x)*3;
		buf[k  ]=(c>>16)&0xff;
		buf[k+1]=(c>>8 )&0xff;
		buf[k+2]=(c>>0 )&0xff;
	}
}
