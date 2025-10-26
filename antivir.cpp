#include<stdio.h>
#include<conio.h>
#include<ctype.h>
#include<dos.h>
#include<dir.h>
#include<stdlib.h>
#include<string.h>
#include<graphics.h>

void menu();
void scan();
void options();
void help();
void about();
void view();
void check_dir(char dir[]);
int  check_vir(char *file_name);
int  clean_vir(char *file_name);
int  delete_vir(char *file_name);
void copy_file(char file1[],char file2[]);
// All Functions Related To Handle Mouse;
int  initmouse();//------------------------------------//Initialize Mouse;
void showmouseptr();//---------------------------------//Show Mouse Pointer;
void hidemouseptr();//---------------------------------//Hide Mouse Pointer;
void getmouseptr(int *m_button,int *m_p_x, int *m_p_y);//Get Position Of Mouse Pointer;
void movemouseptr(int pointer_x,int pointer_y);//------//Move Mouse Pointer;
void restrictmouseptr(int x1,int y1,int x2,int y2);//--//Restrict Mouse Pointer's Movement;
void changemouseptr(int mark[],int m_p_x,int m_p_y);//-//Change Mouse Pointer;
int getmousemtn();//-----------------------------------//Get Mouse Pointer's Motion Status;
int getmousemtn_dosbox_x();//--------------------------//Get Mouse Pointer's Motion Status;
int get_mouse_x();//-----------------------------------//Get Mouse Pointer's X Position;
int get_mouse_y();//-----------------------------------//Get Mouse Pointer's Y Position;
int mouse_over(int x1,int y1,int x2,int y2);//---------//Check Mouse Pointer Over Specify Area;
int mouse_click(int x1,int y1,int x2,int y2);//--------//Check Button Click Over Specify Area;
//Basic Common Functions;
void main_background();//-----------------------------------//Draw Main Background;
void text_box1(int x1,int y1,int x2,int y2);//--------------//Text_box No :- 1;
void text_box2(int x1,int y1,int x2,int y2);//--------------//Text_box No :- 2;
void text_boxc(int x1,int y1,int x2,int y2,int c1,int c2);////Text_box Common;
void text_box(char msg[],int x1,int y1,int x2,int y2,int c1,int c2,int col);////Text_box Common;
void check_box(int *choice_int,int x1,int y1,int x2,int y2,int col,int sel_col);
int  menu_maker(char *menu[],char *keys,int count,int dis,int x_start,int y_start,int text_col,int sel_col);
void far handler(unsigned deverr, unsigned errval, unsigned far *devhdr);
void strtolower(char* src, char* dst);

FILE *fp;
union REGS in, out;
static int lastx=0, lasty=0; // For mouse motion tracking
int gd = DETECT, gm, button, i, j = 0, k = 0;
int tmp1, tmp2, choice, x, y;
static long total_scanned = 0, total_vir = 0, total_dir = 0;
static int cured_vir = 0, deleted_vir = 0, still_infected = 0;
static int temp_total, temp_cured, temp_deleted, temp_still_infected;
static int max_drv = 0, v_log = 1, drv_sel = 1, temp_int, drv_scan[26], cur_drv = 2;
char ch, drive_name[26][4], t_scan[12], t_vir[12], c_vir[12], d_vir[12], s_vir[12], t_dir[12];
char *main_menu_str[] = {
	"Start Scan",
	"Options",
	"Helps",
	"About",
	"Quit",
};

void main() {
	clrscr();
	cur_drv = getdisk();
	setdisk(0);
	i = 0;

	if (getdisk() == 0) {
		sprintf(drive_name[i++], "A:");
	}

	for (int chk_drv = 2; chk_drv < 26; ++chk_drv)
	{
		setdisk(chk_drv);
		if (chk_drv == getdisk())
			sprintf(drive_name[i++], "%c:", (char)(chk_drv + 65));
	}
	max_drv = i;
	setdisk(cur_drv);
	fp = fopen("Virus.log", "wb");
	fclose(fp);
	initgraph(&gd, &gm, "bgi");
	_harderr(handler);
	menu();
	getch();
	closegraph();
	exit(0);
}

void menu() {
	hidemouseptr();
	main_background();
	settextstyle(0,0,2);
	settextjustify(1,1);
	setcolor(1);
	outtextxy(325,128,"Main Window");
	settextstyle(2,0,4);
	text_box("Available Drives",109,148,530,178,7,8,15);
	text_box("AntiVirus - Search For HTML.Redlof.@",109,190,530,360,7,8,15);
	text_box("Activities",289,205,520,350,7,8,15);
	settextstyle(0,0,1);
	setcolor(15);
	for (i=0;i<max_drv;++i) {
		outtextxy(120+25*i,165,drive_name[i]);
	}
	settextstyle(2,0,4);
	setcolor(0);
	outtextxy(300,220,"This Antivirus Scannes All Files");
	outtextxy(300,240,"And Cures All Affected Hyper Text");
	outtextxy(300,260,"Documents, Web Pages & Java Scripts.");
	outtextxy(300,280,"It Performs Scan Very Quickly.");
	setcolor(4);
	outtextxy(300,320,"If You have Any Other AntiVirus Then");
	outtextxy(300,335,"Disable Auto-Protect & Run It.");
	showmouseptr();settextstyle(2,0,6);
	choice=menu_maker(main_menu_str,"12345",5,30,140,200,14,4);
		 if (choice==1) scan();
	else if (choice==2) options();
	else if (choice==3) help();
	else if (choice==4) about();
	else if (choice==5) { closegraph(); exit(0); }
	else { closegraph(); exit(1); }
}

