$==============================================================================
$$=algorithm_struct()
$$   s=algorithm_struct()
$$   s=algorithm_struct(s,key,value)
$$
$$   Without arguments, create and return a r94-structure: a r94-list whose
$$   first element, the 'directory', is a list
$$   With arguments, set a member into a r94-structure
$$      s      - r94-structure
$$      key    - a r94-symbolic constant (e.g. <a>, <M>, <Hj6>, ...)
$$               to be inserted in the 'directory', if not previously present
$$      value  - any r94-data, to be inserted in the structure
algorithm_struct()
{
   s=[[]];
   ?s=<o>;
   return(s);
}
algorithm_struct(s,key,value);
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
$==============================================================================
