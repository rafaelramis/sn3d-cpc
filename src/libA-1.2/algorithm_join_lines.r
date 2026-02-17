$$=algorithm_join_segments();
$$    list=algorithm_join_segments(end1,end2);
$$
$$    A set of N segments is described by two arrays, end1 and end2,
$$    on N integer values representing the ends of each segment.
$$    Connect these segments to form a list of polylines. If a number
$$    appears more than twice, the result is ambiguous.

algorithm_join_segments(end1,end2);

/*C*/

D *_sort1();

D *_algorithm_join_segments2(D *end1,D*end2)
{
   D * res;
   if(!DRun){
      DLibera(end1); return(end2);
   }
   end1 = __int1(end1);
   end2 = __int1(end2);
   if(!DRun||end1->n!=end2->n){
      DError("algorithm_join_segments : bad argument");
      DLibera(end1); return(end2);
   }
   {
      int i,n;
      D *ends,*segs,*links,*index,*buffer;
      n      = end1->n;
      ends   = DCreaInt(n*2);
      segs   = DCreaInt(n*2);
      links  = DCreaInt(n*2);
      buffer = DCreaInt(n);
      res    = DCreaLista();
      for(i=0;i<n;i++){
         ends->p.i [2*i  ] =end1->p.i[i];
         ends->p.i [2*i+1] =end2->p.i[i];
         segs->p.i [2*i  ] =i+1;
         segs->p.i [2*i+1] =i+1;
	 links->p.i[2*i]    =0;
	 links->p.i[2*i+1]  =0;
      }
      index=_sort1(DLink(ends));
      for(i=0;i<2*n-1;i++){
         int ia,ib,pa,pb,sa,sb;
	 ia = index->p.i[i]-1;
	 ib = index->p.i[i+1]-1;
	 pa = ends->p.i[ia];
	 pb = ends->p.i[ib];
	 if(pa==pb){
	    sa = segs->p.i[ia];
	    sb = segs->p.i[ib];
	    if(links->p.i[sa+sa-2]==0) links->p.i[sa+sa-2]=sb;
	    else                       links->p.i[sa+sa-1]=sb; 
	    if(links->p.i[sb+sb-2]==0) links->p.i[sb+sb-2]=sa;
	    else                       links->p.i[sb+sb-1]=sa; 
	    i++;
	 }
      }
      for(i=0;i<n;i++){
         if(links->p.i[2*i]==0||links->p.i[i*2+1]==0){
	    int prev,curr,next,k=0;
	    prev=0;
	    curr=i+1;
	    while(1){
	       buffer->p.i[k++]=curr;
	       if(links->p.i[2*curr-2]==prev)next=links->p.i[2*curr-1];
	       else                          next=links->p.i[2*curr-2];
	       links->p.i[2*curr-2]=links->p.i[2*curr-1]=-1;
	       if(next==0)break;
	       prev=curr;
	       curr=next;
	    }
	    buffer->n=k;
	    DInserta(res,__copy1(DLink(buffer)));
	 }
      }
      for(i=0;i<n;i++){
         if(links->p.i[2*i]>0){
	    int prev,curr,next,first,k=0;
	    prev=links->p.i[2*i];
	    curr=i+1;
	    first=curr;
	    while(1){
	       buffer->p.i[k++]=curr;
	       if(links->p.i[2*curr-2]==prev)next=links->p.i[2*curr-1];
	       else                          next=links->p.i[2*curr-2];
	       links->p.i[2*curr-2]=links->p.i[2*curr-1]=-1;
	       if(next==first)break;
	       prev=curr;
	       curr=next;
	    }
	    buffer->n=k;
	    DInserta(res,__copy1(DLink(buffer)));
	 }
      }
      DLibera(ends); DLibera(segs); DLibera(index); DLibera(buffer);
      DLibera(links);
   }
   {
      int i,j;
      for(i=0;i<res->n;i++){
         D *part;
	 int sega,segb,pa1,pa2,pb1,pb2;
         part=DCreaInt(res->p.l[i]->n+1);
	 sega=res->p.l[i]->p.i[0];
	 pa1=end1->p.i[sega-1];
	 pa2=end2->p.i[sega-1];
	 if(res->p.l[i]->n>1) segb=res->p.l[i]->p.i[1];
	 else                 segb=sega;
	 pb1=end1->p.i[segb-1];
	 pb2=end2->p.i[segb-1];
	 if(pa1==pb1||pa1==pb2){
	    part->p.i[0]=pa2;
	    part->p.i[1]=pa1;
	 }
	 else{
	    part->p.i[0]=pa1;
	    part->p.i[1]=pa2;
	 }
	 for(j=1;j<res->p.l[i]->n;j++){
	    sega=res->p.l[i]->p.i[j];
	    pa1=end1->p.i[sega-1];
	    pa2=end2->p.i[sega-1];
	    if(pa1==part->p.i[j]) part->p.i[j+1]=pa2;
	    else                  part->p.i[j+1]=pa1;
	 }
	 DLibera(res->p.l[i]);
	 res->p.l[i]=part;
      }
   }
   DLibera(end1); DLibera(end2); return(res);
}

/*C*/
