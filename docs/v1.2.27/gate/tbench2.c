#define MINIZ_NO_STDIO
#define MINIZ_NO_ARCHIVE_APIS
#define MINIZ_NO_TIME
#define MINIZ_NO_ZLIB_APIS
#include "miniz/miniz.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static unsigned char out[16384]; static tinfl_decompressor d;
static size_t one(const unsigned char *s, size_t n){ tinfl_init(&d); size_t in=n, o=sizeof out; tinfl_status st=tinfl_decompress(&d,s,&in,out,out,&o,TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF); return st==TINFL_STATUS_DONE?o:0; }
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e6+t.tv_nsec/1e3;}
int main(){ FILE*f=fopen("skz.bin","rb");fseek(f,0,2);long n=ftell(f);fseek(f,0,0);unsigned char*z=malloc(n);fread(z,1,n,f);fclose(f);
 unsigned o[256];int no=0;f=fopen("skzoff.txt","r");while(fscanf(f,"%u",&o[no])==1)no++;fclose(f);
 f=fopen("skgroups.txt","r"); char nm[64]; int c0,c1,raw;
 while(fscanf(f,"%63s %d %d %d",nm,&c0,&c1,&raw)==4){ size_t r=0; for(int c=c0;c<c1;c++) r+=one(z+o[c],o[c+1]-o[c]);
  double a=now(); for(int k=0;k<1000;k++) for(int c=c0;c<c1;c++) one(z+o[c],o[c+1]-o[c]); double us=(now()-a)/1000;
  printf("%-20s raw %6d (ok %zu) chunks %d z %6u host tinfl %7.1f us\n",nm,raw,r,c1-c0,o[c1]-o[c0],us);} return 0;}