void scan() {
	total_dir=total_scanned=total_vir=cured_vir=deleted_vir=still_infected=0;
	hidemouseptr();
	main_background();
	settextstyle(0,0,2);
	setcolor(1);outtextxy(300,125,"Scanning");
	settextstyle(2,0,4);
	text_box("Scanning .....",109,140,530,203,7,8,15);
	text_box("Status",        109,215,530,330,7,8,15);
	setcolor(15);
	outtextxy(120,157,"Drive");outtextxy(180,157,":");
	outtextxy(120,172,"Directory");outtextxy(180,172,":");
	outtextxy(120,187,"File");outtextxy(180,187,":");
	outtextxy(120,235,"Scanned ");outtextxy(180,235,":");outtextxy(230,235,"0");outtextxy(250,235,"Files");
	outtextxy(120,255,"Affected");outtextxy(180,255,":");outtextxy(230,255,"0");outtextxy(250,255,"Files");
	outtextxy(120,280,"Repaired");outtextxy(180,280,":");outtextxy(230,280,"0");outtextxy(250,280,"Files (Now Ready And Safe For Use)");
	outtextxy(120,300,"Deleted ");outtextxy(180,300,":");outtextxy(230,300,"0");outtextxy(250,300,"Files (Not Important And Harmful)");
	outtextxy(120,320,"Unsafe  ");outtextxy(180,320,":");outtextxy(230,320,"0");outtextxy(250,320,"Files (Still Infected)");
	setcolor(8);line(120,268,500,268);setcolor(7);line(120,269,500,269);
	settextstyle(2,0,6);
	text_box2(290,340,350,360);text_box2(289,339,351,361);
	setcolor(15);outtextxy(302,346,"Stop");
	showmouseptr();
	settextstyle(2,0,4);
	if (drv_sel==1) {
		for (int chk_i=0;chk_i<max_drv;++chk_i) {
			setfillstyle(1,9);bar(190,154,240,163);
			outtextxy(190,157,drive_name[chk_i]);
			check_dir(drive_name[chk_i]);
		}
	}
	else if (drv_sel==2) {
		for (int chk_i=0;chk_i<max_drv;++chk_i) {
			if (drv_scan[chk_i]==1) {
				setfillstyle(1,9);bar(190,154,240,163);
				outtextxy(190,157,drive_name[chk_i]);
				check_dir(drive_name[chk_i]);
			}
		}
	}
	if (v_log) view();else menu();
}

