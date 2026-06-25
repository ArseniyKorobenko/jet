#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
//#include <immintrin.h>
// _ = +inf. -_ = -inf. ~_ = na = INT_MIN = signbit.
enum {_=-1u/2, ZZ=1000, NOT_IMPLEMENTED=0};
#define pf printf
#define D(a...) printf("%s=%lld\n",#a,(long long)(a));
#define R return
#define S(a...) #a
// NOTE: when undefining AS keep the side effects.
#define AS(a,_...) {$(a){fprintf(stderr,"%s:%d: %s(): Assertion failed: %s ",\
  __FILE__,__LINE__,__func__,#a);_;pf("\n");*(volatile int*)0=0;}}
#define q(q) (q.a[q.n-1]) // last
#define Vec(T,N) struct{int n;T (a[N]);}
#define p(q,b...) ({AS((u64)q.n<arrlen(q.a))q.a[q.n]=(struct{typeof(*q.a)v;}){b}.v;q.n++;}) // push
#define p(q,b...) ({q.a[q.n]=(struct{typeof(*q.a)v;}){b}.v;q.n++;}) // push
#define pop(q) ({AS(q.n>0);q.a[--q.n];})
#define B break;
#define W(a...) while(({a;}))
#define arrlen(a) (sizeof((a))/sizeof(*(a)))
#define Z static
// #define ar a[r]
#define ai a[i]
#define aj a[j]
#define NI {AS(NOT_IMPLEMENTED);R 0;}
#define TODO(_) NI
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
#define AVX2 AVS(32)
// TODO: rename masks to 'b'
// types: i=int u=unsigned c=char e=float k/b=mask
typedef int I AVX,I_2 AVX2; typedef long long L AVX; typedef char C AVX,C_2 AVX2,C_4 AVS(16);
typedef float e,E AVX,E_2 AVX2;
typedef unsigned long long u64,A; typedef unsigned u;
typedef unsigned short u16; typedef unsigned char u8,*S;
typedef int I_2 AVX2; typedef char C_2 AVX2; typedef float E_2 AVX2;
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
#define nr x(r,nx)
#define xAi ((A*)px)[i]
#define yAi ((A*)py)[i]
#define rAi ((A*)pr)[i]
// when x is I* and not A:
#define xi x[i]
#define xe (E)xi
#define ex aei(ix)
#define xc ((char*)x)[i]
#define cx (char)ix

#define yi y[i]
#define ye (E)yi
#define yc ((C*)y)[i]
#define ey x(y,ex)
#define y16 ((u16*)y)[i]
#define y64 ((u64*)y)[i]
#define ri r[i]

#define x(a,_) ({typeof(a)x=a;_;})
#define y(a,_) ({typeof(a)y=a;_;})
#define r(a,_) ({typeof(a)r=a;_;r;})
#define z(a,_) ({typeof(a)z=a;_;})
#define $$(a,_) ({typeof(a)$=a;_;})
#define i(n,_...) ({int i=0,$i=n;for(;i<$i;i++){_;}i;})
#define i1(n,_...) ({int i=1,$i=n;for(;i<$i;i++){_;}i;})
#define j(b,n,_)  ({int j=b,$j=n;for(;j<$j;j++){_;}j;})
#define j_(b,a,_) ({typeof(b)j=b,$j=a;W(j-->$j){_;}j;})
int in(int n,u8 s[n],u c){R y(i(n,$(s[i]==c,B)),n==y?0:y+1);}
#define in(s,c) in(sizeof(s)-1,s,c)
#define sel(m,a,b) $$(m,$&(a)|~$&(b))
#define vmin(x,y) sel(x<y,x,y)
#define vmax(x,y) sel(x>y,x,y)
#define vmod(x,y) z(x%y,sel(z<0,z+y,z))
#define amin(x,y) (x<y?x:y)
#define amax(x,y) (x>y?x:y)
int updiv(int x,int y){R(x+y-1)/y;}
#define memcpyT(d,s,n) memcpy(d,s,(n)*sizeof(*(s)))
#define compareT(m,a,n,b) compareu8((m)*sizeof(*(a)),(u8*)a,(n)*sizeof(*(b)),(u8*)b)
#define rotateT(p,a,b) rotateu8((u8*)p,(a)*sizeof(*(p)),(b)*sizeof(*(p)))
int compareu8(u m,u8 a[m],u n,u8 b[n]){R m==n&&!memcmp(a,b,m);}
void rotateu8(u8*p,u a,u b){u8 t[1000];AS(a<arrlen(t));
  memcpy(t,p,a);memmove(p,p+a,b);memcpy(p+b,t,a);}
