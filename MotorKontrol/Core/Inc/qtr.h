#ifndef QTR_H
#define QTR_H

#include "main.h"

#define QTR_SENSOR_SAYISI 8

void QTR_Init(void);

// Ham 12-bit ADC değeri (0..4095) — kalibre edilmemiş
uint16_t QTR_HamOku(uint8_t i);

// 0..1000 arası kalibre edilmiş değer (siyah = ~1000, beyaz = ~0)
uint16_t QTR_KalibreOku(uint8_t i);

void QTR_Kalibrasyon(void);

// Çizgi pozisyonu: 0..(QTR_SENSOR_SAYISI-1)*1000 arası.
// 8 sensörde tam orta = 3500. Çizgi yok ise son geçerli pozisyonu döner.
uint16_t QTR_PozisyonOku(void);

// Çizgiyi tamamen kaybettik mi? (tüm sensörler beyaz görüyor)
uint8_t QTR_CizgiKayip(void);

#endif
