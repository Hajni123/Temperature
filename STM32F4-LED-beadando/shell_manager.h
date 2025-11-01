#ifndef SHELL_MANAGER_H_
#define SHELL_MANAGER_H_


#include "ch.h"
#include "hal.h"
#include "usbcfg.h"
#include "shell.h"


#define SHELL_WA_SIZE  THD_WORKING_AREA_SIZE(2048)


typedef enum {
  SHELL_INTERFACE_UART,
  SHELL_INTERFACE_CDC
} ShellInterface;


extern thread_t *shelltp;


BaseSequentialStream* smShellGetHandler(ShellInterface interface);
void smShellInitInterface(ShellInterface interface);
void smShellKeepAlive(ShellInterface interface);
void smShellExit(eventid_t id);


void cmd_echo(BaseSequentialStream *chp, int argc, char *argv[]);
void cmd_smile(BaseSequentialStream *chp, int argc, char *argv[]);
void cmd_setlimits(BaseSequentialStream *chp, int argc, char *argv[]);
void cmd_avg(BaseSequentialStream *chp, int argc, char *argv[]);
void cmd_on(BaseSequentialStream *chp, int argc, char *argv[]);
void cmd_off(BaseSequentialStream *chp, int argc, char *argv[]);


extern const ShellCommand commands[];

#endif