void options() {
	hidemouseptr();
	main_background();
	settextstyle(0,0,2);
	setcolor(1); outtextxy(300,140,"Options");
	settextstyle(2,0,4);
	text_box("File Scanning Options",109,170,530,300,7,8,15);
	text_box("General Options",      119,190,318,236,7,8,15);
	text_box("Backup File",          119,246,318,295,7,8,15);
	text_box("Drive Options",        322,190,520,295,7,8,15);
	setcolor(15);outtextxy(142,212,"View Statistics When Finished");
	setcolor(8);outtextxy(142,272,"Creat Backup of Affected Files");
	setcolor(15);
	outtextxy(355,212,"Check All Drives");
	outtextxy(355,237,"Check Selected Drives");
	setcolor(8);  line(142,218,147,218); line(391,218,396,218); line(391,243,396,243);
	setcolor(15); line(142,219,147,219); line(391,219,396,219); line(391,244,396,244);
	setfillstyle(1,15);
	text_boxc(127,209,136,218,8,7); text_boxc(128,210,135,217,8,7); bar(128+1,210+1,135-1,217-1);
	text_boxc(127,269,136,278,8,7); text_boxc(128,270,135,277,8,7); //bar(128+1,270+1,135-1,277-1);
	text_boxc(339,209,348,218,8,7); text_boxc(340,210,347,217,8,7); bar(340+1,210+1,347-1,217-1);
	text_boxc(339,234,348,243,8,7); text_boxc(340,235,347,242,8,7); bar(340+1,235+1,347-1,242-1);
	setfillstyle(1,1);bar(340+2,210+2,347-2,217-2); bar(128+2,210+2,135-2,217-2);
	for (i=0,j=180/max_drv;i<max_drv;++i) {
		setcolor(8);outtextxy(340+j*i,260,drive_name[i]);
		text_boxc(339+j*i,269,348+j*i,278,8,7);text_boxc(340+j*i,270,347+j*i,277,8,7);
	}
	text_box2(290,325,350,345);
	text_box2(289,324,351,346);
	settextstyle(2,0,6);
	setcolor(15);outtextxy(312,332,"OK");
	showmouseptr();drv_sel=1;
	settextstyle(2,0,4);
	while(ch!=28) {
		while(!kbhit()) {
			tmp1=drv_sel; k=0;
			if (mouse_click(290,325,350,345)==1) {k=1;menu();break;}
			if (mouse_over(127,209,295,218)==1) check_box(&v_log,127,209,295,218,15,1);
			if (mouse_click(339,209,455,218)==1) drv_sel=1;
			if (mouse_click(339,234,485,243)==1) drv_sel=2;
			if (drv_sel==2) for (i=0,j=180/max_drv;i<max_drv;++i) {
				if (mouse_over(339+j*i,269,348+j*i,278)==1) check_box(&drv_scan[i],339+j*i,269,348+j*i,278,15,1);
			}
			if (drv_sel!=tmp1||tmp2!=drv_sel) {
			if (drv_sel==1) {hidemouseptr();setfillstyle(1,15);bar(340+1,235+1,347-1,242-1);setfillstyle(1,1);bar(340+2,210+2,347-2,217-2);showmouseptr();}
			if (drv_sel==2) {hidemouseptr();setfillstyle(1,15);bar(340+1,210+1,347-1,217-1);setfillstyle(1,1);bar(340+2,235+2,347-2,242-2);showmouseptr();}
			for (i=0,j=180/max_drv;i<max_drv;++i) {
			if (drv_sel==1) setcolor(8);else setcolor(15);outtextxy(340+j*i,260,drive_name[i]);
			if (drv_sel==1) setfillstyle(1,9);else setfillstyle(1,15);bar(340+j*i+1,270+1,347+j*i-1,277-1);
			if (drv_sel==2&&drv_scan[i]==1) {setfillstyle(1,1);bar(340+j*i+2,270+2,347+j*i-2,277-2);}}
			tmp2=drv_sel;
			}
		}
		tmp2=drv_sel;
		ch=getch();
		if (tolower(ch)=='a'||ch==30) drv_sel=1;
		if (tolower(ch)=='s'||ch==31) drv_sel=2;
		if (tolower(ch)=='v'||ch==47) {
			if (v_log==1) { v_log=0;setfillstyle(1,15); }
			else { v_log=1;setfillstyle(1,1); }
			bar(130,212,133,215);
		}
		if (drv_sel==2) {for (i=0;i<max_drv;++i)
		if (ch==i+49) {if (drv_scan[i]==0) drv_scan[i]=1;else drv_scan[i]=0;
		if (drv_scan[i]==1) setfillstyle(1,1);else setfillstyle(1,15);bar(340+j*i+2,270+2,347+j*i-2,277-2);}}
		if (ch==13||ch==32) break;
	}
	if (!k) menu();
}
void check_dir(char dir[]) {
	struct ffblk ffblk;
	int done,vir_cln_actn;
	char files[160],find_files[160],attr_file[180];
	setcolor(15);setfillstyle(1,9);settextstyle(2,0,4);
	sprintf(find_files,"%s\\*.*",dir);
	sprintf(t_dir,"%6ld",++total_dir);
	if (textwidth(dir)>330) settextstyle(2,0,3);
	if (textwidth(dir)>330) settextstyle(2,0,2);
	if (textwidth(dir)>330) settextstyle(2,0,1);
	if (mouse_over(190,142,528,178)==1) hidemouseptr();
	bar(190,169,528,178);outtextxy(190,172,dir);
	if (mouse_over(190,142,528,178)==1) showmouseptr();
	settextstyle(2,0,4);
	if (strcmp(dir," ")==0) done = findfirst("*.*",&ffblk,FA_DIREC|FA_HIDDEN|FA_SYSTEM);
	else done = findfirst(find_files,&ffblk,FA_DIREC|FA_HIDDEN|FA_SYSTEM);
	while (!done) {
		if (strcmp(ffblk.ff_name,"..")!=0&&strcmp(ffblk.ff_name,".")!=0&&ffblk.ff_fsize==0) {
		if (strcmp(dir," ")==0)  sprintf(files,"%s",ffblk.ff_name);
		else sprintf(files,"%s\\%s",dir,ffblk.ff_name);
		check_dir(files);
		}
		done = findnext(&ffblk);
	}
	//Checking of Files
	if (strcmp(dir," ")==0) done = findfirst("*.*",&ffblk,FA_HIDDEN|FA_SYSTEM|FA_RDONLY|FA_ARCH);
	else done = findfirst(find_files,&ffblk,FA_HIDDEN|FA_SYSTEM|FA_RDONLY|FA_ARCH);
	while (!done) {
		if (strcmp(dir," ")==0)  sprintf(files,"%s",ffblk.ff_name);
		else sprintf(files,"%s\\%s",dir,ffblk.ff_name);
		if (mouse_click(290,340,350,360)==1) {if (v_log) view();else menu();break;}
		if (mouse_over(190,165,260,193)==1) hidemouseptr();
		bar(190,182,260,193);outtextxy(190,187,ffblk.ff_name);
		if (mouse_over(190,165,260,193)==1) showmouseptr();
		sprintf(t_scan,"%6ld",++total_scanned);
		sprintf(t_vir,"%6ld",total_vir);
		sprintf(c_vir,"%6d",cured_vir);
		sprintf(d_vir,"%6d",deleted_vir);
		sprintf(s_vir,"%6d",still_infected);
		if (mouse_over(190,215,240,240)==1) hidemouseptr();
		bar(190,232,240,240);outtextxy(200,235,t_scan);
		if (mouse_over(190,215,240,240)==1) showmouseptr();
		if ((temp_total!=total_vir||temp_cured!=cured_vir||temp_deleted!=deleted_vir||temp_still_infected!=still_infected)
		&&mouse_over(190,245,243,325)==1) hidemouseptr();
		if (temp_total!=total_vir) { bar(190,252,240,260); outtextxy(200,255,t_vir); }
		if (temp_cured!=cured_vir) { bar(190,277,240,285); outtextxy(200,280,c_vir); }
		if (temp_deleted!=deleted_vir) { bar(190,297,240,305); outtextxy(200,300,d_vir); }
		if (temp_still_infected!=still_infected) { bar(190,317,240,325); outtextxy(200,320,s_vir); }
		if ((temp_total!=total_vir||temp_cured!=cured_vir||temp_deleted!=deleted_vir||temp_still_infected!=still_infected)
		&&mouse_over(190,245,243,325)==1) showmouseptr();
		temp_total=total_vir;
		temp_cured=cured_vir;
		temp_deleted=deleted_vir;
		temp_still_infected=still_infected;
		vir_cln_actn=check_vir(files);
		if (vir_cln_actn==1) {
			++total_vir;
			if (clean_vir(files)) {++cured_vir;}
			else {
				sprintf(attr_file,"attrib -s -r -a -h %s",files);
				system(attr_file);
				if (clean_vir(files)) {++cured_vir;}
				else ++still_infected;
				sprintf(attr_file,"attrib -s +r -a +h %s",files);
				system(attr_file);
			}
		}
		else if (vir_cln_actn==2) {
			++total_vir;
			if (delete_vir(files)) { ++deleted_vir; }
			else {
				sprintf(attr_file,"attrib -s -r -a -h %s",files);
				system(attr_file);
				if (delete_vir(files)) {++deleted_vir;}
				else ++still_infected;
			}
		}
		else {   }

		if (vir_cln_actn!=0) { fp=fopen("Virus.log","a+"); fprintf(fp,"Affected  - %s\n",files); fclose(fp); }
		done = findnext(&ffblk);
	}
}

