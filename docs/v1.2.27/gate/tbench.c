#define MINIZ_NO_STDIO
#define MINIZ_NO_ARCHIVE_APIS
#define MINIZ_NO_TIME
#define MINIZ_NO_ZLIB_APIS
#include "miniz/miniz.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static unsigned char *rd(const char *p, long *n){FILE*f=fopen(p,"rb");fseek(f,0,2);*n=ftell(f);fseek(f,0,0);unsigned char*b=malloc(*n);fread(b,1,*n,f);fclose(f);return b;}
static int rdo(const char *p, unsigned *o){FILE*f=fopen(p,"r");int n=0;while(fscanf(f,"%u",&o[n])==1)n++;fclose(f);return n;}
static unsigned char out[16384]; static tinfl_decompressor d;
static size_t one(const unsigned char *s, size_t n){ tinfl_init(&d); size_t in=n, o=sizeof out; tinfl_status st=tinfl_decompress(&d,s,&in,out,out,&o,TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF); return st==TINFL_STATUS_DONE?o:0; }
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e6+t.tv_nsec/1e3;}
static void set(const char *nm, const unsigned char *z, unsigned *o, int c0, int c1, int reps){
  size_t raw=0; for(int c=c0;c<c1;c++) raw+=one(z+o[c],o[c+1]-o[c]);
  double a=now(); for(int r=0;r<reps;r++) for(int c=c0;c<c1;c++) one(z+o[c],o[c+1]-o[c]); double us=(now()-a)/reps;
  printf("%-34s chunks %2d raw %6zu B  host tinfl %8.1f us  (%.0f MB/s)\n",nm,c1-c0,raw,us,raw/us);
}
int main(){ long n; unsigned char *gz=rd("glz.bin",&n); unsigned go[64]; rdo("glzoff.txt",go);
  unsigned char *cz=rd("cbz.bin",&n); unsigned co[32]; rdo("cboff.txt",co);
  set("GLOSS full paint: BASE c0-2",gz,go,0,3,2000);
  set("GLOSS full paint: P0 c4-9",gz,go,4,10,2000);
  set("DESC page layer P2 (c12)",gz,go,12,13,5000);
  set("one 8 KB-class BASE chunk (c1)",gz,go,1,2,5000);
  set("REF shipped: CONTROLbot 20 strips",cz,co,0,20,1000);
  return 0; }
