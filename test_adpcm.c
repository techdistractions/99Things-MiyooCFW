#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "adpcm.h"
int main(int argc,char **argv){FILE *f=fopen(argv[1],"rb"),*g=fopen(argv[2],"rb");if(!f||!g)return 1;fseek(g,0,SEEK_END);long len=ftell(g);rewind(g);unsigned char *a=malloc(len);if(fread(a,1,len,g)!=len)return 2;unsigned n=0;double e=0,s=0;int c;while((c=fgetc(f))!=EOF){int x=(signed char)c*256,y=music_sample(a,n);if((n&255)==0&&x!=y)return 3;e+=(double)(x-y)*(x-y);s+=(double)x*x;n++;}if(len!=((n+255)/256)*132)return 4;printf("%s: %u samples, SNR %.1f dB\n",argv[1],n,10*log10(s/e));free(a);return 0;}
