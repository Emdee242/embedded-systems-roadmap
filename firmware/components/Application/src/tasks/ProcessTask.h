#ifndef PROCESSTASK_H
#define PROCESSTASK_H
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
struct ProcessTaskParam{
    QueueHandle_t *processHandle ;
};
void processTaskEntry(void *parameters);
#endif
