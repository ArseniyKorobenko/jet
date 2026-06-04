#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <immintrin.h>
enum {_=-1u/2, ZZ=1000, NOT_IMPLEMENTED=0}; // _ = +inf. -_ = -inf. ~_ = na = signbit.
#define pf printf
#define D(a...) printf("%s=%lld\n",#a,(long long)(a));
#define R return
#define S(a...) #a
#define AS(a,_...) {$(a){fprintf(stderr,"%s:%d: %s(): Assertion failed: %s ",\
  __FILE__,__LINE__,__func__,#a);_;pf("\n");*(volatile int*)0=0;}}
#define L(q) q.a[q.n-1] // last
#define p(q,b...) ({q.a[q.n]=(struct{typeof(*q.a)v;}){b}.v;q.n++;}) // push
#define B break;
#define W(a...) while(({a;}))
#define arrlen(a) (sizeof((a))/sizeof(*(a)))
#define Z static
#define ar a[r]
#define ai a[i]
#define aj a[j]
#define in(s,c) j(0,(int)sizeof(s)-1, $(s[j]==c,B))
#define NI {AS(NOT_IMPLEMENTED);R 0;}
#define Z_ static inline
#define $(a,b...) if((a)){b;}else
#define $3(z,a,b,c            ) $$(z,!$?a:1==$?b:c)
#define $4(z,a,b,c,d          ) $$(z,!$?a:1==$?b:2==$?c:d)
#define $5(z,a,b,c,d,e        ) $$(z,!$?a:1==$?b:2==$?c:3==$?d:e)
#define $6(z,a,b,c,d,e,f      ) $$(z,!$?a:1==$?b:2==$?c:3==$?d:4==$?e:f)
#define $7(z,a,b,c,d,e,f,g    ) $$(z,!$?a:1==$?b:2==$?c:3==$?d:4==$?e:5==$?f:g)
#define $8(z,a,b,c,d,e,f,g,h  ) $$(z,!$?a:1==$?b:2==$?c:3==$?d:4==$?e:5==$?f:6==$?g:h)
#define $9(z,a,b,c,d,e,f,g,h,i) $$(z,!$?a:1==$?b:2==$?c:3==$?d:4==$?e:5==$?f:6==$?g:7==$?h:i)

#define AVS(n) __attribute((vector_size(n),aligned(1)))
#define AVX AVS(64)
typedef int I AVX;
typedef unsigned long long u64; typedef unsigned u;
typedef unsigned short u16; typedef unsigned char u8,*S; typedef char C AVX;
typedef float e,E AVX; typedef u64 A;
//Attt't000'0000'0000'oooo'oooo'oooo'0000'iiii'iiii'iiii'iiii'iiii'iiii'iiii'iiii
//3210'9876'5432'1098'7654'3210'9876'5432'1098'7654'3210'9876'5432'1098'7654'3210

// A -> (Obj) 1 4*t 9*_ 12*o 4*_ 32*n OR (Val) 0 4*t 27*_ x*32
// M.a[o] -> 59*p 5*(rc-1) - all objects
// M.y -> free lists
#define xi x[i]
#define ix (int)(u64)x
#define tx (x>>59&15)
#define ax (!(x>>63))
#define ox (x>>36&0xeff) // index into M.a
#define px ((void*)(M.a[ox]&~63ull))
#define rx (M.a[ox]&63) // refcount-1
#define nx ix
#define xe (E)xi
#define ex aei(ix)
#define xc ((char*)x)[i]
#define cx (char)ix

#define x(a,_) ({typeof(a)x=a;_;})
#define r(a,_) ({typeof(a)r=a;_;r;})
#define z(a,_) ({typeof(a)z=a;_;})
#define $$(a,_) ({typeof(a)$=a;_;})
#define yi y[i]
#define ye (E)yi
#define y16 ((u16*)y)[i]
#define y64 ((u64*)y)[i]
#define yc ((C*)y)[i]
#define ey x(y,ex)
#define iy x(y,ix)
#define py x(y,px)
#define ay x(y,ax)
#define ny x(y,nx)
#define ty x(y,tx)
#define pr x(r,px)
#define i(n,_) ({u i=0,$i=n;while(i<$i){_;i++;}i-$i;})
#define j(b,n,_) ({u j=b,$j=n;while(j<$j){_;j++;}j-$j;})
// sizes 64b .. 1gb (1<<6 .. 1<<30) - first few y's unused
struct{u64 y[30];u64 usage,a[1<<12];u n;}M; // y = ptr|rc (ptr%32==0)
enum{Au1,Ach,Ai32,Af32};
u64 bz[]={[Au1]=1,8,32,32}; // bitsize
u64 b(u x){R (1ull<<x)-1;} // x bits set
u64 bitceil(u64 x, u y){R (x+b(y))&~b(y);} // round up to 2**y
u bitlog(u64 x){R x?64-__builtin_clzll(x-1):0;} // min r: x <= 2**r 
#define sel(m,a,b) $$(m,$&(a)|~$&(b))
#define vmin(x,y) sel(x<y,x,y)
#define vmax(x,y) sel(x>y,x,y)
#define vmod(x,y) z(x%y,sel(z<0,z+y,z))
#define amin(x,y) (x<y?x:y)
#define amax(x,y) (x>y?x:y)

