$$
$$    Gets the current working directory as a string

getwd();

/*C*/

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <time.h>
#include <sys/types.h>
#include <ctype.h>
#include <string.h>
#include <sys/param.h>

#ifdef HPUX
#define MACHINE 1
#endif

#ifdef Solaris
#define MACHINE 1
#endif

#ifdef Linux
#define MACHINE 1
#endif

#ifndef MACHINE
#define MACHINE 2
#endif

#if MACHINE==1

D *_getwd0()
{
   D *rv;
   if(!DRun)return(DCreaNulo());
   rv=DCreaChar(MAXPATHLEN);  
   char *dummy=getcwd(rv->p.c,MAXPATHLEN);
   if(dummy==NULL){printf("error 250716D in getwd\n");exit(0);}
   rv->n=strlen(rv->p.c);
   return(rv);
}

#else

D *_getwd0()
{
   D *rv;
   if(!DRun)return(DCreaNulo());
   rv=DCreaChar(MAXPATHLEN);  
   getcwd(rv->p.c,MAXPATHLEN);
   rv->n=strlen(rv->p.c);
   return(rv);
}

#endif

/*C*/

$$=chdir() c=library
$$    chdir(d)
$$
$$    Change current working directory to the one specified by string "d"

chdir(a);

/*C*/

D *_chdir1(cmd) D *cmd;
{
   if(!DRun){
      return(cmd);
   }
   if(cmd->t!=D_TIPO_CHAR){
      DError("chdir : bad argument");
      return(cmd);
   }
   {
      int i;
      i=chdir(cmd->p.c);
      if(i!=0)DError("chdir : bad directory");
      return(cmd);
   }
}  

/*C*/

$$=getenv() c=library
$$    s=getenv(n)
$$
$$    Gets the value of enviroment variable of name "n"

getenv(a);

/*C*/

char *getenv();

D *_getenv1(cmd) D *cmd;
{
   if(!DRun){
      return(cmd);
   }
   if(cmd->t!=D_TIPO_CHAR){
      DError("getenv : bad directory");
      return(cmd);
   }
   {
      D *res;
      char *var;
      var=getenv(cmd->p.c);
      if(var==0){
         DLibera(cmd);
         return(DText(""));
      }
      else{
         res=DCreaChar(strlen(var));
         strcpy(res->p.c,var);
         DLibera(cmd);
         return(res);  
      }
   }
}  

/*C*/

$$=putenv() c=library
$$    s=putenv(n)
$$
$$    puts the value of enviroment variable ( "n" in the form "<name>=<value>" )

putenv(a);

/*C*/

D *_putenv1(cmd) D *cmd;
{
   if(!DRun){
      return(cmd);
   }
   if(cmd->t!=D_TIPO_CHAR){
      DError("putenv : bad argument");
      return(cmd);
   }
   {
      char *a;
      a=malloc(cmd->n+1);
      strcpy(a,cmd->p.c);
      putenv(a);
   }
   return(cmd);
}

/*C*/

$$=system() c=library
$$    system(cmd)
$$
$$    Submits string "cmd" to the operating system

system(a);

/*C*/

D *_system1(cmd) D *cmd;
{
   if(!DRun){
      return(cmd);
   }
   if(cmd->t!=D_TIPO_CHAR){
      DError("system : bad argument");
      return(cmd);
   }
   int dummy=system(cmd->p.c);
   if(dummy==-1){printf("error 250716C in getwd\n");exit(0);}
   return(cmd);
}  

/*C*/

$$=piperead() c=library
$$    a=piperead(cmd)
$$
$$    Submits string "cmd" to the operating system and return stdout

piperead(cmd);

/*C*/