// sizes 64b .. 1gb (1<<6 .. 1<<30) - first few y's unused
struct{u64 n,usage,y[30],a[1<<12];}M; // y = ptr|rc (ptr%32==0)
//   vec any any  any  vec
enum{Au1,Ach,Ai32,Af32,Aob}; // CHECK:Aty
A A0={0};
// Au1[n] = 1&px[i/n]>>i%n
u64 bz[]={[Au1]=1,8,32,32,64}; // bitsize CHECK:Aty
u coerce_math(u x,u y){u t=amax(x,y);AS(t-Aob);R t==Af32?t:t==Au1?Ai32:x==Ach&&y==Ach?Ai32:x==Ach||y==Ach?Ach:t;} // CHECK:Aty
u64 b(u x){R (1ull<<x)-1;} // x bits set
u64 bitceil(u64 x, u y){R (x+b(y))&~b(y);} // round up to 2**y
u bitlog(u64 x){R x?64-__builtin_clzll(x-1):0;} // min r: x <= 2**r 
A setn(A x,u n){R x&~b(32)|n;}
u64 rng(void){static u64 r=12346;r^=r<<13;r^=r>>7;r^=r<<17;R r;}

void init_mem(){M.y[29]=bitceil((u64)malloc((1ull<<30)+64),6);*(u64*)M.y[29]=0;} // on startup
void rbkt(u i,u64 s){M.usage-=1ull<<i;*(u64*)s=M.yi;M.yi=s;} // free bucket
u64 bkt(u i){AS(i<30)R M.yi?r(M.yi,M.usage+=1ull<<i;M.yi=*(u64*)r):r(bkt(i+1),rbkt(i,r+(1ull<<i)));}
u ibkt(u t,u64 n){R amax(6,(int)bitlog(bz[t]*n)-3);} // index starts at 64 bytes
A ma(u64 t,u64 n){AS(n)AS(t<b(4))u64 o=p(M,bkt(ibkt(t,n)));R 1ull<<63|t<<59|o<<36|n;} // malloc
A ac(A x){$(!ax,M.a[ox]++;AS(rx));R x;} // rc++
A de(A x){$(!ax,AS(rx<63)$(!rx,rbkt(ibkt(tx,nx),(u64)px));M.a[ox]--);R x;} // rc-- // TODO obj
void show_memusage(){D(M.usage);pf("Available:\n");j(6,30,u c=0;u64 p=M.y[j];W(p){p=*(u64*)p;c++;}printf("[%llu]=%d\n",1ull<<j,c));}

// v.c
I*x,*y,*r; // not an A!
u n,m;
// result type comes first
Z_ e aei(int x){R *(e*)&x;}
Z_ int aie(e x){R *(int*)&x;}
Z_ A tcast(u64 t,u64 x){AS(t!=Aob)AS(t<b(4))R x&b(bz[t])|t+2*(t==Au1)<<59;}
Z_ A ti(int x){R tcast(Ai32,x);}
Z_ A te(e x){R tcast(Af32,aie(x));}
Z I I0={0},I1={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};Z C_4 C0_4={0};
Z C C1={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63};
#define USE_AVX512
#ifdef USE_AVX512
u64 vkc(C x){R __builtin_ia32_cvtb2mask512(x);} // chars->k(mask register)
C vck(u64 x){R __builtin_ia32_cvtmask2b512(x);}
u16 vki(I x){R __builtin_ia32_cvtd2mask512(x);} // takes most significant bit
I vik(u16 x){R __builtin_ia32_cvtmask2d512(x);}
I viget4(void*p,I i){R __builtin_ia32_gathersiv16si(I0,p,i,-1,4);}
I viget1(void*p,I i){R __builtin_ia32_gathersiv16si(I0,p,i,-1,1);}
L vlget(void*p,I_2 i){R __builtin_ia32_gathersiv8di(I0,p,i,-1,8);}
C_4 vlow(I x){R __builtin_ia32_pmovdb512_mask(x,C0_4,-1);}
#else // TODO get good versions from pc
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

