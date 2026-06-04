#ifndef LINE_FOLLOWER_H
#define LINE_FOLLOWER_H

#include "main.h"

// Bang-bang kontrol — bir döngü adımı
void LF_BangBang_Adim(void);

// PID kontrol — bir döngü adımı (sonraki aşama)
void LF_PID_Adim(void);
void LF_PID_Reset(void);

#endif
