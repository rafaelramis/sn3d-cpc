/*PMQQG*/
#include "D.h"
/*C*/

#define ADDITION         1
#define SUBSTRACTION     2
#define MODULE           3
#define MULTIPLY         4
#define DIVIDE           5
#define POWER            6
#define AND              7
#define OR               8

#define CLASS_ADD        1
#define CLASS_MOD        2
#define CLASS_MUL        3
#define CLASS_LOG        4

#define M_1_1            1
#define M_1_N            2
#define M_N_1            3
#define M_N_N            4

#include <math.h>

#define operacion(name,operand,type)                                \
static void name(a,b,c,mode,nn) type *a,*b,*c; int mode,nn;         \
{                                                                   \
   int i;                                                           \
   switch(mode){                                                    \
   case M_1_1:                                                      \
      c[0]=a[0] operand b[0];                                       \
      break;                                                        \
   case M_1_N:                                                      \
      for(i=0;i<nn;i++)c[i]=a[0] operand b[i];                      \
      break;                                                        \
   case M_N_1:                                                      \
      for(i=0;i<nn;i++)c[i]=a[i] operand b[0];                      \
      break;                                                        \
   case M_N_N:                                                      \
      for(i=0;i<nn;i++)c[i]=a[i] operand b[i];                      \
      break;                                                        \
   }                                                                \
}

#define operacion_pow(name,type)                                    \
static void name(a,b,c,mode,nn) type *a,*b,*c; int mode,nn;         \
{                                                                   \
   int i;                                                           \
   switch(mode){                                                    \
   case M_1_1:                                                      \
      c[0]=pow(a[0],b[0]);                                          \
      break;                                                        \
   case M_1_N:                                                      \
      for(i=0;i<nn;i++)c[i]=pow(a[0],b[i]);                         \
      break;                                                        \
   case M_N_1:                                                      \
      for(i=0;i<nn;i++)c[i]=pow(a[i],b[0]);                         \
      break;                                                        \
   case M_N_N:                                                      \
      for(i=0;i<nn;i++)c[i]=pow(a[i],b[i]);                         \
      break;                                                        \
   }                                                                \
}

operacion(and_char,&&,char)
operacion(or_char,||,char)
operacion(add_int,+,int)
operacion(sub_int,-,int)
operacion(mod_int,%,int)
operacion(add_real,+,real)
operacion(sub_real,-,real)
operacion(mul_real,*,real)
operacion(div_real,/,real)
operacion_pow(pow_real,real)
operacion(add_double,+,double)
operacion(sub_double,-,double)
operacion(mul_double,*,double)
operacion(div_double,/,double)
operacion_pow(pow_double,double)

static D *binaryop(a,b,op,cl) D *a,*b; int op,cl;
{
   int na,nb,nn,mode,tt;
   D *c;
   if(!DRun){DLibera(a);return(b);}
   na=a->n; nb=b->n;
   if(na==1){
      if(nb==1){
         nn=1;
         mode=M_1_1;
      }
      else{
         nn=nb;
         mode=M_1_N;
      }
   }
   else if(nb==1){
      mode=M_N_1;
      nn=na;
   }
   else if(na==nb){
      nn=na;
      mode=M_N_N;
   }
   else{
         DError("arithmetic operation : cardinals mismatch");
         DLibera(a);return(b);
   }
   switch (cl){
   case CLASS_ADD:
      tt=(a->t)>(b->t)?(a->t):(b->t);
      if(tt<D_TIPO_INT)tt=D_TIPO_INT;
      break;
   case CLASS_MOD:
      tt=D_TIPO_INT;
      break;
   case CLASS_MUL:
      tt=(a->t)>(b->t)?(a->t):(b->t);
      if(tt<D_TIPO_REAL)tt=D_TIPO_REAL;
      break;
   case CLASS_LOG:
      tt=D_TIPO_CHAR;
      break;
   }
   switch(tt){
   case D_TIPO_CHAR:
      a=__char1(a);
      b=__char1(b);
      c=DCreaChar(nn);
      if(DRun)switch(op){
      case AND:
         and_char(a->p.c,b->p.c,c->p.c,mode,nn);
         break;
      case OR:
         or_char(a->p.c,b->p.c,c->p.c,mode,nn);
         break;
      default:
         DError("_binaryop : bad operand type");
         break;
      }
      break;
   case D_TIPO_INT:
      a=__int1(a);
      b=__int1(b);
      c=DCreaInt(nn);
      if(DRun)switch(op){
      case ADDITION:
         add_int(a->p.i,b->p.i,c->p.i,mode,nn);
         break;
      case SUBSTRACTION:
         sub_int(a->p.i,b->p.i,c->p.i,mode,nn);
         break;
      case MODULE:
         mod_int(a->p.i,b->p.i,c->p.i,mode,nn);
         break;
      default:
         DError("_binaryop : bad operand type");
         break;
      }
      break;
   case D_TIPO_REAL:
      a=__real1(a);
      b=__real1(b);
      c=DCreaReal(nn);
      if(DRun)switch(op){
      case ADDITION:
         add_real(a->p.r,b->p.r,c->p.r,mode,nn);
         break;
      case SUBSTRACTION:
         sub_real(a->p.r,b->p.r,c->p.r,mode,nn);
         break;
      case MULTIPLY:
         mul_real(a->p.r,b->p.r,c->p.r,mode,nn);
         break;
      case DIVIDE:
         div_real(a->p.r,b->p.r,c->p.r,mode,nn);
         break;
      case POWER:
         pow_real(a->p.r,b->p.r,c->p.r,mode,nn);
         break;
      default:
         DError("_binaryop : bad operand type");
         break;
      }
      break;
   case D_TIPO_DOUBLE:
      a=__double1(a);
      b=__double1(b);
      c=DCreaDouble(nn);
      if(DRun)switch(op){
      case ADDITION:
         add_double(a->p.d,b->p.d,c->p.d,mode,nn);
         break;
      case SUBSTRACTION:
         sub_double(a->p.d,b->p.d,c->p.d,mode,nn);
         break;
      case MULTIPLY:
         mul_double(a->p.d,b->p.d,c->p.d,mode,nn);
         break;
      case DIVIDE:
         div_double(a->p.d,b->p.d,c->p.d,mode,nn);
         break;
      case POWER:
         pow_double(a->p.d,b->p.d,c->p.d,mode,nn);
         break;
      default:
         DError("_binaryop : bad operand type");
         break;
      }
      break;
   default:
      DError("_binaryop : bad operand type");
      DLibera(a);return(b);
      break;
   }
   if(!DRun)DError("_binaryop");
   DLibera(a);DLibera(b);return(c);
}