int check_vir(char *file_name) {
	char vir_s[80]; int clr_vir=0;
	char lower_name[160];
	strtolower(file_name, lower_name); //Convert filename to lowercase for case-insensitive comparison //Improved later
	if (strcmp(&lower_name[strlen(lower_name)-10], "kernel.dll") == 0) return 2;
	else if (strcmp(&lower_name[strlen(lower_name)-10], "kjwall.gif") == 0) {
		fp=fopen(file_name,"rb");
		fscanf(fp,"%s",vir_s);
		fclose(fp);
		for (i=0;i<strlen(vir_s);++i) tolower(vir_s[i]);
		if (strcmp(vir_s,"<body")==0) return 1;
		else return 2;
	}
	else if (strcmp(&lower_name[strlen(lower_name)-3], "htt") == 0) {
		fp=fopen(file_name,"rb");
		fscanf(fp,"%s",vir_s);
		fclose(fp);
		for (i=0;i<strlen(vir_s);++i) vir_s[i]=tolower(vir_s[i]);
		if (strcmp(vir_s,"<body")==0) return 1;
		else return 0;
	}
	else if (strcmp(&lower_name[strlen(lower_name)-3], "htm") == 0
		|| strcmp(&lower_name[strlen(lower_name)-2], "js") == 0) {
		fp=fopen(file_name,"rb");
		fpos_t file_pos;
		fseek(fp,2,2);
		fgetpos(fp, &file_pos);
		file_pos-=60;
		fsetpos(fp, &file_pos);
		fread(vir_s,50,1,fp);
		fclose(fp);
		for (i=0;i<20;++i) {
			if (tolower(vir_s[i+0])=='e'
				&&tolower(vir_s[i+1])=='x'
				&&tolower(vir_s[i+2])=='e'
				&&tolower(vir_s[i+3])=='c'
				&&tolower(vir_s[i+4])=='u'
				&&tolower(vir_s[i+5])=='t'
				&&tolower(vir_s[i+6])=='e'
				&&tolower(vir_s[i+7])=='('
				&&tolower(vir_s[i+8])=='t'
				&&tolower(vir_s[i+9])=='h'
				&&tolower(vir_s[i+10])=='i'
				&&tolower(vir_s[i+11])=='s'
				&&tolower(vir_s[i+12])=='t'
				&&tolower(vir_s[i+13])=='e'
				&&tolower(vir_s[i+14])=='x'
				&&tolower(vir_s[i+15])=='t'
				&&tolower(vir_s[i+16])==')') {
				clr_vir=1;
				break;
			}
			else clr_vir=0;
		}
		if (clr_vir!=0) return 1;
		else return 0;
	}
	return 0;
}

