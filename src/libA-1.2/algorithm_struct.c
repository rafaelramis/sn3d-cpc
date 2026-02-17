/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_algorithm_struct0();
D*_algorithm_struct3();


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);}
D*_algorithm_struct0(){
static D *nulo;D*v[1];static D**g[1];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
static_count+=0;
g[0]=DGlobal("<o>");
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,DCreaLista1(DCreaLista())));
F(SetType(V(0),G(0)));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_struct");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/
D *_algorithm_struct3(o,id,e) D *o,*id,*e;
{
   if(!DRun){
      DLibera(o);DLibera(id);return(e);
   }
   if(o->t<D_TIPO_LISTA){
      DError("algorithm_struct : bad object, not a list");
      DLibera(o);DLibera(id);return(e);
   }
   if(o->n<1){
      DError("algorithm_struct : bad object, list of zero lenght");
      DLibera(o);DLibera(id);return(e);
   }
   if(o->p.l[0]->t<D_TIPO_LISTA){
      DError("algorithm_struct : bad object, first element not a list");
      DLibera(o);DLibera(id);return(e);
   }
   {
      D *dir;
      int i;
      dir=o->p.l[0];
      for(i=0;i<dir->n;i++){
         if(dir->p.l[i]==id){
            i++;
            if(i>=o->n)DAmplia(o,i+1);
            DLibera(o->p.l[i]);
            o->p.l[i]=DLink(e);
            DLibera(o);DLibera(id);return(e);
         }
      }
      DLibera(DInserta(DLink(dir),DLink(id)));
      DLibera(__put_member3(DLink(o),DLink(id),DLink(e)));
      DLibera(o);DLibera(id);return(e);
   }
}
/*C*/


