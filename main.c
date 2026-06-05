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
#define xi x[i]
#define ix (int)(u64)x
#define tx (x>>59&15)
#define ax (!(x>>63))
#define ox (x>>36&0xeff) // index into M.y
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
// sizes 32b .. 1gb (1<<5 .. 1<<30)
struct{u64 y[26];u n;u64 usage,a[1<<12];}M; // y = ptr|rc (ptr%32==0)
enum{Au1,Ach,Ai32,Af32};
u64 bz[]={[Au1]=1,8,32,32}; // bitsize
u64 b(u x){R (1ull<<x)-1;} // x bits set

void meminit(){M.y[25]=((u64)malloc((1ull<<30)+64)-1)&~b(5)+64;*(u64*)M.y[25]=0;}
void rbkt(u i,u64 s){M.usage-=64ull<<i;*(u64*)s=M.yi;M.yi=s;}
u64 bkt(u i){AS(i<26)R M.yi?r(M.yi,M.usage+=64ull<<i;M.yi=*(u64*)M.yi):r(bkt(i+1),rbkt(i,r+64ull<<i));}
u bceil(u64 x){R 64-__builtin_clzll(x-1);}
u ibkt(u t,u64 n){R bceil(bz[t]*n)-6-3;} // start at 64 bytes
A ma(u64 t,u64 n){AS(n)u64 o=p(M,bkt(ibkt(t,n)));R 1ull<<63|t<<59|o<<36|n;}
A ac(A x){M.y[ox]++;AS(rx);R x;}
A de(A x){$(!rx,rbkt(ibkt(tx,nx),(u64)px))M.y[ox]--;R x;} // TODO obj

// v.c
I*x,*y,*r; // NOT an A!
u n,m;
Z_ e aei(int x){R *(e*)&x;}
Z_ int aie(e x){R *(int*)&x;}
Z_ A tcast(u64 t,u64 x){AS(t!=Au1)R x&b(bz[t])|t<<59;}
Z_ A ti(int x){R tcast(Ai32,x);}
Z_ A te(e x){R tcast(Af32,aie(x));}
#define sel(m,a,b) $$(m,$&(a)|~$&(b))
#define vmin(x,y) sel(x<y,x,y)
#define vmax(x,y) sel(x>y,x,y)
#define vmod(x,y) z(x%y,sel(z<0,z+y,z))
#define amin(x,y) (x<y?x:y)
#define amax(x,y) (x>y?x:y)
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

#define VV(NM) void(NM)(void)

// TODO: sel typeconv
S BaseLib="{x*y+(1-x*z)}>>sel;{x<y sel x y}>>min;{x>y sel x y}>>max;{x ln*y exp}>>pow"; // C max C->I
#if 0
 sort<<{x asc x}
 ord<<{x asc asc}
 in<<{x,y ord take len[x]-ord[x](x asc)}
 // in<<{x,y ord take len[x]-ord[x](x asc);^y'eq'x sel^ -1} // TODO: rowwise sel
 bin<<{y,x ord drop len[y]-ord[x]-1}
 counts<<{x,x ord;^drop len[x]-(^take len[x])}
 occ<<{x ord*2-(x,x ord take len[x])}
 // TODO: chunk
#endif

// TODO: builtin range, where, eq, cmp, asc, ln, exp, at, cat, apply, cmp(tao)

