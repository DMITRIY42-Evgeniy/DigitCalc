import re,subprocess
a=dict((k,int(v,16)) for v,k in re.findall(r'(0x[0-9a-f]+) +(\w+)$',open('map').read(),re.M))
f=open('test.c','w')
for k in 'press s playing update stop pixels err proc aura bi mode prepare'.split():print('#define A'+k,hex(a[k]),file=f)
print('''#include <sys/mman.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define MS __attribute__((ms_abi))
int t; MS long dummy(){return t;}
MS double num(char*s){return atof(s);}
MS int fmt(char*s,char*f,double x){return sprintf(s,f,x);}
void input(char*s){while(*s)((void MS(*)(int))Apress)(*s++);puts((char*)As);}
int main(){
FILE*f=fopen("Calculator.exe","rb");assert(mmap((void*)0x400000,0x26000000,7,0x100022,-1,0)==(void*)0x400000);
''',file=f)
for size,vma,off in re.findall(r'\d+ +\.\S+ +([0-9a-f]+) +([0-9a-f]+) +\S+ +([0-9a-f]+)',subprocess.check_output(['objdump','-h','Calculator.exe']).decode()):
 if int(off,16):print(f'fseek(f,0x{off},0);fread((void*)0x{vma},1,0x{size},f);',file=f)
for k in subprocess.check_output(['nm','-u','app.o']).decode().split()[1::2]:
 if k not in ('audio','digits','frames','auraFrames','auraSound','demonSound','demonFrames','popSound','popFrames','voxSound','voxFrames'):print(f'*(void**){a[k]}='+dict(atof='num',sprintf='fmt').get(k,'dummy')+';',file=f)
print('''((void MS(*)(void))Aprepare)();input("12+30=");assert(atoi((char*)As)==42);input("c8/0=");assert(*(int*)Aerr);input("c88005553535");assert(*(int*)Aplaying);
((void MS(*)(int))Aupdate)(555);
int n=0;for(int i=0;i<768*540;i++)n+=!!((int*)Apixels)[i];printf("pixels %d\\n",n);assert(n);
((long MS(*)(long,int,long,long))Aproc)(0,258,27,0);assert(!*(int*)Aplaying);input("7*9=");assert(atoi((char*)As)==63);
input("c4024");assert(*(int*)Aplaying&&*(int*)Aaura&&((int*)Abi)[1]==1408);
((void MS(*)(int))Aupdate)(600);fwrite((void*)Apixels,4,1408*800,fopen("preview.raw","wb"));
t=138550;((long MS(*)(long,int,long,long))Aproc)(0,275,1,0);assert(*(int*)Aplaying);
t=138580;((long MS(*)(long,int,long,long))Aproc)(0,275,1,0);assert(!*(int*)Aplaying);
input("66");assert(!*(int*)Aplaying);input("6");assert(*(int*)Aplaying&&*(int*)Aaura==2);
fwrite((void*)Apixels,4,1408*800,fopen("first.raw","wb"));
t+=229530;((long MS(*)(long,int,long,long))Aproc)(0,275,1,0);assert(*(int*)Aplaying);
t+=50;((long MS(*)(long,int,long,long))Aproc)(0,275,1,0);assert(!*(int*)Aplaying);
input("666");((long MS(*)(long,int,long,long))Aproc)(0,258,27,0);assert(!*(int*)Aplaying);
input("747");assert(!*(int*)Aplaying);input("4");assert(*(int*)Aplaying&&*(int*)Aaura==3);
((void MS(*)(int))Aupdate)(900);fwrite((void*)Apixels,4,1408*800,fopen("poptest.raw","wb"));
t+=181520;((long MS(*)(long,int,long,long))Aproc)(0,275,1,0);assert(*(int*)Aplaying);
t+=20;((long MS(*)(long,int,long,long))Aproc)(0,275,1,0);assert(!*(int*)Aplaying);
input("7474");((long MS(*)(long,int,long,long))Aproc)(0,258,27,0);assert(!*(int*)Aplaying);
input("88");assert(!*(int*)Aplaying);input("9");assert(*(int*)Aplaying&&*(int*)Aaura==4);
((void MS(*)(int))Aupdate)(720);fwrite((void*)Apixels,4,1408*800,fopen("voxtest.raw","wb"));
for(int i=0;i<3;i++){
 ((long MS(*)(long,int,long,long))Aproc)(0,256,67,0);assert(*(int*)Amode==(i+2)%3);
 fwrite((void*)Apixels,4,1408*800,fopen(i==0?"neon.bin":i==1?"classic.bin":"rgb.bin","wb"));
}
t+=238900;((long MS(*)(long,int,long,long))Aproc)(0,275,1,0);assert(*(int*)Aplaying);
t+=20;((long MS(*)(long,int,long,long))Aproc)(0,275,1,0);assert(!*(int*)Aplaying);
input("889");((long MS(*)(long,int,long,long))Aproc)(0,258,27,0);assert(!*(int*)Aplaying);
input("88005553535");assert(*(int*)Aplaying&&!*(int*)Aaura&&((int*)Abi)[1]==768);puts("OK");}''',file=f)