/*
$$=_add()
$$   see _binaryop()
$$=_sub()
$$   see _binaryop()
$$=_mod()
$$   see _binaryop()
$$=_mul()
$$   see _binaryop()
$$=_div()
$$   see _binaryop()
$$=_power()
$$   see _binaryop()
$$=_eq()
$$   see _binaryop()
$$=_ne()
$$   see _binaryop()
$$=_ge()
$$   see _binaryop()
$$=_gt()
$$   see _binaryop()
$$=_le()
$$   see _binaryop()
$$=_lt()
$$   see _binaryop()
$$=_and()
$$   see _binaryop()
$$=_or()
$$   see _binaryop()
$$=_binaryop()
$$   c=_binaryop(a,b)
$$ 
$$   generic binary arithmetic operation between numerical arrays. 
$$   This correspond to the following actual functions:
$$      c = _add(a,b)        Addition        a+b  (1)
$$      c = _sub(a,b)        Substraction    a-b  (1)
$$      c = _mod(a,b)        Module          a%b  (2)
$$      c = _mul(a,b)        Multiplication  a*b  (3)
$$      c = _div(a,b)        Division        a/b  (3)
$$      c = _power(a,b)      Power           a^b  (3)
$$      c = _eq(a,b)         Comparison      a==b (4)
$$      c = _ne(a,b)         Comparison      a!=b (4)
$$      c = _ge(a,b)         Comparison      a>=b (4)
$$      c = _gt(a,b)         Comparison      a>b  (4)
$$      c = _le(a,b)         Comparison      a<=b (4)
$$      c = _lt(a,b)         Comparison      a<b  (4)
$$      c = _and(a,b)        And             a&b  (4)
$$      c = _or(a,b)         Or              a|b  (4)
$$   The operations are performed element to element, but if one of the
$$   vectors is scalar (array of size one), this element is used.
$$   The size of the results in the greatest size of perands.
$$   The type of result depends on the type of operands and the operation:
$$     1 - _add() and _sub()
$$          integer if both operands are character or integer
$$          real if one of the operands is real and none is double            
$$          double if one of the operands is double
$$     2 - _mod()
$$          always integer
$$     3 - _mul(), _div() and _pow();
$$          double if one of the operands is double, real otherwise
$$     4 - _and() and _or()
$$          always character
*/

D *__add2(a,b) D *a,*b; {return(binaryop(a,b,ADDITION,CLASS_ADD));}
D *__sub2(a,b) D *a,*b; {return(binaryop(a,b,SUBSTRACTION,CLASS_ADD));}
D *__mod2(a,b) D *a,*b; {return(binaryop(a,b,MODULE,CLASS_MOD));}
D *__mul2(a,b) D *a,*b; {return(binaryop(a,b,MULTIPLY,CLASS_MUL));}
D *__div2(a,b) D *a,*b; {return(binaryop(a,b,DIVIDE,CLASS_MUL));}
D *__power2(a,b) D *a,*b; {return(binaryop(a,b,POWER,CLASS_MUL));}
D *__and2(a,b) D *a,*b; {return(binaryop(a,b,AND,CLASS_LOG));}
D *__or2 (a,b) D *a,*b; {return(binaryop(a,b,OR,CLASS_LOG));}

D *__eq2(a,b) D *a,*b; 
{return(__eq_zero1(binaryop(a,b,SUBSTRACTION,CLASS_ADD)));}
D *__ne2(a,b) D *a,*b; 
{return(__ne_zero1(binaryop(a,b,SUBSTRACTION,CLASS_ADD)));}
D *__ge2(a,b) D *a,*b; 
{return(__ge_zero1(binaryop(a,b,SUBSTRACTION,CLASS_ADD)));}
D *__gt2(a,b) D *a,*b; 
{return(__gt_zero1(binaryop(a,b,SUBSTRACTION,CLASS_ADD)));}
D *__le2(a,b) D *a,*b; 
{return(__ge_zero1(binaryop(b,a,SUBSTRACTION,CLASS_ADD)));}
D *__lt2(a,b) D *a,*b; 
{return(__gt_zero1(binaryop(b,a,SUBSTRACTION,CLASS_ADD)));}

/*C*/
