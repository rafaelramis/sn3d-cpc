/*PMQQG*/
#include "D.h"
/*C*/

#ifdef IRIX
#include "GRAMATICA.IRIX"
#endif

#ifdef Linux
#include <string.h>
int newcaracter();
int yyerror();
D *putbrackets();
#include "GRAMATICA.Linux"
#endif

#ifdef SunOS
#include "GRAMATICA.SunOS"
#endif

#ifdef Solaris
#include "GRAMATICA.Solaris"
#endif

#ifdef AIX
#include "GRAMATICA.AIX"
#endif

/*C*/
