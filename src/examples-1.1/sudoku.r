$$=sudoku()
$$    entry sudoku()
$$
$$    Sudoku was a popular puzzle in 2005. The aim of the puzzle is to enter
$$    a numerical digit from 1 through 9 in each cell of a 9x9 grid made up
$$    of 3x3 sub-grids (called "regions"), starting with various digits given
$$    in some cells (the "givens"); each row, column, and region must contain
$$    only one instance of each numeral. The code below solves this puzzle. 

entry sudoku()
{
   in=".6.9..5..":
      "........4":
      "1...6.23.":
      ".....59..":
      ".546.138.":
      "..73.....":
      ".71.3...2":
      "6........":
      "..3..6.1.";
   a="";for(i=1;i<=#in;i=i+1)a=a:(in[i]=="123456789"|in[i]=="."); show(a);
   sets=[]; for(i=0;i<3;i=i+1)for(j=0;j<3;j=j+1){
      sets <- i*27+j*9+(1 ... 9);
      sets <- i*3+j+1+(0 ... 8)*9;
      sets <- i*27+j*3+(1:2:3:10:11:12:19:20:21);
   }
   xsets=[];for(i=1;i<=81;i=i+1)xsets<-[];
   for(i=1;i<=#sets;i=i+1){set=sets#i;for(j=1;j<=9;j=j+1)xsets#(set[j])<-set;}
   for(i=1;i<=81;i=i+1){set=join(xsets#i);xsets#i=set[pos(set!=i)];}
   sol=solve(a,sets,xsets);
   for(i=1;i<=#sol;i=i+1)show(sol#i);
}

local solve(a,sets,xsets)
{
   num = 1 ... 9;
   while(1){
      aold=copy(a);       $  show(a);
      for(i=1;i<=#sets;i=i+1){
         set=(sets#i-1)*9;
         for(j=1;j<=9;j=j+1)if(#(p=pos(a[set+j]))==1)a[set[p]+num]=num==j;
      }
      for(i=1;i<=#a/9;i=i+1)if(#(p=pos(a[i*9-9+num]))==1)a[xsets#i*9-9+p]=0;
      if(sum(aold!=a)==0)break;
   }
   for(i=0;i<#a;i=i+9){
      k=#(p=pos(a[i+num]));
      if(k==0) return([]);
      if(k>1){
         sol=[];             show(a);
         for(j=1;j<=#p;j=j+1){
            aa=copy(a);aa[i+num]=num==p[j];
            sol=sol:solve(aa,sets,xsets);
         }
         return(sol);
      }
   }
   return([a]);
}

local show(a)
{
   for(i=0;i<81;i=i+1){
      if(i%9==0)print("\n");
      n=pos(a[i*9+(1 ... 9)]);
      if(#n==1)print("123456789"[n]); else print(".");
   }
   p("");
}
