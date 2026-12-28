typedef long H; typedef unsigned short W; typedef struct{int x,y,r,b;} R;
extern H (*GetModuleHandleW)(),(*ExitProcess)(),(*GetTickCount)(),(*RegisterClassW)(),(*CreateWindowExW)(),(*DefWindowProcW)(),(*ShowWindow)(),(*GetMessageW)(),(*TranslateMessage)(),(*DispatchMessageW)(),(*LoadIconW)(),(*LoadCursorW)(),(*PostQuitMessage)(),(*BeginPaint)(),(*EndPaint)(),(*GetClientRect)(),(*DrawTextW)(),(*FillRect)(),(*InvalidateRect)(),(*SetTimer)(),(*KillTimer)(),(*GetWindowRect)(),(*SetWindowPos)(),(*SetProcessDPIAware)(),(*MessageBoxW)(),(*GetSystemMetrics)(),(*CreateFontW)(),(*SelectObject)(),(*DeleteObject)(),(*CreateSolidBrush)(),(*SetBkMode)(),(*SetTextColor)(),(*StretchDIBits)(),(*CreateCompatibleDC)(),(*CreateCompatibleBitmap)(),(*BitBlt)(),(*DeleteDC)(),(*PlaySoundW)();
extern int (*sprintf)(char*,char*,...);extern double (*atof)(char*);
extern unsigned char frames[],audio[],digits[],auraSound[],auraFrames[],demonFrames[],demonSound[],popSound[],popFrames[],voxFrames[],voxSound[];int aura;
H win,d;int w,h,hot=-1,playing,frame,op,fresh,err,has;unsigned startTime;int placement[11];
extern H (*MonitorFromWindow)(),(*GetMonitorInfoW)(),(*SetWindowLongW)(),(*GetWindowPlacement)(),(*SetWindowPlacement)(),(*SetCursor)();
double a,mem;char s[64]="0";W expr[80],hist[80];
W labels[][6]={L"%",L"CE",L"C",L"⌫",L"¹/x",L"x²",L"²√x",L"÷",L"7",L"8",L"9",L"×",L"4",L"5",L"6",L"−",L"1",L"2",L"3",L"+",L"⁺/₋",L"0",L",",L"=",L"MC",L"MR",L"M+",L"M−",L"MS",L"M⌄"};
char keys[]="%ecbrqv/789*456-123+p0.=xyzumt";
int pixels[800*1408],bi[]={40,768,-540,1+(32<<16),0,0,0,0,0,0};
void box(R r,int c){H b=CreateSolidBrush(c);FillRect(d,&r,b);DeleteObject(b);}
void text(R r,W*t,int size,int weight,int align,int color){
 H f=CreateFontW(-size,0,0,0,weight,0,0,0,1,0,0,5,0,L"Segoe UI"),o=SelectObject(d,f);
 SetTextColor(d,color);DrawTextW(d,t,-1,&r,36|align);SelectObject(d,o);DeleteObject(f);}
R cell(int i){int n=i<24?4:6,j=i%n,y=i<24?174+(h-174)*(i/4)/6:142;
 return (R){2+j*(w-2)/n,y,(j+1)*(w-2)/n,i<24?172+(h-174)*(i/4+1)/6:172};}