int  clean_vir(char *file_name) {
	FILE *f_open,*f_write;
	char temp_char[500][2];int temp_max=0,chk_fin=0;
	f_open=fopen(file_name,"rb");
	if (f_open) {
		f_write=fopen("Temp.vir","wb");
		for (long i=0;i<100000000;++i) {
			if (!feof(f_open)) {
				fread(temp_char[0],1,1,f_open);
				if (chk_fin==1) break;
				if (temp_char[0][0]=='<') {
					for (j=1,temp_max=449;j<450;++j) {
						fread(temp_char[j],1,1,f_open);
						if (temp_char[j][0]=='>') { temp_max=j; break; }
					}
					//Virus Check Start -> Definitions
					if (tolower(temp_char[1][0])=='b'
					&&tolower(temp_char[2][0])=='o'
					&&tolower(temp_char[3][0])=='d'
					&&tolower(temp_char[4][0])=='y'
					&&tolower(temp_char[5][0])==' '
					&&tolower(temp_char[6][0])=='o'
					&&tolower(temp_char[7][0])=='n'
					&&tolower(temp_char[8][0])=='l'
					&&tolower(temp_char[9][0])=='o') {}
				else if (tolower(temp_char[1][0])=='s'
					&&tolower(temp_char[2][0])=='c'
					&&tolower(temp_char[3][0])=='r'
					&&tolower(temp_char[4][0])=='i'
					&&tolower(temp_char[5][0])=='p'
					&&tolower(temp_char[6][0])=='t'
					&&tolower(temp_char[7][0])==' '
					&&tolower(temp_char[8][0])=='l'
					&&tolower(temp_char[9][0])=='a'
					&&tolower(temp_char[10][0])=='n'
					&&tolower(temp_char[11][0])=='g'
					&&tolower(temp_char[12][0])=='u'
					&&tolower(temp_char[13][0])=='a'
					&&tolower(temp_char[14][0])=='g'
					&&tolower(temp_char[15][0])=='e'
					&&tolower(temp_char[16][0])=='='
					&&tolower(temp_char[17][0])=='v'
					&&tolower(temp_char[18][0])=='b'
					&&tolower(temp_char[19][0])=='s'
					&&tolower(temp_char[20][0])=='c'
					&&tolower(temp_char[21][0])=='r'
					&&tolower(temp_char[22][0])=='i'
					&&tolower(temp_char[23][0])=='p'
					&&tolower(temp_char[24][0])=='t'
					&&tolower(temp_char[25][0])=='>') {
						for (k=25,temp_max=499;k<50;++k) {
							fread(temp_char[k],1,1,f_open);
							if (temp_char[k][0]=='"') { temp_max=j+k-25; break; }
						}
						for (k=24;k<35;++k) {
							if (tolower(temp_char[k+1][0])=='d'
							&&tolower(temp_char[k+2][0])=='o'
							&&tolower(temp_char[k+3][0])=='c'
							&&tolower(temp_char[k+4][0])=='u'
							&&tolower(temp_char[k+5][0])=='m'
							&&tolower(temp_char[k+6][0])=='e'
							&&tolower(temp_char[k+7][0])=='n'
							&&tolower(temp_char[k+8][0])=='t'
							&&tolower(temp_char[k+9][0])=='.'
							&&tolower(temp_char[k+10][0])=='w'
							&&tolower(temp_char[k+11][0])=='r'
							&&tolower(temp_char[k+12][0])=='i'
							&&tolower(temp_char[k+13][0])=='t'
							&&tolower(temp_char[k+14][0])=='e') chk_fin=1;
						}
						if (chk_fin==0)  for (j=0;j<=temp_max;++j) fwrite(temp_char[j],1,1,f_write);
					}
					else {
						for (j=0;j<=temp_max;++j)
						fwrite(temp_char[j],1,1,f_write);
					}
				}
				else	fwrite(temp_char[0],1,1,f_write);
			}
			else break;
		}
	  	fclose(f_write);
	}
	fclose(f_open);
	fp=fopen(file_name,"a+");
	fclose(fp);
	copy_file("Temp.vir",file_name);
	remove("Temp.vir");
	if (fp) return 1;
	else   return 0;
}

int delete_vir(char *file_name) {
	FILE *f_open;
	f_open=fopen(file_name,"wb"); //Make sure the content is delete even if the remove fails
	if (f_open) fclose(f_open);
	k=remove(file_name);
	if (k==0) return 1;
	else      return 0;
}

void copy_file(char file1[],char file2[]) {
	FILE *f_open,*f_write;char t_char[20];
	f_open=fopen(file1,"rb");
	if (f_open) {
		f_write=fopen(file2,"wb");
		if (f_write) {
			for (long i=0;i<100000000;++i) {
				if (!feof(f_open)) {
					fread(t_char,1,1,f_open);
					if (f_write) fwrite(t_char,1,1,f_write);
				}
				else break;
			}
			fclose(f_write);
		}
		fclose(f_open);
	}
}

void view() {
	hidemouseptr();
	main_background();
	settextstyle(0,0,2);
	setcolor(1);outtextxy(300,125,"Result");
	settextstyle(2,0,4);
	text_box("Scanning Completed",109,140,530,203,7,8,15);
	text_box("Status",        109,215,530,330,7,8,15);
	setcolor(15);
	outtextxy(120,157,"Total Drive");outtextxy(210,157,":");
	outtextxy(120,172,"Total Directory");outtextxy(210,172,":");outtextxy(280,172,"Found");
	outtextxy(120,187,"Total File");outtextxy(210,187,":");outtextxy(280,187,"Found");
	outtextxy(120,235,"Total Scanned ");outtextxy(210,235,":");outtextxy(280,235,"Files");
	outtextxy(120,255,"Total Affected");outtextxy(210,255,":");outtextxy(280,255,"Files");
	outtextxy(120,280,"Total Repaired");outtextxy(210,280,":");outtextxy(280,280,"Files (Now Ready And Safe For Use)");
	outtextxy(120,300,"Total Deleted ");outtextxy(210,300,":");outtextxy(280,300,"Files (Not Important And Harmful)");
	outtextxy(120,320,"Total Unsafe  ");outtextxy(210,320,":");outtextxy(280,320,"Files (Still Infected)");
	sprintf(t_dir,"%6ld",total_dir);
	sprintf(t_scan,"%6ld",total_scanned);
	sprintf(t_vir,"%6ld",total_vir);
	sprintf(c_vir,"%6d",cured_vir);
	sprintf(d_vir,"%6d",deleted_vir);
	sprintf(s_vir,"%6d",still_infected);
	if (drv_sel==1) {
		setfillstyle(1,9);bar(220,154,450,163);
		for (int chk_i=0;chk_i<max_drv;++chk_i) {
				outtextxy(230+15*chk_i,157,drive_name[chk_i]);
				}
	}
	else if (drv_sel==2) {
		for (int chk_i=0,k=0;chk_i<max_drv;++chk_i) {
			if (drv_scan[chk_i]==1) {
					outtextxy(230+15*k++,157,drive_name[chk_i]);
			}
		}
	}
	setcolor(8);line(120,268,500,268);setcolor(7);line(120,269,500,269);
	setcolor(15);
	outtextxy(230,172,t_dir);
	outtextxy(230,187,t_scan);
	outtextxy(230,235,t_scan);
	outtextxy(230,255,t_vir);
	outtextxy(230,280,c_vir);
	outtextxy(230,300,d_vir);
	outtextxy(230,320,s_vir);
	settextstyle(2,0,6);
	text_box2(290,340,350,360);text_box2(289,339,351,361);
	setcolor(15);outtextxy(302,346,"OK");
	showmouseptr();
	settextstyle(2,0,4);
	hidemouseptr();settextstyle(2,0,6);
	setfillstyle(1,9);bar(291,341,349,359);
	setcolor(15);outtextxy(312,347,"OK");
	showmouseptr();
	while(!kbhit()) {
		k=0;
		if (mouse_click(290,340,350,360)==1) { k=1; menu(); break; }
		if (kbhit()) {
		while(kbhit()) getch();
		break;}
	}
	if (!k) menu();
}