void meminit(){M.y[29]=bitceil((u64)malloc((1ull<<30)+64),6);*(u64*)M.y[29]=0;}
void rbkt(u i,u64 s){M.usage-=1ull<<i;*(u64*)s=M.yi;M.yi=s;}
u64 bkt(u i){AS(i<30)R M.yi?r(M.yi,M.usage+=1ull<<i;M.yi=*(u64*)r)
  :r(bkt(i+1),rbkt(i,r+(1ull<<i)));}
u ibkt(u t,u64 n){R amax(6,(int)bitlog(bz[t]*n)-3);} // start at 64 bytes
A ma(u64 t,u64 n){AS(n)AS(t<b(4))u64 o=p(M,bkt(ibkt(t,n)));R 1ull<<63|t<<59|o<<36|n;}
A ac(A x){M.a[ox]++;AS(rx&&rx<63);R x;}
A de(A x){AS(rx<63)$(!rx,rbkt(ibkt(tx,nx),(u64)px));M.a[ox]--;R x;} // TODO obj

// v.c
I*x,*y,*r; // NOT an A!
u n,m;
Z_ e aei(int x){R *(e*)&x;}
Z_ int aie(e x){R *(int*)&x;}
Z_ A tcast(u64 t,u64 x){AS(t!=Au1)AS(t<b(4))R x&b(bz[t])|t<<59;}
Z_ A ti(int x){R tcast(Ai32,x);}
Z_ A te(e x){R tcast(Af32,aie(x));}
// [line atom vec] r from x
Z I I0={0},I1={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
Z C C1={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63};
// #define USE_AVX512
#ifdef USE_AVX512
u64 vkc(C x){R __builtin_ia32_cvtb2mask512(x);} // c->k
C vck(u64 x){R __builtin_ia32_cvtmask2b512(x);}
u16 vki(I x){R __builtin_ia32_cvtd2mask512(x);}
I vik(u16 x){R __builtin_ia32_cvtmask2d512(x);}
#else
#define AVX2 AVS(32)
typedef int I_2 AVX2;typedef char C_2 AVX2;typedef float E_2 AVX2;
C_2 vck_2(u x){
  I_2 vmask={x,x,x,x,x,x,x,x};
  C_2 shuffle={0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,3,3,3,3,3,3,3,3};
  C_2 shuffled=_mm256_shuffle_epi8(vmask, shuffle);
  C_2 bit_select={1,2,4,8,16,32,64,-128,1,2,4,8,16,32,64,-128,1,2,4,8,16,32,64,-128,1,2,4,8,16,32,64,-128};
  R (shuffled&bit_select)==bit_select;
}
u64 vkc(C x){C_2*y=(C_2*)&x;u lo=_mm256_movemask_epi8(*y),hi=_mm256_movemask_epi8(y[1]);R(u64)hi<<32|lo;}
C vck(u64 x){C_2 r[2]={vck_2(x),vck_2(x>>32)};R*(C*)&r;}

I_2 vik_2(u8 x){
  I_2 vmask={x,x,x,x,x,x,x,x};
  I_2 bit_select={1,2,4,8,16,32,64,-128};
  R (vmask&bit_select)==bit_select;
}
u16 vki(I x){I_2*y=(I_2*)&x;u lo=_mm256_movemask_ps(*y),hi=_mm256_movemask_ps(y[1]);R hi<<8|lo;}
I vik(u16 x){I_2 r[2]={vik_2(x),vik_2(x>>8)};R*(C*)&r;}
#endif // USE_AVX512
// #define ltx(t,x) __builtin_convertvector(t,x)
// #define lpow(x,y) __builtin_elementwise_pow(x,y)
// bit*bit=i32
// any*float=float
// char*char=i32
// char*int=char
// int*Int=Int
u coerce_math(u x,u y){u t=amax(x,y);R t==Af32?t:t==Au1?Ai32:x==Ach&&y==Ach?Ai32:x==Ach||y==Ach?Ach:t;}

//======================================================//


int main(void){
  meminit();
  D(M.usage);
  D(M.y[25])
  A a=ma(Ach, 5);
  D(M.usage);
  D(x(a,rx))
  ac(a);
  D(x(a,rx))
  D(M.usage);
  de(a);
  D(x(a,rx))
  D(M.usage);
  A b=ma(Ach,1025);
  D(M.usage);
  de(a);
  D(x(a,rx))
  D(x(a,rx))
  D(M.usage);
}
// vi:ts=2