int wide(W*t,char*x){int i=0;while(x[i]){t[i]=x[i]=='.'?',':x[i];i++;}t[i]=0;return i;}
void draw(){
 if(playing){
 box((R){0,0,w,h},0);
 int Wd=bi[1],Ht=-bi[2];int x=w,y=w*9/16;if(y>h)y=h,x=h*16/9;
 StretchDIBits(d,(w-x)/2,(h-y)/2,x,y,0,0,Wd,Ht,pixels,bi,0,0xcc0020);return;}
 box((R){0,0,w,h},0xe6e6e6);
 text((R){0,0,46,44},L"☰",19,400,1,0);
 text((R){49,0,210,44},L"Обычный",21,600,0,0);
 text((R){w-46,0,w,44},L"◴",23,400,1,0);
 text((R){8,42,w-13,70},expr,15,400,2,0x666666);
 W tmp[70];int n=wide(tmp,s),size=(w-26)*17/(10*n);
 text((R){6,69,w-12,138},err?L"Ошибка":tmp,err?32:size>46?46:size,600,2,0);
 for(int i=0;i<30;i++){R r=cell(i);int num=keys[i]>='0'&&keys[i]<='9';
 if(i==hot||i<24)box(r,i==hot?0xcecece:i==23?0xe3b78a:num||i==20||i==22?0xfafafa:0xf1f1f1);
 text(r,labels[i],i>=24?13:num?24:i%4==3&&i>=7?25:17,num||i>=24?600:400,1,!has&&(i==24||i==25||i==29)?0x999999:0);}
}
enum { CLASSIC, RGB, NEON };
int mode=RGB;
static unsigned char mask[2][800];
static int clamp(int x){return x<0?0:x>255?255:x;}
void prepare(void){
 for(int i=0;i<800;i++){
  int sum=0,x=i%8,y=i%80/8;
  for(int a=-2;a<=2;a++)for(int b=-2;b<=2;b++)
   if(x+a>=0&&x+a<8&&y+b>=0&&y+b<10)
    sum+=digits[i+a+8*b]*(3-(a<0?-a:a))*(3-(b<0?-b:b));
  mask[0][i]=clamp(digits[i]*2);
  mask[1][i]=clamp(digits[i]*2+sum/86);
 }
}
static void tile(int *p,int pitch,int number,int r,int g,int b){
 unsigned char *m=mask[mode==NEON]+80*number;
 unsigned rb=(clamp(r)<<16)|clamp(b),green=clamp(g);
 for(int y=0;y<10;y++,p+=pitch)for(int x=0;x<8;x++){
  unsigned v=*m++; v+=v>>7;
  p[x]=((rb*v>>8)&0xff00ff)|((green*v)&0xff00);
 }
}
void update(int f){
 frame=f;
 bi[1]=aura?1408:768;bi[2]=aura?-800:-540;
 if(aura){
  unsigned char *src=(aura==4?voxFrames:aura==3?popFrames:aura==2?demonFrames:auraFrames)+f*21120;
  for(int y=0;y<80;y++)for(int x=0;x<176;x++){
   int j=(y/2)*88+x/2;
   int u=src[14080+j]-128,v=src[17600+j]-128;
   int l=clamp(((src[y*176+x]-16)*298+128)>>8);
   int gain=mode==CLASSIC?0:mode==RGB?256:375;
   l=mode==NEON?l*5/4:l*9/8;
   tile(pixels+y*14080+x*8,1408,(x*7+y*3+f/8)%10,
     l+((409*v*gain)>>16),l-(((100*u+208*v)*gain)>>16),l+((516*u*gain)>>16));
  }
 }else for(int i=0;i<5184;i++){
  int l=frames[f*5184+i];l=l<5?0:l>42?255:l*6;
  tile(pixels+(i/96)*7680+i%96*8,768,(i%96*7+i/96*3)%10,l,l,l);
 }
 InvalidateRect(win,0,0);
}
void stop(){KillTimer(win,1);PlaySoundW(0,0,0);playing=0;SetWindowLongW(win,-16,0x10cf0000);SetWindowPos(win,-2L,0,0,0,0,0x23);SetWindowPlacement(win,placement);SetCursor(LoadCursorW(0,32512));InvalidateRect(win,0,0);}
void show(double x){if(!__builtin_isfinite(x)){err=1;return;}sprintf(s,"%.15g",x);fresh=1;}
void press(int k){
 int n=0;while(s[n])n++;
 if(err||k=='c'){err=op=fresh=expr[0]=0;s[0]='0';s[1]=0;return;}
 if((k>='0'&&k<='9')||k=='.'){
 if(fresh){n=1;s[0]='0';s[1]=0;fresh=0;if(!op)expr[0]=0;}
 if(k=='.'){for(int j=0;j<n;j++)if(s[j]=='.')return;}else if(n==1&&*s=='0')n=0;
 if(n<16)s[n++]=k,s[n]=0;
 if((n==11&&atof(s)==88005553535.0)||(n==4&&atof(s)==4024)||(n==3&&atof(s)==666)||(n==4&&atof(s)==7474)||(n==3&&atof(s)==889)){aura=atof(s)==889?4:atof(s)==7474?3:n==3?2:n==4;
 struct {int size;R screen,work;int flags;} mi={40,{0,0,GetSystemMetrics(0),GetSystemMetrics(1)}};
 GetMonitorInfoW(MonitorFromWindow(win,2),&mi);
 placement[0]=44;GetWindowPlacement(win,placement);
 playing=1;
 if(placement[2]==3)ShowWindow(win,9);
 SetWindowLongW(win,-16,0x90000000u);
 R r=mi.screen;
 SetWindowPos(win,-1L,r.x,r.y,r.r-r.x,r.b-r.y,0x60);
 SetCursor(0);
 op=expr[0]=0;show(0);update(0);PlaySoundW(aura==4?voxSound:aura==3?popSound:aura==2?demonSound:aura?auraSound:audio,0,7);startTime=GetTickCount();SetTimer(win,1,12,0);}
 return;}
 double b=atof(s);
 switch(k){
 case 'b':if(!fresh){if(n<=1||(n==2&&*s=='-'))show(0);else s[n-1]=0;}break;
 case 'e':show(0);break;
 case 'p':show(-b);break;
 case 'v':asm("sqrtsd %1,%0":"=x"(b):"x"(b));show(b);break;
 case 'r':show(1/b);break;
 case 'q':show(b*b);break;
 case '%':show((op=='+'||op=='-'?a:1)*b/100);break;
 case 'x':mem=has=0;break;
 case 't':case 'y':if(has)show(mem);break;
 case 'z':case 'u':case 'm':mem=k=='m'?b:mem+(k=='z'?b:-b);has=1;fresh=1;break;
 default:
 if(op&&(!fresh||k=='='||b!=a)){
 int j=0;while(expr[j])j++;j+=wide(expr+j,s);expr[j++]=' ';expr[j++]='=';expr[j]=0;
 b=op=='+'?a+b:op=='-'?a-b:op=='*'?a*b:a/b;show(b);
 expr[j++]=' ';wide(expr+j,s);for(int i=0;i<80;i++)hist[i]=expr[i];}
 if(k=='='){op=0;fresh=1;return;}
 a=b;op=k;fresh=1;int j=wide(expr,s);expr[j++]=' ';expr[j++]=k=='*'?215:k=='/'?247:k;expr[j++]=' ';expr[j]=0;
 }}
