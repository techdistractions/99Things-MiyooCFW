#include <stdio.h>
#include <stdlib.h>
#include "adpcm.h"
int main(int argc,char **argv){if(argc!=3)return 1;FILE *in=fopen(argv[1],"rb"),*out=fopen(argv[2],"wb");if(!in||!out)return 2; signed char x[256];size_t n;int idx=0;while((n=fread(x,1,256,in))){unsigned char q[132]={0};int p=x[0]*256;q[0]=p&255;q[1]=(p>>8)&255;q[2]=idx;for(unsigned i=1;i<256;i++){int target=x[i<n?i:n-1]*256;int delta=target-p,s=ima_steps[idx],code=0;if(delta<0){code=8;delta=-delta;}if(delta>=s){code|=4;delta-=s;}if(delta>=s/2){code|=2;delta-=s/2;}if(delta>=s/4)code|=1;ima_step(&p,&idx,code);unsigned k=i-1;q[4+(k>>1)]|=code<<((k&1)*4);}if(fwrite(q,1,132,out)!=132)return 3;}return fclose(out)!=0;}