// n is y.count
u64 c$[2]; // av cache for tiny types
u64 binv;u tr;I*x,*y,*r;
#define AVf(NM,T,_) void NM(void){i(n*bz[tr]/8/sizeof(T),((T*)r)[i]=_);} // TODO: round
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
AVf(vvbc,u64,vkc($3(m-4,xc<yc,xc==yc,xc>yc))^binv)
AVf(avbi,u16,vki($6(m-4,ix<yi,ix==yi,ix>yi,ex<ye,ex==ye,ex>ye))^(u16)binv)
AVf(vvbi,u16,vki($6(m-4,xi<yi,xi==yi,xi>yi,xe<ye,xe==ye,xe>ye))^(u16)binv)
A c(u t,A x){NI} // TODO
void set(u M,u N,u Tr,I*X,I*Y,I*rr){m=M;n=N;tr=Tr;x=X;y=Y;r=rr;}
#define CALL(f) ({A r=ma(tr,n);set(m,n,tr,px,py,pr);(f)();de(x);de(y);})
// +-* / <=> &| ]![
// 012 3 456 78 901
A dispatch(VV(*fs[]),u m,A x,A y){ // handle vv av aa
  $(8<m, binv=-1ull;m-=5)binv=0;
  $(tx==Au1&&ty==Au1&&fs, $(m==2,m=7))
  $(m-7<2, NI);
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

A xxx(u m,A x,A y){ // arithmetic entry point
  $(ax&&ay,dispatch(0,m,x,y))
  $(ay,$(1==m,m=0;y=Af32==tx?x^~_:tcast(tx,-ix)) // x-y = (-y)+x
       $(3==m,m=2;y=te(1/x(c(Af32,y),ex))); // x/y = (1/y)*x
       xav(m,y,x))
  $(ax,xav(m,y,x))xvv(m,y,x);
  NI;
}
// reserved $ % : \t `
// . is 3.5 or t.col   t.3? bad?
// t=type r=refcount-1 j1j2=fn n=count+a=array i=1int
int parse_uint(u n,S a,u*x){ R n+i(n,$(ai-(u)'0'<10)B;*x=*x*10+ai-'0'); }
int parse_int(u n,S a,int*x){ u m='-'==*a;R r(parse_uint(n-m,a+m,x)+m,*x=m?-*x:*x); }
int parse_name(u n,S a,u*x){ R n+i(n,$(ai-(u)'a'<26||ai-(u)'A'<26||ai=='_')B;*x^=ai<<i%16); }
/* J1(Jlines){ AS(xt==Astr);
  u8 a[256]={0};int n;memcpy(a,x->a,min_(xn,sizeof(a)-1));x=ma(10000,Aobj);
  FILE*f=fopen(a,"r");AS(f&&"could not open file",pf("%s",a));
  $(n=i(xn,$(fgets(a,sizeof(a),f))B;n=strlen(a);$(a[n-1]=='\n',n--);xAi=r(n,Astr,r->ai=ai)))
    AS(0&&"file too long");
  R rema(x,n+xn); }*/
A show_(A x){char f[]="%_ ";f[1]="dcdf"[tx];
  $(ax,pf(f,ix))
   pf("[%d]",nx),
   $3(tx,(pf("0b"),i(nx,pf("%c","01"[((u*)px)[i/32]>>i%32&1]))),
    (pf("\""),i(nx,pf("%c",i[(S)px])),pf("\"")),
    i(nx,pf(f,i[(u*)px])));
  pf("\n");R x;}
char ops1[]="?,@\\~&|/*+-<=>", ops2[]="<=>=!=**@@";
char sym1[]=";#'().[]^{}\n`", sym2[]="-><<>>"; // ` is a placeholder because S() doesnt like '
typedef enum {
  Kint=1, // x=value
  Kstr, // x=has escapes? TODO
  Ktrail, // b=Ktype,x=Aobj?,n=count // trailable<Ktrail
  Kid, // x=hash
  Kop, // x=index[qd]
  // symbols are sym1+sym2[::2]-"\n"
  // K_end=Ksym+1,
}Kind;
// u8 k2a[]={ [Kint]=Ai32, [Kstr]=Ach };
typedef struct { Kind k; int b,n,x; }Tok;
struct { int n; Tok a[ZZ]; }qt;
void tokenize(int n,u8*a,int repl){
  int x,b,e,i=0,j;Tok*tr=0;
#define X(k,z,x) {p(qt,k,i,z,x);i+=z;}
  W(i<n){x=0;
    $(!repl,pf("{%c}",ai));
    $(ai==' ', i++;continue)
    $(ai=='-'&&(e=parse_int(20,a+i+1,&x)), X(Kint,e+1,-x))
    $(e=parse_int(20,a+i,&x), X(Kint,e,x))
    $(e=parse_name(20,a+i,&x), X(Kid,e,x))
    $(ai=='"', b=0;for(j=++i;j<n;j++){$(a[j]=='\\',b=!b)$(a[j]=='"'&&!b,B);} X(Kstr,j-i,0);i++)
    $(e=j(0,sizeof(ops2)/2, $(ai==ops2[j*2]&&a[i+1]==ops2[j*2+1],B)),
        X(Kop,2,e+sizeof(ops2)/2+sizeof(ops1)-1))
    $(e=j(0,sizeof(sym2)/2, $(ai==sym2[j*2]&&a[i+1]==sym2[j*2+1],B)),
        X(sym2[e*2+sizeof(sym2)],2,0))
    $(e=in(ops1,ai), X(Kop,1,e+sizeof(ops1)-1))
    $(e=in(sym1,ai), $(ai=='\n'&&in("{([;\n",a[L(qt).b]))//else
        X(in("\n",ai)?';':ai=='\''?'`':sym1[e+sizeof(sym1)-1],1,0))
    {pf("[[%c]]",ai);AS(0)}
    $(L(qt).k<Ktrail,$(!tr,tr=qt.a+qt.n-1;p(qt,L(qt));
        qt.a[qt.n-2]=(Tok){.k=Ktrail,.b=L(qt).k,.n=1}){tr->x|=(Kind)tr->b!=L(qt).k;tr->n++;})tr=0;
  }
  $(repl,R);
  i(qt.n,pf("\n[%d]\tk:%d\tb:%d\tn:%d\tx:%d",i,qt.ai.k,qt.ai.b,qt.ai.n,qt.ai.x));
  pf("\n-------------\n");
}

int pc; A expr(u8*);
#define tk qt.a[pc]
A prev;
void reset(void){ pc=0; memset(&qt,0,sizeof(qt));qt.n=0; }
void init(void){ reset(); }// for(int i=qd_Z;i<qd.n;i++)de(qd.ai.x);qd.n=qd_Z; }

A next_value(u8*s){ A r=0;
  $(!tk.k, R 0)
  $(tk.k==Ktrail, AS(!tk.x&&"NYI");
    $(tk.n==1, pc++;R next_value(s))
    $(tk.b==Kint, r=r(tk.n,k2a[tk.b],pc++;rIi=tk.x))
    $(tk.b==Kstr, r=r(qt.a[pc++].n,Aobj,rAi=next_value(s));pc--)
    NI)
  $(tk.k==Kid, r=get_def(tk.n,s+tk.b))
  $(tk.k==Kint, r=ti(tk.x))
  $(tk.k==Kstr, r=ma(tk.n,Astr);memcpy(r->a,s+tk.b,rn))
  $(tk.k==Kop, r=ac(qd.a[tk.x].x))
  $(tk.k==';', R 0)
  $(tk.k=='(', pc++;r=expr(s);AS(tk.k==')'))
  $(tk.k=='^', r=ac(prev))
  {D(tk.k)D(pc);NI}pc++;
  {$(tk.k=='[', struct{int n;A a[8];}st={0};
    W(1){pc++;$(tk.k==']',B);p(st,expr(s));$(tk.k==']',B);AS(tk.k==';')}
    r=apply_(r,st.n,st.a);i(st.n,de(st.ai));pc++);}
  R r;
}

struct{int x,y;}ea;
A eachize1(J1(f),A x){A r=0; $(ea.x,ea.x--;AS(xt==Aobj)r=r(xn,Aobj,rAi=eachize1(f,xAi)))R f(x);R te(r); }
A eachize2(J2(f),A x,A y){A r=0;
  $(ea.x, ea.x--;AS(xt==Aobj)
    $(ea.y, ea.y--;AS(yt==Aobj)AS(xn==yn) r=r(xn,Aobj,rAi=eachize2(f,xAi,yAi)))
    r=r(xn,Aobj,rAi=eachize2(f,xAi,y)))
  $(ea.y, ea.y--;AS(yt==Aobj) r=r(yn,Aobj,rAi=eachize2(f,x,yAi)))R f(x,y);R te(r);
}
A call_op(u8*s,A f,A x){ A y,r=0;pc++;
  $(f->t==Aj1, r=eachize1(f->j1,x))
  $(f->t==Aj2, y=next_value(s); r=eachize2(f->j2,x,y); de(y))
  NI de(x);de(f);R r;
}
A expr(u8*s){ A x=next_value(s); W(tk.k){ // TODO: use next_value
  $(tk.k==Kop, x=call_op(s,ac(qd.a[tk.x].x),x))
  $(tk.k==Kid, x=call_op(s,get_def(tk.n,s+tk.b),x))
  $(tk.k=='>', pc++;p(qd,tk.n,memcpy(calloc(tk.n+1,1),s+tk.b,tk.n),ac(x));pc++)
  $(in(";])",tk.k), B)
  $(tk.k=='`', ea.x++;pc++;continue)
  {D(pc)NI}
  ea.x=0;ea.y=0;}R x;
}
void run(int n,u8*s,int repl){
  $(repl)pf("\n %s\n",s);
  $(repl,reset())init(); tokenize(n,s,repl);
  A x; W(tk.k){
    x=expr(s);
    $(tk.k==';', pc++;de(prev);prev=x);
  }
  $(repl)for(int i=qd_Z;i<qd.n;i++)pf("%.*s=>%lld\n",qd.ai.n,qd.ai.s,(long long)qd.ai.x);
  de(prev);prev=x;
  show_(x);
}

#if 0
  {x[;0]="L">>L; x`drop 1`int*(-1**L)\+mod 100=50/+}

c f c ;                 1) :: tie 0
x f r f c ;             2) x @@ (1) = "L" // L
x f c f ;               3) x `drop 1 `int
c f r ;                 4) -1 ** (2)
r f r f F f c f c f F   5) (3) * (4) \ (+) mod 100 = 50 / (+)