void help() {
	hidemouseptr();
	main_background();
	settextstyle(0,0,2);
	setcolor(1);outtextxy(300,140,"Help");
	settextstyle(2,0,4);
	text_box("Help *= F1",109,165,530,320,7,8,15);
	text_box("Careless",  119,180,520,250,7,8,1);
	text_box("Careful",   119,260,520,310,7,8,4);

	settextstyle(2,0,6);
	setcolor(11);outtextxy(130,230,"Very Easy to Use.Start Cleaning Viruses.");
	setcolor(14);outtextxy(130,200,"Better to Scan all Drives for Viruses");
	setcolor(15);outtextxy(145,282,"Keep Your Windows Antivirus Disable");
	text_box2(290,340,350,360);text_box2(289,339,351,361);
	setcolor(15);outtextxy(312,347,"OK");
	showmouseptr();
	while(!kbhit()) {
		k=0;
		if (mouse_click(290,340,350,360)==1) { k=1; menu(); break; }
		if (kbhit()) {
			while(kbhit()) getch();
			break;
		}
	}
	if (!k) menu();
}

void about() {
	hidemouseptr();
	main_background();
	settextstyle(0,0,2);
	setcolor(1);outtextxy(300,140,"About");
	settextstyle(2,0,4);
	text_box("Programmer *= C",109,165,530,320,7,8,15);
	text_box("Normal",  119,180,520,310,7,8,1);
	text_box("Special",   129,270,510,305,7,8,4);

	settextstyle(2,0,6);
	setcolor(1);outtextxy(130,200,"Abdullah Ibne Alam(Shohag).");
	setcolor(11);outtextxy(385,200,"Stdno: 011436.");
	setcolor(14);outtextxy(138,220,"Room No : 403. South Hall of Residence.");
	setcolor(10);outtextxy(162,240,"Islamic University of Technology.");
	setcolor(4);outtextxy(150,286,"A Student of Mechanical Engineering.");

	text_box2(290,340,350,360);text_box2(289,339,351,361);
	setcolor(15);outtextxy(312,347,"OK");
	showmouseptr();
	while(!kbhit()) {
		k=0;
		if (mouse_click(290,340,350,360)==1) { k=1; menu(); break; }
		if (kbhit()) {
			while(kbhit()) getch();
			break;
		}
	}
	if (!k) menu();
}

int menu_maker(char *menu[],char *keys,int count,int dis,int x_start,int y_start,int text_col,int sel_col) {
	int len=0,x_end;
	char temp[10];
	settextjustify(0,1);
	for (i=0;i<count;++i) if (textwidth(menu[i])>len) len=textwidth(menu[i]);
	x_end=x_start+len+textwidth("1. ")+12;
	choice=1;tmp1=0;temp_int=0;
	while(ch!=28) {
		while(!kbhit()) {
			tmp2=choice;
			// if (getmousemtn()) {
			if (getmousemtn_dosbox_x()) {
				if (mouse_over(x_start,y_start+dis*0,x_end,y_start+dis*1)==1) choice=1;
				if (mouse_over(x_start,y_start+dis*1,x_end,y_start+dis*2)==1) choice=2;
				if (mouse_over(x_start,y_start+dis*2,x_end,y_start+dis*3)==1) choice=3;
				if (mouse_over(x_start,y_start+dis*3,x_end,y_start+dis*4)==1) choice=4;
				if (mouse_over(x_start,y_start+dis*4,x_end,y_start+dis*5)==1) choice=5;
			}
			if (mouse_click(x_start,y_start+dis*0,x_end,y_start+dis*1)==1) { return 1; }
			if (mouse_click(x_start,y_start+dis*1,x_end,y_start+dis*2)==1) { return 2; }
			if (mouse_click(x_start,y_start+dis*2,x_end,y_start+dis*3)==1) { return 3; }
			if (mouse_click(x_start,y_start+dis*3,x_end,y_start+dis*4)==1) { return 4; }
			if (mouse_click(x_start,y_start+dis*4,x_end,y_start+dis*5)==1) { return 5; }
			if (tmp1!=choice||tmp2!=choice||temp_int==0) {
				hidemouseptr();
				for (i=0;i<count;++i) {
					if (choice==i+1) setcolor(sel_col);
					else setcolor(text_col);
					sprintf(temp,"%d. ",i+1);
					outtextxy(x_start+5,y_start+15+(i*dis),temp);
					outtextxy(x_start+5+textwidth(temp),y_start+15+(i*dis),menu[i]);
				}
				// Improved above loop to reduce code redundancy
				// if (choice==1) setcolor(sel_col); else setcolor(text_col);
				// outtextxy(x_start+5,y_start+15,"1."); outtextxy(x_start+5+textwidth("1. "),y_start+15,menu[0]);
				// if (choice==2) setcolor(sel_col); else setcolor(text_col);
				// outtextxy(x_start+5,y_start+45,"2."); outtextxy(x_start+5+textwidth("2. "),y_start+45,menu[1]);
				// if (choice==3) setcolor(sel_col); else setcolor(text_col);
				// outtextxy(x_start+5,y_start+75,"3."); outtextxy(x_start+5+textwidth("3. "),y_start+75,menu[2]);
				// if (choice==4) setcolor(sel_col); else setcolor(text_col);
				// outtextxy(x_start+5,y_start+105,"4."); outtextxy(x_start+5+textwidth("4. "),y_start+105,menu[3]);
				// if (choice==5) setcolor(sel_col); else setcolor(text_col);
				// outtextxy(x_start+5,y_start+135,"5."); outtextxy(x_start+5+textwidth("5. "),y_start+135,menu[4]);
				showmouseptr();
				tmp1=choice;i=1;temp_int=1;
			}
		}
		tmp1=choice;
		ch=getch();
		if (ch==72||ch==75) {--choice;if (choice<1) choice=5;}
		if (ch==77||ch==80) {++choice;if (choice>5) choice=1;}
		if (ch==27) {return 0;}
		if (ch==13) return choice;
		for (i=0;i<5;++i) if (tolower(ch)==keys[i]) return i+1;
	}
	return 0;
}