// TODO: sel output type for C
// TODO: arity 3?
u8 BaseLib[]="{x*y+(1-x*z)}>>sel;{x<y sel x y}>>min;{x>y sel x y}>>max;{x ln*y exp}>>pow";
#if 0
sel<<{(x;y)T`@`z}
seln<<{x T`@`y}=={x key`=y/,asc(x/,)}=={x`@`(x key`=y`?)/,@asc[y]}
// a f b c
f[a;b;c]
c(a f b)
a f b@c
c f[a;b]
a f[;b;c]
b f[a]c
b(a f)@c
a f[;b]c
 eq<<{x cmp y=0}
 sort<<{x asc x}
 ord<<{x asc asc}
 in<<{x,y ord take len[x]-ord[x](x asc)}
 // in<<{x,y ord take len[x]-ord[x](x asc);^y'eq'x sel^ -1} // TODO: rowwise sel
 bin<<{y,x ord drop len[y]-ord[x]-1}
 counts<<{x,x ord;^drop len[x]-(^take len[x])}
 occ<<{x ord*2-(x,x ord take len[x])}
 // TODO: chunk
#endif

// n is y.count
u64 c$[2]; // av cache for tiny types
u64 binv;u tr;I*x,*y,*r;
#define AVf(NM,T,_) void NM(void){i(updiv(n*bz[tr],8*sizeof(T)),((T*)r)[i]=_);}
// [atom vector] [bit char int/float], OutT
// TODO: merge av and vv?
AVf(avcb,C,sel(vck(y64),(char)c$[1],(char)*c$))
AVf(avxb,I,m?sel(yi,(int)c$[1],(int)*c$):sel(vik(y16),(int)c$[1],(int)*c$))
AVf(vvb,I,$5(m-4,~xi&yi,~(xi^yi),xi&~yi,xi&yi,xi|yi)^(int)binv)
AVf(avc,C,$3(m,cx+yc,cx-yc,cx*yc))
AVf(vvc,C,$3(m,xc+yc,xc-yc,xc*yc))
AVf(avi,I,$7(m,ix+yi,ix-yi,ix*yi,ex+ye,ex-ye,ex*ye,ex/ye)) // E->I is a bitcast
AVf(vvi,I,$7(m,xi+yi,xi-yi,xi*yi,xe+ye,xe-ye,xe*ye,xe/ye))
AVf(avbc,u64,vkc($3(m-4,cx<yc,cx==yc,cx>yc))^binv)
AVf(vvbc,u64,vkc($3(m-4,xc<yc,xc==yc,xc>yc))^binv) // TODO: x>y=y<x
AVf(avbi,u16,vki($6(m-4,ix<yi,ix==yi,ix>yi,ex<ye,ex==ye,ex>ye))^(u16)binv)
AVf(vvbi,u16,vki($6(m-4,xi<yi,xi==yi,xi>yi,xe<ye,xe==ye,xe>ye))^(u16)binv)
AVf(ati,I,viget4(x,yi))AVf(atl,L,vlget(x,((I_2*)y)[i]))AVf(atc,C_4,vlow(viget1(x,yi)))
AVf(atb,u16,vki(viget4(x,yi/32)<<31-yi%32))

A c(u t,A x){NI} // TODO
void set(u M,u N,u Tr,I*X,I*Y,I*rr){m=M;n=N;tr=Tr;x=X;y=Y;r=rr;}
#define CALL(f) r(ma(tr,n),set(m,n,tr,px,py,pr);(f)();de(x);de(y))
#define VV(n) void(n)(void)
// +-* / <=> &| ]![
// 012 3 456 78 901
A dispatch(VV(*fs[]),u m,A x,A y){ // handle vv av aa CHECK:Aty
  $(8<m, binv=-1ull;m-=5)binv=0;
  $(tx==Au1&&ty==Au1&&fs, $(m==2,m=7)) //b*b=&
  $(m-7<2, NI); // TODO min max
  // $(m-7<2, R 7==m?Jmin(x,y):Jmax(x,y)); // not vvb
  u t=m==3?Af32:m<3?coerce_math(tx,ty):amax(tx,ty),tr=m-3<3?Au1:t;
  x=c(t,x);y=c(t,y);
  R fs? m+=3*(Af32==t),CALL(fs[t-1+3*(Au1==tr)-(Af32==t)]) // vv, av
    :tr==Af32? te($4(m,ex+ey,ex-ey,ex*ey,ex/ey)) // aa
    :m<3? tcast(tr,$3(m,ix+iy,ix-iy,ix*iy))
    :ti($6(m-4+3*(Af32==t),ix<iy,ix==iy,ix>iy,ex<ey,ex==ey,ex>ey))^!!binv;
}
A xav(u m,A x,A y){ VV(*f)=avxb;
  $(ty==Au1,i(2,c$[i]=dispatch(0,m,x,ti(i))); // cache x * 0/1
    u t=x(*c$,tx),tr=t;AS(t==x(c$[1],tx));
    $(t==Ach,f=avcb)
    $(t!=Af32&&(u)*c$<2&&(u)c$[1]<2,m=1;tr=Au1;i(2,c$[i]*=-1))m=0;R CALL(f));
  R dispatch((VV(*[])){avc,avi,0,avbc,avbi},m,x,y);
}
A xvv(u m,A x,A y){R dispatch((VV(*[])){vvc,vvi,vvb,vvbc,vvbi},m,x,y);}

A arith(u m,A x,A y){ // arithmetic entry point
  $(ax&&ay,dispatch(0,m,x,y))
  $(ay,$(1==m,m=0;y=Af32==tx?x^~_:tcast(tx,-ix)) // x-y = (-y)+x
       $(3==m,m=2;y=te(1/x(c(Af32,y),ex))); // x/y = (1/y)*x
       xav(m,y,x))
  $(ax,xav(m,y,x))xvv(m,y,x);
  NI;
}

A at(A x,A y){AS(!ax);AS(y);u i=ny;
  $(ay,AS(Ai32==ty);R tx==Aob?ac(xAi):tcast(tx,y(i*bz[tx],((u*)px)[y/32]>>y%32)));
  $(Aob==ty,R r(ma(Aob,i),i(ny,rAi=at(x,yAi))));
  $(Au1==ty,NI)
  $(Ai32==ty,n=i;tr=ty;R CALL(((VV(*[])){atb,atc,ati,ati,atl}[tx]))) // CHECK:Aty
  NI
}
// is 1[1 2 3] legal? otherwise how to do first?
A app(A x,u n,A a[n]){AS(n);A y=*a;x=at(x,y);
  $(1==n,R x)$(ay,R app(x,n-1,a+1))$(Aob==tx,i(nx,xAi=app(xAi,n-1,a+1)))NI;R x;
}

//======================================================//

char ops1[]="+-*/<=>&|@\\~,?", ops2[]="<=>=!=**@@";
char sym1[]=";\n#'()[]{}.^", sym2[]="-><<>>";
// lits<Ka; Ksyms are actually char values
// for brackets x=countof ';', k+KARW=has '->'
typedef enum:u8{ Kint=1,Kfl=2,Kch,Kstr,Kbits,Ka,Kid,Kop1,Kop2,KaG=10,KvG,KaL,KvL,KARW=128 }Kind;
typedef struct{ u8 k;int x,b,n; }Tok; // kind, begin, length, extra
// TODO: how to store tac
// TODO: how to inline
// NOTE: Vecs typically reserve a[0] for underflow. use i1() to iterate
// Vec(Tok,1000)qt; // tokens // TODO: SoA?
struct{int n;Tok a1[100000],a2[100000],*a;}qt; // tokens // TODO: SoA?
Vec(A,1000)qs; // stack
Vec(u64,1000)qf; // function code, packed
Vec(A,10000)qg; // globals and constants. up to 16384
u8*s;

int calpha_(u c){R c-'a'<26|c-'A'<26|'_'==c;}
int cnum(u c){R c-'0'<=9;}
u8 cesc(u8 c){AS(c-'\n'&&"unexpected newline");
  R y(in("\\\"0strn",c),AS(y&&"unknown escape code");"\\\"\0 \t\r\n"[y-1]);
}
#define NUM(a) W(cnum(si)){a=si-'0'+a*10;i++;}
#define si ({AS(i<=n&&"input string overflow",D(i));s[i];})
#define si s[i]
#define X(K,x) {p(qt,K,x,b,i-b+1);}
#define $in(s,a,_) $(({$=in(s,c);$--&&(a);}),_)
int tok(int n){AS(s[n]==0);qt.a=qt.a1+1;
  int i=0;
  W(i<n){ // Kfl,Kint,Kch emit raw values, Kstr number of escapes
    int b=i,$=0;u8 c=s[i++];$('`'==c,c='\''); // ' and ` are interchangeable for now
    // pf("{%c}",c);
    u8 ops[]="?+-*/<=>&|@\\~,";
    // When calling X(), si points at last char of current token
    $(calpha_(c),W(calpha_(si)||cnum(si))i++;i--;X(Kid,0))
    $('0'==c&&'b'==si,i++;W((u)si-'0'<2)i++;
      $(cnum(si)||calpha_(si),AS(!"expected 0 or 1"));i--;X(Kbits,0))
    // $in("+-",),// TODO:parse negative vs minus
    $(cnum(c),double a=c-'0',f=0,e=0;NUM(a);int sf=i,fl=0;
      $('.'==si,i++;fl=1;NUM(f));int se=i,ne=0;
      $('e'==si,i++;c=si;$in("+-",1,ne=$;i++);fl=1;AS(cnum(si)&&"empty exponent");NUM(e));
      i--;$(fl,X(Kfl,aie((a+f*pow(10,sf-se+1))*pow(10,ne?-e:e))))X(Kint,(int)a))
    $in("-<>","><>"[$]==si,X(c,0)) // -> << >>
    $in("<>!*@","===*@"[$]==si,X(Kop2,$+sizeof(ops)-1)) // <= >= != ** @@
    $in(";\n'()[]{}.^",1,i--;X(c,0))
    $in(ops,1,i--;X('?'==c?Kop1:Kop2,$))
    $('#'==c,W(si-'\n')i++)
    $('%'==c,$('\\'==si,i++;X(Kch,cesc(si)))X(Kch,si))
    $('"'==c,r(0,W(si-'"')y('\\'==i,i+=y+1;r+=y);X(Kstr,r)))
    $(' '==c,i--)
    AS(!"unknown character",D(c);D(i)); i++;

  }R 0;
}
#define nl pf("\n")
#define TK qt.ai
#define c TK.k
u av[]={[Kint]=Ai32,Af32,Ach,Aob,Aob,Aob}; // n>1
u aa[]={[Kint]=Ai32,Af32,Ach,_,_,_}; // n=1
A atok(Tok t){A r=0;
  $(Kch>=t.k,r=tcast(aa[t.k],t.x))
  $(Kstr==t.k,r=ma(Ach,t.n-2-t.x);u8*y=s+t.b+1;
    int j=0;i(nr,((u8*)pr)[j++]='\\'==yi?cesc(y[++i]):yi))
  $(Kbits==t.k,r=ma(Au1,t.n-2);i(nr,((u*)pr)[i/32]|='1'==s[t.b+2+i]<<i%32))NI;R r;
}
VV(bake_literals){ // Convert literals to As and push to qg
  // TODO: combine (A;A;A). maybe at constant propagation actually?
  i(r(qt.n,qt.n=0),A r=0;
    $(Ka<=c,p(qt,TK);continue);
    int n=j(i+1,$i,Kind y=qt.a[j].k;
      $(y<Ka,$(c!=y,c=Kfl==amax(y,c)?Kfl:Ka))B)-i;
    $(1==n,r=atok(TK))
    {r=ma(av[c],n);Tok*y=&TK;i(nr,
      $(Kfl>=c,((u*)pr)[i]=(u)yi.x)
      $(Kch==c,((u8*)pr)[i]=(u8)yi.x)rAi=atok(yi));}
    n--;y(&TK,p(qt,Ka,p(qg,r),y->b,y[n].b+y[n].n-y->b));i+=n);
}
VV(merge_newlines){
  i(r(qt.n,qt.n=0),int $=0;
    $('\n'==c&&(in("[{(;-\0",q(qt).k)||in("]});-\n",qt.a[i+1].k)))p(qt,TK));
  $('\n'==q(qt).k,pop(qt))
  i(qt.n,$('\n'==TK.k,TK.k=';'));
}
// also marks number of ';' for ()[] and presense of '->'
VV(check_brackets){
  Vec(Tok*,256)st={0};Tok tmp={0};p(st,&tmp);
  i(qt.n,int $=0;Tok*y=q(st);
    $in("[{(",1,p(st,&TK))
    $in("]})",1,AS("[{("[$]==pop(st)->k%KARW&&"mismatched brackets"))
    $('-'==c,AS(y->k&&"arrow at top level");y->k+=KARW)
      //$('{'==y->k,y->x=0)))
    $(';'==c,$('{'==y->k)y->x++));
  AS(1==st.n&&"unpaired open bracket");
}

