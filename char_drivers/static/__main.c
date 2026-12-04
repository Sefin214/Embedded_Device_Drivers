#include <ddverify/ddverify.h>
#include "cdriver.c"

int main()
{
   _ddv_module_init = cdriver_init;
   _ddv_module_exit = cdriver_exit;
   call_ddv();

   return 0;
}
