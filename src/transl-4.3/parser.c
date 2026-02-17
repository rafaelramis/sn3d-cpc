/*PMQQG*/
#include "D.h"
/*C*/
#include <stdio.h>
#include <string.h>
#include <memory.h>

extern D *parser_result;
extern D *string_temp;
static char *source_code;
static int source_nc;
static int source_nl;
static int source_lim;

int yyparse();

D *_parser1(a)
D *a;
{
   if(!DRun)return(a);
   if(a->t!=D_TIPO_CHAR){
      DError("_parser1 : argumento invalido");
      return(a);
   }
   source_code=a->p.c;
   source_nc=0;
   source_nl=0;
   source_lim=a->n;
   yyparse();
   if(!DRun){
      return(a);
   }
   else{
      DLibera(a);
      return(parser_result);
   }
}

D *putbrackets(a)
D *a;
{
   D *res;
   res=DCreaChar(a->n+2);
   strcpy(res->p.c,"<");
   strcat(res->p.c,a->p.c);
   strcat(res->p.c,">");
   DLibera(a);
   return(res);
}

int yywrap()
{
   return(1);
}

int yyerror(s)
char *s;
{
   char msg[256];
   sprintf(msg,"_parser1 : %s at line %d",s,source_nl+1);
   DError(msg);
}

int newcaracter()
{
   static int nc=0;
   int c;
   if(nc){
      c=nc;
      if(c=='\n')nc=0;
      else       nc='\n';
   }
   else {
      c=(int)source_code[source_nc++];
      if(c=='$'){
         while(1){
            c=(int)source_code[source_nc++];
            if(c==0)break;
            if(c=='\n')break;
         }
         source_nl++;
      }
      else if(c=='\n'){
         source_nl++;
      }
      else if(c=='"'){
         int first,size; 
         first=source_nc-1; 
         while(1){
            c=(int)source_code[source_nc++];
            if(c==0){
                source_nc--;
                break;
            }
            if(c=='\n')source_nl++;
            if(c=='"') break;
            if(c=='\\'){
               c=(int)source_code[source_nc++];
               if(c==0)break;
               if(c=='\n')source_nl++;
            }
         }
         size=source_nc-first;
         string_temp=DCreaChar(size);
         memcpy(string_temp->p.c,source_code+first,size);     
         nc='1';
         c='$';
      }
      else if(c=='/'&&source_lim-source_nc>=4){
         if(memcmp(source_code+source_nc,"*C*/",4)==0){
            int first,size; 
            first=source_nc-1; 
            while(1){
               c=(int)source_code[source_nc++];
               if(c==0){
                   source_nc--;
                   break;
               }
               if(c=='\n')source_nl++;
               if(c=='/'&&source_lim-source_nc>=4){
                  if(memcmp(source_code+source_nc,"*C*/",4)==0){
                     source_nc+=5;
                     break;
                  }
               }
            }
            source_nl++;
            size=source_nc-first;
            string_temp=DCreaChar(size);
            memcpy(string_temp->p.c,source_code+first,size);     
            nc='2';
            c='$';
         }
      }
      else if(c==';'){
         nc='3';
         c='$';
      }
   }

/*
   if(c==0)         printf("[EOF]\n");
   else if(c=='\n') printf("[\\n]\n");
   else             printf("[%c]\n",c);
*/

   if(c==0)c=EOF;         
   return(c);
}
/*C*/
