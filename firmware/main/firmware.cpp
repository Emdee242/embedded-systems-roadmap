#include <stdio.h>
#include "Application.h"
Application MainApplication;
extern "C" void app_main(void)
{
MainApplication.start();
}
