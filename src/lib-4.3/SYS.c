/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_error1();
D*_clear_error0();
D*_exec2();


/*C*/

D *_error1(msg) D *msg;
{
   if(msg->t==D_TIPO_CHAR)
      DError(msg->p.c);
   else
      DError("error : ?");
   return(msg);
}

/*C*/


/*C*/

D *_clear_error0()
{
   if(DRun){
      return(DInt(1));
   }
   else{
      DRun=1;
      return(DInt(0));
   }
}

/*C*/


/*C*/

D *_exec2(a,b) D *a, *b;
{
   return(DExec(a,b));
}

/*C*/


