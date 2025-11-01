# Build global options
##############################################################################

ifeq ($(USE_OPT),)
  USE_OPT = -O2 -ggdb -fomit-frame-pointer -falign-functions=16
endif

ifeq ($(USE_COPT),)
  USE_COPT =
endif

ifeq ($(USE_CPPOPT),)
  USE_CPPOPT = -fno-rtti
endif

ifeq ($(USE_LINK_GC),)
  USE_LINK_GC = yes
endif

ifeq ($(USE_LDOPT),)
  USE_LDOPT =
endif

ifeq ($(USE_LTO),)
  USE_LTO = yes
endif

ifeq ($(USE_VERBOSE_COMPILE),)
  USE_VERBOSE_COMPILE = no
endif

ifeq ($(USE_SMART_BUILD),)
  USE_SMART_BUILD = yes
endif

##############################################################################
# Architecture / project specific options
##############################################################################

USE_PROCESS_STACKSIZE = 0x400
USE_EXCEPTIONS_STACKSIZE = 0x400

USE_FPU = hard
USE_FPU_OPT = -mfloat-abi=$(USE_FPU) -mfpu=fpv4-sp-d16

##############################################################################
# Project, target, sources and paths
##############################################################################

PROJECT = ch
MCU = cortex-m4

CHIBIOS  := ../../chibios2111
CONFDIR  := ./cfg
BUILDDIR := ./build
DEPDIR   := ./.dep

INCDIR   := $(CONFDIR)
CFLAGS  += -I$(CONFDIR)
CPPFLAGS += -I$(CONFDIR)

##############################################################################
# ChibiOS components
##############################################################################

include $(CHIBIOS)/os/license/license.mk
include $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/mk/startup_stm32f4xx.mk
include $(CHIBIOS)/os/hal/hal.mk
include $(CHIBIOS)/os/hal/ports/STM32/STM32F4xx/platform.mk
include $(CHIBIOS)/os/hal/boards/ST_STM32F4_DISCOVERY/board.mk
include $(CHIBIOS)/os/hal/osal/rt-nil/osal.mk
include $(CHIBIOS)/os/rt/rt.mk
include $(CHIBIOS)/os/common/ports/ARMv7-M/compilers/GCC/mk/port.mk
include $(CHIBIOS)/tools/mk/autobuild.mk
include $(CHIBIOS)/os/hal/lib/streams/streams.mk
include $(CHIBIOS)/os/various/shell/shell.mk
include $(CHIBIOS)/os/ex/devices/ST/lis3dsh.mk

##############################################################################
# Sources
##############################################################################

LDSCRIPT = $(STARTUPLD)/STM32F407xG.ld

CSRC = $(ALLCSRC) \
       main.c \
       usbcfg.c \
       shell_manager.c

CPPSRC = $(ALLCPPSRC)
ASMSRC = $(ALLASMSRC)
ASMXSRC = $(ALLXASMSRC)

INCDIR += $(CONFDIR) $(ALLINC)

CWARN = -Wall -Wextra -Wundef -Wstrict-prototypes
CPPWARN = -Wall -Wextra -Wundef

##############################################################################
# User configuration
##############################################################################

UDEFS = -DCHPRINTF_USE_FLOAT=TRUE
UADEFS =
UINCDIR =
ULIBDIR =
ULIBS = -lc -lm -lnosys

##############################################################################
# Enable floating-point printf (chprintf %f support)
##############################################################################

# Engedélyezzük a lebegőpontos printf-et
USE_NANO = yes
LDLIBS += -lc -lm -lnosys -u _printf_float
LDFLAGS += -specs=nano.specs -specs=nosys.specs

##############################################################################
# Common rules (ChibiOS build system)
##############################################################################

RULESPATH = $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/mk
include $(RULESPATH)/arm-none-eabi.mk
include $(RULESPATH)/rules.mk