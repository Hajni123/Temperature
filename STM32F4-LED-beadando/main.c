#include "ch.h"
#include "hal.h"
#include "shell_manager.h"
#include <math.h>
#include <stdlib.h>

#define CHPRINTF_USE_FLOAT TRUE
#include "chprintf.h"

static const ADCConversionGroup adcgrpcfg = {
  .circular     = false,
  .num_channels = 1,
  .end_cb       = NULL,
  .error_cb     = NULL,
  .cr1          = 0,
  .cr2          = ADC_CR2_SWSTART,
  .smpr1        = (ADC_SAMPLE_480 << 18),
  .smpr2        = 0,
  .sqr1         = ADC_SQR1_NUM_CH(1),
  .sqr2         = 0,
  .sqr3         = ADC_SQR3_SQ1_N(ADC_CHANNEL_SENSOR)
};

static adcsample_t sampleBuffer[1];



static float limit_normal = 55.0f;   // normál zóna felső határa
static float limit_hot = 65.0f;      // forró zóna határa


static bool measure_enabled = true;  // alapból be van kapcsolva


static mutex_t usb_mutex;


void cmd_setlimits(BaseSequentialStream *chp, int argc, char *argv[]) {
  if (argc != 2) {
    chprintf(chp, "Homerseklet hatar: setlimits <normal> <hot>\r\n");
    return;
  }

  limit_normal = atof(argv[0]);
  limit_hot = atof(argv[1]);

  chprintf(chp, " hatarok beallitva:\r\n");
  chprintf(chp, "  Normal hatar: %.1f C\r\n", limit_normal);
  chprintf(chp, "  Meleg hatar : %.1f C\r\n", limit_hot);
}



void cmd_avg(BaseSequentialStream *chp, int argc, char *argv[]) {
  if (argc != 1) {
    chprintf(chp, "Atlag: avg <mintaszam>\r\n");
    return;
  }

  int n = atoi(argv[0]);
  if (n <= 0 || n > 100) {
    chprintf(chp, "A mintaszam 1 és 100 között legyen!\r\n");
    return;
  }

  float sum = 0.0f;
  for (int i = 0; i < n; i++) {
    adcConvert(&ADCD1, &adcgrpcfg, sampleBuffer, 1);
    adcsample_t raw = sampleBuffer[0];
    float Vsense = (3.3f * raw) / 4095.0f;
    float temperature = ((Vsense - 0.76f) / 0.0025f) + 25.0f;
    sum += temperature;
    chThdSleepMilliseconds(200);
  }

  float avg = sum / n;
  chprintf(chp, "%d minta atlaga: %.2f C\r\n", n, avg);
}



void cmd_on(BaseSequentialStream *chp, int argc, char *argv[]) {
  (void)argc; (void)argv;
  measure_enabled = true;
  chprintf(chp, "Folyamatos meres bekapcsolva.\r\n");
}

void cmd_off(BaseSequentialStream *chp, int argc, char *argv[]) {
  (void)argc; (void)argv;
  measure_enabled = false;
  chprintf(chp, "Folyamatos meres kikapcsolva.\r\n");
}



static THD_WORKING_AREA(waTempThd, 384);
static THD_FUNCTION(TempThd, arg) {
  (void)arg;
  chRegSetThreadName("TempThd");

  float temperature = 0.0f;
  static float prev_temperature = 0.0f;

  while (true) {
    //ADC mérés
    adcConvert(&ADCD1, &adcgrpcfg, sampleBuffer, 1);
    adcsample_t raw = sampleBuffer[0];

//hőmérséklet számítás
    float Vsense = (3.3f * raw) / 4095.0f;
    temperature = ((Vsense - 0.76f) / 0.0025f) + 25.0f;

    //kiírás
    if (measure_enabled) {
      BaseSequentialStream *chp = (BaseSequentialStream *) smShellGetHandler(SHELL_INTERFACE_CDC);
      if (chp) {
        chMtxLock(&usb_mutex);
        chprintf(chp, "Raw ADC: %u\r\n", raw);
        chprintf(chp, "Internal Temp: %.2f C\r\n", temperature);
        chMtxUnlock(&usb_mutex);
      }
    }


    if (fabsf(temperature - prev_temperature) >= 1.0f) {
      palSetPad(GPIOD, GPIOD_LED4);
      chThdSleepMilliseconds(100);
      palClearPad(GPIOD, GPIOD_LED4);
      prev_temperature = temperature;
    }


    if (temperature < limit_normal) {
      palSetPad(GPIOD, GPIOD_LED6);
      palClearPad(GPIOD, GPIOD_LED3);
      palClearPad(GPIOD, GPIOD_LED5);
    }
    else if (temperature < limit_hot) {
      palSetPad(GPIOD, GPIOD_LED3);
      palClearPad(GPIOD, GPIOD_LED6);
      palClearPad(GPIOD, GPIOD_LED5);
    }
    else {
      palSetPad(GPIOD, GPIOD_LED5);
      palClearPad(GPIOD, GPIOD_LED3);
      palClearPad(GPIOD, GPIOD_LED6);
    }

    chThdSleepMilliseconds(2500);
  }
}


int main(void) {
  halInit();
  chSysInit();

  chMtxObjectInit(&usb_mutex);

  smShellInitInterface(SHELL_INTERFACE_CDC);
  chThdSleepMilliseconds(2500);

  rccEnableADC1(TRUE);
  adcStart(&ADCD1, NULL);
  adcSTM32EnableTSVREFE();

  chThdCreateStatic(waTempThd, sizeof(waTempThd), NORMALPRIO + 1, TempThd, NULL);

  while (true) {
    smShellKeepAlive(SHELL_INTERFACE_CDC);
    chThdSleepMilliseconds(2000);
  }
}
