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

BOOL	load_cnf_file(TCHAR *,TCHAR *);

extern CNF cnf;

BOOL load_cnf_file(TCHAR	*path,TCHAR *cnf_fn)
{
	HANDLE	hFile;
	DWORD	readsize ;
	TCHAR	fn[MAX_PATH];

	wsprintf(fn,TEXT("%s%s"),path,cnf_fn);
	
	hFile = CreateFile( fn, GENERIC_READ, FILE_SHARE_READ,
				0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0 ) ;
	if ( hFile == INVALID_HANDLE_VALUE ) {
		wsprintf(Message,TEXT("Cnf File Open error (%s)"),fn) ;
		MessageBox( NULL, Message, TEXT("Error"), MB_OK ) ;
		return FALSE;
	}

	for (;;) {
		TCHAR	str[1024];
		BOOL	eof_flag=FALSE;
		int		i;
		for (i=0;;i++) {
			ReadFile( hFile, &str[i], 1, &readsize, NULL );
			if (readsize==0) {
				eof_flag==TRUE;
				break;
			}
			if (str[i]==0x0d) {
				ReadFile( hFile, &str[i], 1, &readsize, NULL );
				str[i]='\0';
				break;
			}
		}
		if (eof_flag==TRUE) break;
		if (str[0]==';') continue;
		if (str[0]=='(') {
			int j;
			j=0;
			for (i=1;;i++) {
				if (str[i]==',') {
					i++;
					break;
				}
				j=j*10+str[i]-'0';
			}
			cnf.width=j;
			j=0;
			for (;;i++) {
				if (str[i]==',') break;
				j=j*10+str[i]-'0';
			}
			cnf.height=j;
		}
		if (str[0]=='%') {
		}
		if (str[0]=='#') {
		}
		if (str[0]=='$') {
		}
	}

	return TRUE;
}
