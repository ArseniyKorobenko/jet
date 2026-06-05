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
// #define ar a[r]
// #define ai a[i]
// #define aj a[j]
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
// TODO: rename masks to 'b'
// types: i=int u=unsigned c=char e=float k/b=mask
typedef int I AVX;
typedef unsigned long long u64; typedef unsigned u;
typedef unsigned short u16; typedef unsigned char u8,*S; typedef char C AVX;
typedef float e,E AVX; typedef u64 A;
//Attt't000'0000'0000'oooo'oooo'oooo'0000'iiii'iiii'iiii'iiii'iiii'iiii'iiii'iiii
//3210'9876'5432'1098'7654'3210'9876'5432'1098'7654'3210'9876'5432'1098'7654'3210

// A -> (Obj) 1 4*t 9*_ 12*o 4*_ 32*n [OR] (Val) 0 4*t 27*_ x*32
// M.a[ox] -> 59*p 5*(rc-1) - objects // TODO: free list?
// M.y -> free lists
#define ix (int)(u64)x // value
#define nx ix // count
#define tx (x>>59&15) // type
#define ox (x>>36&0xeff) // index into M.a
#define ax (!(x>>63)) // atom?
#define px ((void*)(M.a[ox]&~63ull)) // pointer
#define rx (M.a[ox]&63) // refcount-1
#define iy x(y,ix)
#define ny x(y,nx)
#define ty x(y,tx)
#define py x(y,px)
#define ay x(y,ax)
#define pr x(r,px)
// when x is I* and not A:
#define xi x[i]
#define xe (E)xi
#define ex aei(ix)
#define xc ((char*)x)[i]
#define cx (char)ix

#define yi y[i]
#define ye (E)yi
#define y16 ((u16*)y)[i]
#define y64 ((u64*)y)[i]
#define yc ((C*)y)[i]
#define ey x(y,ex)

#define x(a,_) ({typeof(a)x=a;_;})
#define r(a,_) ({typeof(a)r=a;_;r;})
#define z(a,_) ({typeof(a)z=a;_;})
#define $$(a,_) ({typeof(a)$=a;_;})
#define i(n,_) ({u i=0,$i=n;while(i<$i){_;i++;}i-$i;})
#define j(b,n,_) ({u j=b,$j=n;while(j<$j){_;j++;}j-$j;})
// sizes 64b .. 1gb (1<<6 .. 1<<30) - first few y's unused
struct{u64 n,usage,y[30],a[1<<12];}M; // y = ptr|rc (ptr%32==0)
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
A setn(A x,u n){R x&~b(32)|n;}
u64 rng(void){static u64 r=12346;r^=r<<13;r^=r>>7;r^=r<<17;R r;}

void init_mem(){M.y[29]=bitceil((u64)malloc((1ull<<30)+64),6);*(u64*)M.y[29]=0;} // on startup
void rbkt(u i,u64 s){M.usage-=1ull<<i;*(u64*)s=M.yi;M.yi=s;} // free bucket
u64 bkt(u i){AS(i<30)R M.yi?r(M.yi,M.usage+=1ull<<i;M.yi=*(u64*)r):r(bkt(i+1),rbkt(i,r+(1ull<<i)));}
u ibkt(u t,u64 n){R amax(6,(int)bitlog(bz[t]*n)-3);} // index starts at 64 bytes
A ma(u64 t,u64 n){AS(n)AS(t<b(4))u64 o=p(M,bkt(ibkt(t,n)));R 1ull<<63|t<<59|o<<36|n;} // malloc
A ac(A x){M.a[ox]++;AS(rx&&rx<63);R x;} // rc++
A de(A x){AS(rx<63)$(!rx,rbkt(ibkt(tx,nx),(u64)px));M.a[ox]--;R x;} // rc-- // TODO obj
void show_buckets(){D(M.usage);i(30,u c=0;u64 p=M.yi;W(p){p=*(u64*)p;c++;}printf("[%d]=%d\n",1ull<<i,c));}

// v.c
I*x,*y,*r; // not an A!
u n,m;
// result type comes first
Z_ e aei(int x){R *(e*)&x;}
Z_ int aie(e x){R *(int*)&x;}
Z_ A tcast(u64 t,u64 x){AS(t!=Au1)AS(t<b(4))R x&b(bz[t])|t<<59;}
Z_ A ti(int x){R tcast(Ai32,x);}
Z_ A te(e x){R tcast(Af32,aie(x));}
Z I I0={0},I1={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
Z C C1={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63};
// #define USE_AVX512
#ifdef USE_AVX512
u64 vkc(C x){R __builtin_ia32_cvtb2mask512(x);} // chars->k(mask register)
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
typedef struct Tac{ u op,x,y,rc; };
struct{Tac a[1024];int n}qi;
typedef enum{
  Kint=1,
  Kid,
  Kop,
  Ksym,
}
typedef struct Tok{ Kind k;int b,n,x; } // kind, begin, length, extra
// op,arity

#if 0
program = (stmt? ;)* stmt?
stmt = expr // TODO: | target "<<" expr
expr = atom | expr op1 | expr op2 atom | expr ">>" target
atom = ident | literal | call | array | block | fn
// could have stmts only at function scope..
call = atom "[" (stmt? ;)* stmt? "]"
array = "(" (stmt ;)+ stmt? ")"
block = "(" stmt ")"
fn = "{" ( (target ;)* target? "->" )? (stmt? ;)* stmt? "}"
target = ident // TODO
literal = 
ident = 
op1 =
op2 =
#endif

int main(void){init_mem();
  u8 s[]="a+5>a+6+((2+(a>a+1>a)>a)+a)+a";
  int n=sizeof(s)-1;
}
Val atom(){
  $(k==Kid,
    R get_var(t))
  $(k==Kint,
    R constant(t))
  $(k=='(',
    R r(cmp();k++;AS(k==')')))
  NI;
}
Val cmp(){
  Val x=val();
  W(1){
    Val op=val();
    Kind k=kind(op);
    $(k=='>',
      Target y=target();
      set_var(y,x))
    $(k==Kf2,
      y=val();
      x=p(qi,op,x,y))
    $(k==Kf1,
      x=p(qi,op,x,0))
    NI;
  }
}
// vi: ts=2