VV(desugar_left_assignment){qt.a[qt.n].k=0;
  i(qt.n,$('<'-c,continue); c='>';int j=i-1,mid=i;
    $(Kid==qt.aj.k)$(')'==qt.aj.k,j=qt.aj.x)AS(!"invalid assignment target");
    AS(in("[{(;-\0",qt.a[j-1].k)&&"left assignment not allowed here");
    // TODO: a<<b+(3+4)+(5+6) is wrong
    W(!in("]});\0",c)){AS('<'-c&&"left assignment not allowed here");i++;}
    int a=mid-j,b=1,d=i-mid-1,y=j; // abd -> bad -> dba
    rotateT(qt.a+j,a,b);rotateT(qt.a+j,a+b,d));
}
// TODO: this is too complex. if I could unnest beforehand it would be better
// maybe I can do both at the same time..
#define X(K,X) {TK.k=K;TK.x=X;}
#define FOUND(K,J) $(qn.aj.n==TK.n&&!memcmp(qn.aj.a,s+TK.b,TK.n),X(K,J);goto next)
VV(resolve_names){
  Vec(struct{int n;u8*a;},1000)qn={0};
  Vec(struct{int i;int n;u8 args;u8 xyz;},256)st={0};
  i(qt.n, // qn[q(st).i .. qn.n) is current frame
    $('{'==c,p(st,qn.n,i,3,1);i(3,p(qn,1,&"xyz"[i])))
    $('{'+KARW==c,p(st,qn.n,i);i++;AS('-'-c&&"empty argument list");
      W(1){$('-'==c,B);AS(Kid==c);q(st).args++;
        p(qn,TK.n,s+TK.b);i++;AS(in(";-",c));i+=';'==c;})
    $('>'==c,i++;$(!st.n,X(KaG,qn.n))X(KaL,qn.n-q(st).i);p(qn,TK.n,s+TK.b))
    $(Kid==c,$(st.n,j_(qn.n,q(st).i,FOUND(KvL,r(j-q(st).i, // arg/local var
      x(&q(st).xyz,$(r<3&&*x,*x=amax(*x,r+1))))))); // set xyz nargs
      j_(st.n?st.a[0].i:qn.n,0,FOUND(KvG,j)); // global var
      AS(!"undeclared variable"))
    $('}'==c,x(pop(st),D(x.n)qt.a[x.n].x=x.xyz?:x.args;qn.n=x.i));next:);
}
VV(clean_assignments){
  Vec(struct{int i;int off;},256)st={0};
  i(r(qt.n,qt.n=0),
    $('{'+KARW==c,TK.x%=KARW;p(qt,TK);p(st,i,0);i++;W('-'-c)i++;continue)
    $('{'==c,p(st,i,TK.x-3);) $('}'==c,pop(st)) $('>'==c,continue)
    $((KaL==c||KvL==c)&&TK.x>2,TK.x+=q(st).off); p(qt,TK));
}
typedef struct{int n;u8*a;}Str;
Vec(Str,1000)qn;
int get_name(Tok t){R j_(qn.n,0,$(compareT(qn.aj.n,qn.aj.a,t.n,s+t.b),B));}
int add_name(Tok t){R p(qn,t.n,s+t.b);}
// clobbers locals too, but we can fix them later
VV(resolve_globals){
  int lv=0;qn.n=0;i(qt.n,
    $('{'==c%KARW,lv++)$('}'==c,lv--)
    $('>'==c,i++;$(!lv,X(KaG,add_name(TK))))
    $(Kid==c,y(get_name(TK),$(y>0,X(KvG,y)))));
}
VV(lift_lambdas){
  struct{int n;Tok*a;}q2={0,qt.a2+1};Vec(int,256)st={0};
  int glob=1000;
  i(r(qt.n,qt.n=0),p(qt,TK);$('{'==c%KARW,p(st,qt.n-1))
    $('}'==c,y(pop(st),int n=qt.n-y;memcpyT(q2.a+q2.n,qt.a+y,n);q2.n+=n;qt.n=y);
      p(q2,KaG,glob);p(qt,KvG,glob++)));
  memcpyT(q2.a+q2.n,qt.a,qt.n);q2.n+=qt.n;
  qt.a=q2.a;qt.n=q2.n;
}
VV(resolve_locals){

}

