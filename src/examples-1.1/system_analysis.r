$==============================================================================
$$=system_analysis()
$$   entry system_analysis()
$$ 
$$   Integrity test and statistics of a r94 installation
entry system_analysis()
{
   p("   r94 system analysis");
   p("   -------------------");
   p("");
   multi=get_multi();
   p("");
   used_space(multi);
   p("");
   paths=load_database(multi);
   p("");
   check_r94dir(multi,paths);
   p("");
   check_all(paths); 
   p("");
}
$==============================================================================
$--Get path to system either from command line or from unix variable MULTI
local get_multi()
{
   if(#Arguments==2) {
      multi=Arguments#2;
      putenv("MULTI=":multi);
   }
   else {
      multi     = getenv("MULTI");
   }
   if(#multi==0){
      error("ERROR : environment variable MULTI not defined");
      exit(0);
   }
   p("   MULTI    = ":multi);
   return(multi);
}
$==============================================================================
$--Get used space
local used_space(multi)
{
   size=separa(piperead("du -s ":multi),"\t ")#1;
   p("   DISK     = ":size:" KBYTES");
}
$==============================================================================
$--Summary of database. Return a list of paths to installed modules
local load_database(multi)
{
$--Get database
   file        = multi:"/.s96_base";
   p("   DATABASE = ":file);
   base        = carga(file);
   all         = separa(base,"\n");
   aliased     = all[pos(regex("^alias:",all))];
   installed   = all[pos(!regex("^alias:",all))];
   p("   INSTALLED MODULES = ":encode("%g",#installed));
   p("   ALIASED MODULES   = ":encode("%g",#aliased));
   p("   TOTAL ENTRIES     = ":encode("%g",#all));
   installed_paths    = get_paths(installed);
   all_paths          = get_paths(all);
$--check that each path occurs once as an installed
   for(i=1;i<=#all;i=i+1){
      path     = separa(all#i,":")#2;
      name     = separa(all#i,":")#3;
      n        = sum(_lexeq(path,installed_paths));
      if(n==0){
         p("   ERROR: no installed path for aliased module");
         p("      MODULE : ":name);
         p("      PATH   : ":path);
      }
      if(n>1){
         p("   ERROR: the same path shared between several modules");
         p("      MODULE : ":name);
         p("      PATH   : ":path);
      }
   }
$--sustitude environment variables to get true paths to installed modules
   paths       = [];
   for(i=1;i<=#installed_paths;i=i+1){
      paths   <- cut_last(piperead("echo ":installed_paths#i));
   }
   return(paths);
}
$==============================================================================
$--Get paths of a list of entries
local get_paths(list)
{
   res=[];
   for(i=1;i<=#list;i=i+1) res <- separa(list#i,":")#2;
   return(res);
}
$==============================================================================
$--Check directories
local check_all(paths)
{
   out=[];
   total=0:0:0;
   for(i=1;i<=#paths;i=i+1){
      res = check(paths#i);
      total = total+res;
      if(res[1]){
         out<-encode("%8g",res[2]):encode("%8g",res[3]):"   ":paths#i;
      }
   }
   p("");
   p(encode("   %g",total[1]):" MODULES WITH SOURCE CODE");
   p("");
   p("   files":"   lines":"   directory");
   p(out);
   p("");
   p(encode("%8g",total[2]):encode("%8g",total[3]):"   ":"TOTAL");
}
$==============================================================================
$--Check directory and return number of modules with source code, 
$--source code files, and source lines
local check(path)
{
   if(!?stat(path)){
      p("   ERROR : ":path:" does not exist");
   }
   else{
      isdir=int(stat(path)#1/32384)%2==0;
      if(!isdir){
         p("   ERROR : ":path:" is not a directory");
      }
      else{
         chdir(path);
         files    = directory(".");
         source   = files[pos(regex("[.]r$",files))];
         if(#source){
            lib   = sum(regex("^lib.a$",files))+
                    sum(regex("^lib.so$",files));
            if(lib==0){
               p("   ERROR : ":path:" not compiled");
            }
            nm=1;
            nf=#source;
            nl=0;
            for(i=1;i<=#source;i=i+1){
               nl=nl+sum(carga(source#i)=="\n");
            }
            return(nm:nf:nl);
         }
      }
   }
   return(0:0:0);
}
$==============================================================================
$--Check installation directory
local check_r94dir(multi,paths)
{
   mount      = directory(multi:"/r94");
   mount      = mount[pos(!regex("^[.]",mount))];
   for(i=1;i<=#mount;i=i+1){
      dir     = multi:"/r94/":(mount#i);
      if(sum(_lexeq(dir,paths))==0){
          p("   ERROR: ":dir:" is not declared as module");
      }
   }
}
$==============================================================================