D *_piperead1(cmd) D *cmd;
{
   D *res;
   int n=0,es,m=1000;
   FILE *fp;
   if(!DRun){
      return(cmd);
   }
   if(cmd->t!=D_TIPO_CHAR){
      DError("piperead : bad argument");
      return(cmd);
   }
   fp=popen(cmd->p.c,"r");
   if(fp==NULL){
      DError("piperead : popen() fails");
      return(cmd);
   }
   res=DCreaChar(m);
   while(1){
      int c;
      c=getc(fp);
      if(c==EOF){
         break;
      }
      if(n>=m){m=m+1000;DAmplia(res,m+1);}
      res->p.c[n]=c;
      n++;
   }
   res->p.c[n]=0;
   res->n=n;
   es=pclose(fp);
   DLibera(cmd);
   if(es!=0){
      DError("piperead : command fails");
   }
   return(res);
}

/*C*/

$$=pipewrite() c=library
$$    pipewrite(cmd,a)
$$
$$    Submits string "cmd" to the operating system and use a as stdin

pipewrite(cmd,a);

/*C*/

D *_pipewrite2(cmd,a) D *cmd,*a;
{
   int i=0,es;
   FILE *fp;
   if(!DRun){
      DLibera(cmd);return(a);
   }
   if(cmd->t!=D_TIPO_CHAR||a->t!=D_TIPO_CHAR){
      DError("pipewrite : bad argument");
      DLibera(cmd);return(a);
   }
   fp=popen(cmd->p.c,"w");
   if(fp==NULL){
      DError("pipewrite : popen() fails");
      DLibera(cmd);return(a);
   }
   for(i=0;i<a->n;i++){
      putc((int)(a->p.c[i]),fp);
   }
   es=pclose(fp);
   if(es!=0){
      DError("pipewrite : command fails");
   }
   DLibera(cmd);return(a);
}

/*C*/

$$=sleep() c=library
$$    s=sleep(t)
$$
$$    Stop proccesing for "t" seconds

sleep(a);

/*C*/

void nada(int signum){}

D *_sleep1(t) D *t;
{
   if(!DRun)return(t);
   t=Real(t);
   if(!DRun){
      DError("sleep : bad argument");
      return(t);
   }
   if(t->n!=1||t->p.r[0]<0){
      DError("sleep : bad argument");
      return(t);
   }
   {
      struct itimerval time;
      time.it_interval.tv_sec=0;
      time.it_interval.tv_usec=0;
      time.it_value.tv_sec=t->p.r[0];
      time.it_value.tv_usec=((int)(t->p.r[0]*1000000))%1000000;
      setitimer(ITIMER_REAL,&time,NULL);
      signal(SIGALRM,nada);
      pause();
   }
   return(t);
}

/*C*/

$$=clock() c=library
$$    t=clock()
$$
$$    Return CPU-time

clock();

/*C*/

D *_clock0()
{
    return(DInt(clock()));
}

/*C*/

$$=time1() c=library
$$    t=time1()
$$
$$    Return time from Jan. 1, 1970

time1(){
   r=_double(time());
   return(r[1]+r[2]/1000);
}

$$=time() c=library
$$    t=time()
$$
$$    Return time from Jan. 1, 1970: t[1]=sec, t[2]=msec.

time();

/*C*/

D *_time0()
{
    D *res;
    struct timeval tp;
    gettimeofday(&tp,0);
    res=DCreaInt(2);
    res->p.i[0]=tp.tv_sec;
    res->p.i[1]=tp.tv_usec/1000;
    return(res);
}

/*C*/

$$=getpid() c=library
$$    t=getpid()
$$
$$    Return process identification

getpid();

/*C*/

D *_getpid0()
{
    D *res;
    res=DCreaInt(1);
    res->p.i[0]=getpid();
    return(res);
}

/*C*/

$$=exit() c=library
$$    exit(i)
$$
$$    exits a program, i is the return code (integer)

exit(i);

/*C*/

D *_exit1(i) D *i;
{
   if(!DRun)return(i);
   i=__int1(i);
   exit(i->p.i[0]);
}

/*C*/