#if 0
VV(renumber_globals){int base=0;qgs.n=0;
  i(qt.n,$(KasG==c,TK.x=qgs.a[TK.x]=qgs.n++)
      $(KvG==c,TK.x=qgs.a[TK.x]+base));
}
#endif

#undef c

VV(reset);
int test(int n,u8 src[n+1]){reset();s=src;
  // pf("%s\n\n",s);
  pf("\n=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");
  tok(n); //->qt.a1
  pf("\n%s\n",s);
  bake_literals();
  merge_newlines();
  check_brackets();
  // desugar_left_assignment();
  // desugar_packed_assignment();
  //resolve_names();
  //clean_assignments();
  resolve_globals();
  lift_lambdas(); //->qt.a2
  resolve_locals();

  i(qt.n,pf("\n[%d]{%c}\tk:%d\tb:%d\tn:%d\tx:%d",i,s[TK.b],TK.k,TK.b,TK.n,TK.x));nl;
  // i1(qn.n,pf("%d\t%.*s\n",qn.ai.gs,qn.ai.n,qn.ai.a));

  //i1(qn.n,

  // show_memusage();
  R 0;
}

#define TT(s...) TX(S(s))
#define TX(s) test(sizeof(s)-1,s)

VV(perf){
#define TT4 TT3 TT3 TT3 TT3 TT3 TT3 TT3 TT3 TT3 TT3
#define TT3 TT2 TT2 TT2 TT2 TT2 TT2 TT2 TT2 TT2 TT2
#define TT2 TT1 TT1 TT1 TT1 TT1 TT1 TT1 TT1 TT1 TT1
#define TT1 S({x;y->x+y}>>L1; {w;x;->w}>>L2; \
     {w;add;q;x->L2[w]>>v; x*v[0] add q }>>L3; \
     {L1>>add; 45>>q;123>>w; L3[w;add;q]>>mul; x add y mul add z};)
  i(100,TX(TT4)); D(sizeof(TT4)) // ~130K / 0.014s
}