void strtolower(char* src, char* dst) {
	int i;
	for (i=0;src[i]!='\0';++i) {
		if (src[i] >='A'&&src[i]<='Z') dst[i]=src[i]+32;
		else dst[i]=src[i];
	}
	dst[i]='\0';
}


//////////////////////////////////////////////////////////////////////////////
//                           Functions For Mouse                            //
int  initmouse()//-------------------------------------//Initialize Mouse;
{
	in.x.ax=0;
	int86(0x33,&in,&out);
	return(out.x.ax);
}
void showmouseptr()//----------------------------------//Show Mouse Pointer;
{
	in.x.ax=1;
	int86(0x33,&in,&out);
}
void hidemouseptr()//----------------------------------//Hide Mouse Pointer;
{
	in.x.ax=2;
	int86(0x33,&in,&out);
}
void getmouseptr(int *m_button, int *m_p_x, int *m_p_y)//Get Position Of Mouse Pointer;
{
	in.x.ax=3;
	int86(0x33,&in,&out);
	*m_button=out.x.bx;
	*m_p_x=out.x.cx;
	*m_p_y=out.x.dx;
}
void movemouseptr(int pointer_x,int pointer_y)//-------//Move Mouse Pointer;
{
	in.x.ax=4;
	in.x.cx=pointer_x;
	in.x.dx=pointer_y;
	int86(0x33,&in,&out);
}
void restrictmouseptr(int x1,int y1,int x2,int y2)//---//Restrict Mouse Pointer's Movement;
{
	in.x.ax=7;
	in.x.cx=x1;
	in.x.dx=x2;
	int86(0x33,&in,&out);
	in.x.ax=8;
	in.x.cx=y1;
	in.x.dx=y2;
	int86(0x33,&in,&out);
}
void changemouseptr(int mark[],int m_p_x,int m_p_y)//--//Change Mouse Pointer;
{
	struct SREGS s;
	in.x.ax=9;
	in.x.bx=m_p_x;
	in.x.cx=m_p_y;
	in.x.dx=(int)mark;
	segread(&s);
	s.es=s.ds;
	int86x(0x33,&in,&out,&s);
}
int getmousemtn()//-----------------------------------//Get Mouse Pointer's Motion Status;
{
	in.x.ax=11;
	int86(0x33,&in,&out);
	if (out.x.cx>0) return 1;
	else if (out.x.dx>0) return 1;
	else return 0;
}
int getmousemtn_dosbox_x()//--------------------------//Get Mouse Pointer's Motion Status;
{
    int btn, x, y;
    getmouseptr(&btn, &x, &y);
    int dx=x-lastx;
    int dy=y-lasty;
    lastx=x; lasty=y;
    return (dx || dy);
}
int get_mouse_x()//-----------------------------------//Get Mouse Pointer's X Position;
{
	in.x.ax=3;
	int86(0x33,&in,&out);
	return out.x.cx;
}
int get_mouse_y()//-----------------------------------//Get Mouse Pointer's Y Position;
{
	in.x.ax=3;
	int86(0x33,&in,&out);
	return out.x.dx;
}
int mouse_over(int x1,int y1,int x2,int y2)//---------//Check Mouse Pointer Over Specify Area;
{
	if (x1<0) x1=0;if (x2<0) x2=0;
	if (y1<0) y1=0;if (y2<0) y2=0;
	if (x1>x2) { temp_int=x1; x1=x2; x2=temp_int; }
	if (y1>y2) { temp_int=y1; y1=y2; y2=temp_int; }
	in.x.ax=3;
	int86(0x33,&in,&out);
	if (out.x.cx>=x1&&out.x.cx<=x2&&out.x.dx>=y1&&out.x.dx<=y2) return 1;
	else return 0;
}
int mouse_click(int x1,int y1,int x2,int y2)//--------//Check Button Click Over Specify Area;
{
	if (x1<0) x1=0;if (x2<0) x2=0;
	if (y1<0) y1=0;if (y2<0) y2=0;
	if (x1>x2) { temp_int=x1; x1=x2; x2=temp_int; }
	if (y1>y2) { temp_int=y1; y1=y2; y2=temp_int; }
	int e=0;
	in.x.ax=1;int86(0x33,&in,&out);
	in.x.ax=3;int86(0x33,&in,&out);
	if (((out.x.bx&1)==1||(out.x.bx&2)==2)&&out.x.cx>=x1&&out.x.cx<=x2&&out.x.dx>=y1&&out.x.dx<=y2) {
		while ((out.x.bx&1)==1||(out.x.bx&2)==2) {
			in.x.ax=3;int86(0x33,&in,&out);
		}
		if (out.x.cx>=x1&&out.x.cx<=x2&&out.x.dx>=y1&&out.x.dx<=y2) e=1;
		else e=0;
	}
	return e;
}
//                           Functions For Mouse                            //
//////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////
//                           Basic Common Functions                         //
void main_background() {
	setfillstyle(1,4);bar(0,0,639,58);
	setfillstyle(1,4);bar(0,422,639,479);
	setfillstyle(1,12);bar(0,64,639,416);
	setcolor(4);line(0,61,639,61);
	setcolor(4);line(0,419,639,419);
	text_box2(0,0,639,60);
	text_box2(1,1,638,59);
	text_box2(0,62,639,418);
	text_box2(1,63,638,417);
	text_box2(0,420,639,479);
	text_box2(1,421,638,478);
	text_box1(38,80,601,400);
	text_box1(39,81,600,399);
	text_box2(40,82,599,398);
	text_box2(41,83,598,397);
	setfillstyle(1,1);bar(42,84,597,396);
	text_box2(96,107,543,372);
	text_box2(97,108,542,371);
	text_box1(98,109,541,370);
	text_box1(99,110,540,369);
	setfillstyle(1,9);bar(100,111,539,368);
	settextjustify(1,1);settextstyle(10,0,4);
	setcolor(7);outtextxy(300,20,"Abdullah@AntiVirus");
	settextstyle(2,0,6);
	// outtextxy(550,22,"Demo");
	outtextxy(550,42,"2003");
	outtextxy(325,430,"Specially Made For Removing HTML.Redlof.A Virus");
	outtextxy(325,465,"Programming With C: The Best Language Ever");
	settextstyle(2,0,4);
	outtextxy(325,450,"Cheers to Recursion");
}

