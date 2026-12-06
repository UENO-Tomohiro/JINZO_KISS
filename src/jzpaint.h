extern HINSTANCE ghInst;
extern HWND      ghWnd;
extern HWND      ghWndCB;

#define	PIC_WIDTH_MAX	800
#define PIC_HEIGHT_MAX	600

extern int bitspixel;

typedef struct {
	BITMAPINFOHEADER	bmih ;
	RGBQUAD	rgq[ 256 ] ;
} BMI ;
extern BMI	bmi;
extern BITMAPFILEHEADER	BmpFH ;
extern BITMAPINFOHEADER	BmpIH ;

extern int	winWidth,winHeight;
extern int bmp_width,bmp_height,bmp_pixel;

extern BOOL load_bmp(HWND);
extern void load_core(HWND,TCHAR *);
extern void	set_pixel(BYTE *,int,int,int);
extern BYTE	get_pixel(BYTE *,int,int); 

extern BYTE *baseBuf,*bgBuf;
extern HDC	baseDC,bgDC;		// オフスクリーン

extern BOOL load_line_cansel_flag;  
extern TCHAR edit_filename[MAX_PATH+1];


//--------------------------------------//

extern TCHAR	Message[256];

extern	BOOL load_cnf_file(TCHAR	path[MAX_PATH],TCHAR cnf_fn[MAX_PATH]);

#define MAX_WIDTH	800
#define	MAX_HEIGHT	600
#define	MAX_COLOR	256
#define	MAX_CELL	512
#define	MAX_OBJ		256
#define	MAX_SET		10
#define	MAX_PAL_FILE	10

typedef struct {
	int	org_x[MAX_SET],org_y[MAX_SET];
	int	x[MAX_SET],y[MAX_SET];
	int		fix,ini_fix;
} OBJ;

typedef struct {
	int		mark;
	int		bpp;
	int		width,height;
	int		x_offset,y_offset; 
	BYTE	*data;
	int		pal;
	BOOL	set[MAX_SET];
	TCHAR	name[MAX_PATH];
	int		data_offset;
} CELL;

typedef struct {
	BYTE	r,g,b;
} COL;

typedef struct {
	int		bpp;
	int		num;
	int		max;
	int		**data;
} PAL;

typedef struct {
	int	width,height;
	int	pal[MAX_SET];
} CNF;

extern CNF		cnf;
extern CELL		cell[MAX_CELL];
extern PAL		pal[MAX_PAL_FILE];
//extern OBJ		object[MAX_OBJ];
extern int		pal_max;
extern int		cell_max;
extern int		set_max;
extern void	calc_all(int);
extern void	calc_move(int,int,int,int,int,int,int,int,RECT *);
extern void	calc_area(int,int,int,int,int);
extern int	detect_pos(int,int,int,int,int);
extern void abandon_all(void);
extern void change_set(int,int);
extern int	cbh;
extern int	gray_background;
extern int	bg_num;