int main(void){init_mem();
TT(0>>a;{z;a->a};3+a>>a;4>>b;5+b+a>>a);
TT(5>>a{a+x});
TT({x,y});
TT({y});
TT({z});
TT({123});
TT({z;a->a});
TT(3>>a>>a;{z;a->a};{z;a->a};{z->a};{z;a->a};);
TT(0>>a);
TT(0>>a+5>>a+6+((2+(a>>a+1>>a)>>a)+a)+a);
TT({0>>a+5>>a+6+((2+(a>>a+1>>a)>>a)+a)+a});
  if(0){
// expanded
TT({x;y->x+y}>>L1;
   {w;x;->w}>>L2;
   {w;add;q;x->L2[w]>>v; x*v[0] add q }>>L3; // How to tell add's arity?
   {x;y->L1>>add; 45>>q;123>>w; L3[w;add;q]>>mul; x add y mul add z});

TT({2|x1+x2}>>L1;
   {2|x1}>>L2;
   {4|L2[x1]>>v1; x4*v1[0] x2 x3 }>>L3; // How to tell add's arity?
   {2|L1>>v1; 45>>v2;123>>v3; L3[v3;v1;v2]>>v4; x1 v1 x2 v4 v1 v3});

// base
TT({{x+y}>>add; 45>>q;123>>z; {{w}>>v; x*v[0] add q}>>mul; x add y mul});

// base (->z comes from mul, not from 123)
TT({{x+y}>>add; 45>>q;123>>z; {{x->z+q}>>v; x*v[0] add q}>>mul; x add y mul});
/*
f1.x:xyz?xy f1.v:add;q;z;mul.
f2.x:xyz?xy.
f3.x:xyz?zx f3.v:v f3.r:f1.add f1.q.
f4.x:_ f4.r:f3.z.
look z->f3
on xyz lookup if owner=='{' set max arg count
*/
TT({{2|x1+x2}>>v1; 45>>v2;123>>v3; {{x->z}>>v4; x*v4[0] v1 v2}>>mul; x v1 y mul});
// explicit args
TT({x;y->{x;y->x+y}>>add; 45>>q;123>>z;
    {z;add;q;x->{z;_->z}[z]>>v; x*v[0] add q}[z;add;q]>>mul; x add y mul});

TT(a<<123;a<<a+3+5;{(a;b)<<4 5+8});
TT({{x+y}>>add; 45>>q;123>>w; {{w}>>v; x*v[0] add q}>>mul; x add y mul add z});
TX(BaseLib);
TT(1 2 3;4 4.5 6;1 %x "asdf" 0b101001;"qwer";%c;0b100101101001);AS(M.usage==7*64);
TX("\n(\n\n;\n;\n\n) {\n}\n[\n;\n;\n]\n\n");
TT(4.5);
TT(2+2);
TT(+[2;3]);
TT(((1;2;3);(4 4.5;6);1 %x "asdf" 0b101001;("qwer");%c;0b100101101001));
TT("L68""L30""R48""L5""R60""L55""L1""L99""R14""L82">>a;
   a[;0]="L">>L; a`drop 1`int*(-1**L)\\+mod 100=50/+ );
  }

}