cfc;    1) :: tie 0
xfpfc;  2) x @@ (pop) = "L"
cfp;    3) -1 ** (pop)
xfcffpfFfcfcfF;  4) x `drop 1 `int * (pop) \ (+) mod 100 = 50 / (+)
25

3+5+4+3+11=26 + 4 ends

c c x f 2       :: 0 x [ 2] 
c f = r         "L" = >> (1)
x c f f         x 1 'drop 'int 
c r f f         -1 (1) ** * 
F f c f         (+) \ 100 mod 
c f F f         50 = (+) /

5+20=25

void run_bytecode(int n,u8*s){

}

#endif

int main(int c, char**v){
  pf("[[jet]]\n");
  $(c>1,char a[256];init();W(pf(" ");fgets(a,sizeof(a),stdin))run(strlen(a)-1,a,1);R 0);
  // char eu1[]="0..1000; ^ mod'3 5/M*^/+";
#define TT(s) { sizeof(s)-1, s }
#define ST(s) TT(S(s))
  struct {int n;u8*s;} tests[] = {
    ST(2 + 2),
    ST(1/3),
    ST(1 2 3),
  },unused[]={
    ST(0..100 + 50 mod 8=0),
    ST(1 2 3 4),
    ST("asdf"),
    ST("L68""L30""R48""L5"),
    ST(1 2 3>>a; a+3),
    ST("L68""L30""R48""L5">>a; a,a,a),
    ST(+[1;2]),
    // TT(S("L68""L30""R48""L5">>a; a[0])),
    // TT(S("L68""L30""R48""L5">>a; a[;0])),
    ST("L68""L30""R48""L5">>a; a[;0]="L">>L),
    ST(0..10 \\+),
    ST("L68""L30""R48""L5""R60""L55""L1""L99""R14""L82">>a;
       a[;0]="L">>L; a`drop 1`int*(-1**L)\\+mod 100=50/+ ),
    ST("in.txt"lines>>a;
       a[;0]="L">>L; a`drop 1`int*(-1**L)>>a;
       a\\++50 mod 100>>b=0/+ show; // day 1 pt 1
       b-a mod 100+a>>z;
       z>=100*z/100 >> forward;
       z*-1/100+1*(z<0)-(b=0 rot 1)|0 >> back;
       b=0|forward|back/+ // day 1 pt 2
    ),
    // A`{x match`y; ^=0/+>2 & (^counts<4) /+}B; ^ asc A take 10}
    // ST("[Result "; s find^+len[^]+4 s
    //    "white ""black ""tie "','(^-#`0 mask'str)),
    // TT(S( "in.txt"lines )),
  };
  i(arrlen(tests), run(tests[i].n, tests[i].s,0); pf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"));
  /* char aoc1[]=S(s[;0]="L">>l
    s[;1..99]parse*(-1**l)\+mod 100=50/+); */
}
// vi: ts=2