H proc(H hwnd,unsigned m,H k,H l){
 if(m==2){PlaySoundW(0,0,0);PostQuitMessage(0);return 0;}
 if(m==28&&playing){SetWindowPos(hwnd,k?-1L:-2L,0,0,0,0,19);return 0;}
 if(m==32&&playing){SetCursor(0);return 1;}
 if(m==36&&!playing){((int*)l)[6]=330;((int*)l)[7]=490;return 0;}
 if(m==15){H ps[16],dc=BeginPaint(hwnd,ps);R r;GetClientRect(hwnd,&r);w=r.r;h=r.b;
 if(w&&h){d=CreateCompatibleDC(dc);H bm=CreateCompatibleBitmap(dc,w,h),o=SelectObject(d,bm);SetBkMode(d,1);draw();BitBlt(dc,0,0,w,h,d,0,0,0xcc0020);SelectObject(d,o);DeleteObject(bm);DeleteDC(d);}EndPaint(hwnd,ps);return 0;}
 if(playing){
 if(m==256&&k==67){if(!(l&(1L<<30))){mode=(mode+1)%3;update(frame);}return 0;}
 if(m==275){unsigned elapsed=(unsigned)GetTickCount()-startTime,f=elapsed*(aura==3?30:aura?24:15)/1000;unsigned limit=aura==4?5733:aura==3?5445:aura==2?5508:3324;if(aura&&f>=limit)f=limit-1;if(elapsed>=(aura==4?238911:aura==3?181534:aura==2?229551:aura?138577:219067))stop();else if(f!=frame)update(f);return 0;}
 if(m==258&&k==27){stop();return 0;}}
 else if(m==512||m==513){
 int x=l&65535,y=l>>16,i=-1;
 for(int j=0;j<30;j++){R r=cell(j);if(x>=r.x&&x<r.r&&y>=r.y&&y<r.b)i=j;}
 if(m==513){if(i>=0)press(keys[i]);else if(y<44&&x>w-46)MessageBoxW(hwnd,*hist?hist:L"Записей пока нет",L"Последнее вычисление",0);
 else if(y<44&&x<46)MessageBoxW(hwnd,L"Обычный режим\nEnter — результат\nEsc — очистить\nBackspace — удалить цифру",L"Калькулятор",0);}
 if(hot!=i||m==513)InvalidateRect(hwnd,0,0);hot=i;return 0;}
 else if(m==258){if(k==27)k='c';if(k==8)k='b';if(k==13)k='=';if(k==',')k='.';
 for(int i=0;i<30;i++)if(k==keys[i])press(k);InvalidateRect(hwnd,0,0);return 0;}
 return DefWindowProcW(hwnd,m,k,l);}
void start(){prepare();
 SetProcessDPIAware();H inst=GetModuleHandleW(0),msg[10];W*name=L"DigitCalc";
 H wc[]={3,(H)proc,0,inst,LoadIconW(inst,1),LoadCursorW(0,32512),0,0,(H)name};
 RegisterClassW(wc);win=CreateWindowExW(0,name,L"Калькулятор",0xcf0000,0x80000000,0,352,550,0,0,inst,0);
 if(win){ShowWindow(win,5);while((int)GetMessageW(msg,0,0,0)>0){TranslateMessage(msg);DispatchMessageW(msg);}}ExitProcess(0);}
