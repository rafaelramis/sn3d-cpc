$$=error() c=library
$$    error(msg)
$$
$$    This routine generates a error condition. msg is a string value that
$$    will be displayed at stderr

error(a);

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

$$=clear_error() c=library
$$     c=clear_error()
$$
$$     This routine clear error condition , if any. returns 1 if there was
$$     no error condition, or 0 if there was (old value of DRun).

clear_error();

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

$$=exec() c=library
$$    r=exec(f,a)
$$
$$    Executes function "f" with argument list "a", returns the result of
$$    the execution.

exec(a,b);

/*C*/

D *_exec2(a,b) D *a, *b;
{
   return(DExec(a,b));
}

/*C*/