void check_box(int *choice_int,int x1,int y1,int x2,int y2,int col,int sel_col) {
	if (mouse_click(x1,y1,x2,y2)==1) {
		if (*choice_int==0) *choice_int=1;
		else *choice_int=0;
		hidemouseptr();
		setfillstyle(1,col);bar(x1+3,y1+3,x1+6,y1+6);
		setfillstyle(1,sel_col);
		if (*choice_int) {
			bar(x1+3,y1+3,x1+6,y1+6);
		}
		showmouseptr();
	}
}

void text_box1(int x1,int y1,int x2,int y2)//--------------//Text_box No :- 1;
{
	hidemouseptr();
	setcolor(8); line(x1,y1,x2,y1); line(x1,y1,x1,y2);
	setcolor(7); line(x1,y2,x2,y2); line(x2,y1,x2,y2);
	showmouseptr();
}

void text_box2(int x1,int y1,int x2,int y2)//--------------//Text_box No :- 2;
{
	hidemouseptr();
	setcolor(7); line(x1,y1,x2,y1); line(x1,y1,x1,y2);
	setcolor(8); line(x1+1,y2,x2,y2); line(x2,y1,x2,y2);
	showmouseptr();
}
void text_boxc(int x1,int y1,int x2,int y2,int c1,int c2)////Text_box Common;
{
	hidemouseptr();
	setcolor(c1); line(x1,y1,x2,y1); line(x1,y1,x1,y2);
	setcolor(c2); line(x1,y2,x2,y2); line(x2,y1,x2,y2);
	showmouseptr();
}
void text_box(char msg[],int x1,int y1,int x2,int y2,int c1,int c2,int col)////Text_box Common;
{
	hidemouseptr();
	settextjustify(0,1);
	setcolor(col); outtextxy(x1+12,y1,msg);
	setcolor(c1); line(x1,y1,x1+12-textheight(msg)/2,y1); line(x1+10+textwidth(msg)+textheight(msg)/2,y1,x2,y1);
	line(x1,y1,x1,y2);
	line(x1,y2,x2,y2); line(x2,y1,x2,y2);
	setcolor(c2);
	line(x1+1,y1+1,x1+12-textheight(msg)/2,y1+1); line(x1+10+textwidth(msg)+textheight(msg)/2,y1+1,x2-1,y1+1);
	line(x1+1,y1+1,x1+1,y2-1);
	line(x1+1,y2+1,x2+1,y2+1); line(x2+1,y1+1,x2+1,y2);
	showmouseptr();
}

#pragma warn -par

void far handler(unsigned deverr, unsigned errval, unsigned far *devhdr)
{
	if (deverr & 0x8000) _hardretn(5);   // 5 = DOS "access denied" error
	_hardresume(_HARDERR_FAIL);
}

#pragma warn +par
/**/	              //        Basic Common Functions                         //
//////////////////////////////////////////////////////////////////////////////