#define tk qt.a[ipar].k // current token
#define ta qt.a[ipar].x // current token
#define move qt.a[ipar++]
// typedef struct{ Kind k;int b,n;A x; }Tok; // kind, begin, length, extra
typedef enum:u8{Tg,Tref,Tarr,Tcal}Tkind;
typedef struct{ Tkind op;u x;A a;u rc; }Tac;
#define V(NM) int NM(void)
typedef V(Vt);Vt Stmt,Expr,Atom;
Vec(Tac,1000)qi; // IR
// qi.n
int ipar,prev;
#if 0
#define X(_...) p(qi,_)
#define MR(a) {move;R (a);}
V(compile){
  ipar=0;
  prev=Stmt();
}
// All functions must consume their tokens
V(Stmt){R Expr();}
V(Expr){
  int x=Atom();
  W(1){
  $('>',move;assign($target()))
  {
    Op op=Op();
    $(op==Kop)
    $(op.arity==1,OUT())
  }
}
// TODO: clean r(ma(..)) macro
// TODO: figure out correct semi count?
V(Atom)(){
  int r;
  $(Ka==tk,r=X(Tg,ta))
  $(Kid==tk,r=get_var(qt.a[ipar]))
  $('('+KARW==tk,NI)
  $('('==tk,r=!ta?Stmt():X(Tarr,
    .a=r(ma(Ai32,ta);i(nr,move;((int*)pr)[i]=Stmt());ipar+=';'==tk));AS(')'==tk))
  $('{'==tk,push_scope();NI;
      i(ta,NI);
      pop_scope();AS('}'==tk))
  $('^'==tk,r=prev())
  NI;
  move;W('['==tk){
    r=X(Tcal,r,
  AS(']'==tk);move;}
}
#if 0
#if 0
// also comments exist (# )
// TODO: each
// NOTE: statements still have a value, like an expr
program = (stmt? ;)* stmt?
stmt = expr // TODO: | target "<<" expr
expr = atom | expr op1 | expr op2 atom | expr ">>" target
atom = ident | literal+ | call | array | block | fn | "^" | oper
// could maybe have stmts only at function scope?
call = atom "[" (stmt? ;)* stmt? "]"
array = "(" (stmt ;)+ stmt? ")"
block = "(" stmt ")"
fn = "{" ( (target ;)* target? "->" )? (stmt? ;)* stmt? "}"
target = ident // assignment target. // TODO: unpacking
literal = int | float | str | char | bitvec
n = /[0-9]+/
sn = /[+-]n/
int = sn
float = "sn.n" | "sn(.n)?esn(.n)?" // TODO: +/- sign counts when?
bitvec = /0b[01]+/
esc = \([\0strn]|x\d\d)
str = /"([^\]|esc)*"/ // can be multiline
char = %c | %esc
ident = /[a-zA-Z_][a-zA-Z0-9_]*/
op1 = atom  if arity=1
op2 = atom  if arity=2
oper = /[+-*/&|...]/
TOKEN = literal | / >> | << | -> | [ [](){}^. ] | sep | oper | ident /
#endif

//=====BYTECODE=====//
#if 0
| x op2 y  // builtin
| x op1
| x (call|n) f y z ..n // n<=7
| x pack [int n] y x ..n
f[a;b;c;d;e;f;g;h]
#endif

// prim(m,x,y)

// potential: (53 total)
// let's reserve 200
// *pow *sign sin *cos *tan atan2 floor ceil round mod len shape sel
// *last rev flat *box *tie base decode T *key reshape take drop rot shift
// *class *occ *counts *in *bin *dedup find maskfind
// group win? parts
// shuf deal[n] *choose[n] roll // side effects!?
// while repeat whiles repeats assert
// split *join *translate
// multidim-range
// typing stuff

typedef enum:u8{
  OpSep=1,
  OP1, // OP1 <= op1 < OP2 <= op2 <= OPS
  OP2=100,
  OPS=200,
  OpPack,
  OpCall=255-7, // +0..7 (not counting x&f)
}Builtin;

// ? asc desc ln exp
// 1 2   3    4  5
// +-* / <=> &| ]![ ~ , @ @@ cmp \
// 012 3 456 78 901 2 3 4 5  6   8
A builtin(u m,A x,A y){
  $(m<12,R arith(m,x,y))
}
// x=nargs c=nconsts r=nregs a=constants,bytecode,0
typedef struct{ u8 x;u16 c,r;A a[]; }Code;
// qs stack frame: [args registers (a]rgs registers a)
// values are: args+registers(u8>63) global values+constants(u16:0..63*256): GA
// captures are stored as first args of a partially applied fn
// Afn: index into functions
#define a q(qs)
#define fetch_int() r(0,memcpy(&r,bc+ip,4);ip+=4) // LE
#define GA x(bc[ip++],!x?0:63<x?bp[x]:x<<8|bc[ip++]) // get an A
// pops args from qs
// state: ip sp &code bc(derived) rg bp(derived)
A run(Code*b){
  u8*bc=(u8*)&b->a[b->c];u ip=0, // bytecode start
  rg=qs.n;A*bp=qs.a-b->x-1-64;qs.n+=b->r;a=GA;
  W(1){
    u8 op=bc[ip++];
    $(!op,break)
    $(OpSep==op,qs.a[rg++]=a;a=GA)
    $(OPS>=op,a=builtin(op,a,OP2<=op?GA:0))
    $(OpPack==op,a=r(ma(Aob,fetch_int()),A*p=pr;*p++=TODO(a);i(nr-1,p[i]=GA)))
    $(OpCall>=op,u n=op&7;A y=GA;i(n,p(qs,GA));
      $(ty==Afn,Code*c=(Code*)&qf[iy];$(c->x!=n,NI)a=run(c)) // TODO: proj
      {a=app(y,n,qs.a+qs.n-n);qs.a=-n;})
    AS(0&&"Illegal opcode");
  }
  qs.n-=b->x+b->r;
  R a;
}
f(){

$(op=='.')
$(op=='/'&&yfn)
$(op=='/'
  dyadic()
  monadic()
}
// TODO: mark things static
#endif
#endif
// TODO: when doing repl don't reset qn and qi
VV(reset){qi.n=qt.n=qs.n=qf.n=qg.n=0;p(qg,A0);p(qi,Tg,0);}
// vi: ts=2
