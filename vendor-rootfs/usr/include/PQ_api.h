// SPDX-License-Identifier: MediaTekProprietary

#ifndef __PQ_API_H__
#define __PQ_API_H__

int enablePQ(int enable, int LCMIndex=0);
int setPQMode(int mode, int step, int LCMIndex=0);
int getPQMode(int LCMIndex=0);

int enableColor(int enable, int LCMIndex=0);
int getColorState(int LCMIndex=0);
int setColorTransform(float matrix[4][4], int LCMIndex=0);
int setColorMatrix3x3(int matrix[3][3], int step, int LCMIndex=0);
int setColorRegion(int split_en, int startX, int startY, int endX, int endY, int LCMIndex=0);

int enableSharpness(int enable, int LCMIndex=0);
int setSharpnessIndex(int level, int LCMIndex=0);
int getSharpnessIndex(int LCMIndex=0);
int getSharpnessIndexRange(int LCMIndex=0);

int enableDynamicSharpness(int enable, int LCMIndex=0);
int getDynamicSharpnessEnabled(int LCMIndex=0);

int enableDynamicContrast(int enable, int LCMIndex=0);
int setDynamicContrastIndex(int index, int LCMIndex=0);
int getDynamicContrastIndex(int LCMIndex=0);
int getDynamicContrastIndexRange(int LCMIndex=0);

int setContrastIndex(int index, int LCMIndex=0);
int getContrastIndex(int LCMIndex=0);
int getContrastIndexRange(int LCMIndex=0);

int setSaturationIndex(int index, int LCMIndex=0);
int getSaturationIndex(int LCMIndex=0);
int getSaturationIndexRange(int LCMIndex=0);

int setBrightnessIndex(int index, int LCMIndex=0);
int getBrightnessIndex(int LCMIndex=0);
int getBrightnessIndexRange(int LCMIndex=0);

int enableBlueLight(bool enable, int step, int LCMIndex=0);
int getBlueLightEnabled(int LCMIndex=0);
int setBlueLightStrength(int strength, int step, int LCMIndex=0);
int getBlueLightStrength(int LCMIndex=0);

int enableChameleon(bool enable, int step, int LCMIndex=0);
int getChameleonEnabled(int LCMIndex=0);
int setChameleonStrength(int strength, int step, int LCMIndex=0);
int getChameleonStrength(int LCMIndex=0);
int getChameleonStrengthRange(int LCMIndex=0);

int enableGamma(int enable, int LCMIndex=0);
int setGammaIndex(int index, int step, int LCMIndex=0);
int getGammaIndex(int LCMIndex=0);
int getGammaState(int LCMIndex=0);
int getGammaIndexRange(int LCMIndex=0);

int enableCABC(int enable, int LCMIndex=0);
int getSmartBacklightStrength(int *level, int LCMIndex=0);
int setSmartBacklightStrength(int level, int LCMIndex=0);
int getSmartBacklightLevels(int *preLevel, int *postLevel, int LCMIndex=0);

int set_MASC_parameters(int intercept, int tone_threshold, int LCMIndex=0);
int save_MASC_file(char user_paths[128], int LCMIndex = 0);

int setRGBGain(int r_gain, int g_gain, int b_gain, int step, int LCMIndex=0);

#endif
