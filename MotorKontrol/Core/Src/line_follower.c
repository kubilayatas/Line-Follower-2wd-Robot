#include "line_follower.h"
#include "qtr.h"
#include "motor.h"

// Bang-bang parametreleri — kolay ayar için tepede
#define BB_TABAN_HIZ 600 // ortadayken iki motor da bu hız
#define BB_DONUS_HIZ 350 // dönüşte yavaşlayan motorun hızı
#define BB_ORTA_MIN 2500 // bu aralık "ortada" sayılır
#define BB_ORTA_MAX 4500

#define PID_SET_VALUE 3500

void LF_BangBang_Adim(void) {
	if (QTR_CizgiKayip()) {
		// Çizgi kayıp — arama davranışı: son bilinen yöne yavaşça dön
		uint16_t pos = QTR_PozisyonOku(); // saklanan son pozisyon
		if (pos < 3500) {
			Motor_Sol(-200);
			Motor_Sag(+200);
		}
		else {
			Motor_Sol(+200);
			Motor_Sag(-200);
		}
		return;
	}

	uint16_t pos = QTR_PozisyonOku();
	if (pos < BB_ORTA_MIN) {
		// Çizgi sol tarafta → sola dön
		Motor_Sol(BB_DONUS_HIZ);
		Motor_Sag(BB_TABAN_HIZ);
	}
	else if (pos > BB_ORTA_MAX) {
		// Çizgi sağ tarafta → sağa dön
		Motor_Sol(BB_TABAN_HIZ);
		Motor_Sag(BB_DONUS_HIZ);
	}
	else {
		// Çizgi ortada → düz git
		Motor_Sol(BB_TABAN_HIZ);
		Motor_Sag(BB_TABAN_HIZ);
	}
}

// PID parametreleri — bu değerler tuning ile bulunur

static float Kp = 0.20f;
static float Ki = 0.0005f;
static float Kd = 3.0f;

#define PID_TABAN_HIZ 550 // düz parkur hızı
#define PID_MAX_HIZ 999

// PID iç durumu
static int32_t son_hata = 0;
static int32_t integral = 0;

#define INTEGRAL_SINIR 20000 // anti-windup

void LF_PID_Reset(void) {
	son_hata = 0;
	integral = 0;
}

void LF_PID_Adim(void) {
	if (QTR_CizgiKayip()) {
		// Bang-bang ile aynı arama davranışı
		uint16_t pos = QTR_PozisyonOku();
		if (pos < 3500) {
			Motor_Sol(-250);
			Motor_Sag(+250);
		}
		else{
			Motor_Sol(+250);
			Motor_Sag(-250);
		}
		LF_PID_Reset();
		return;
	}

	// 1) Hata hesabı
	int32_t pos = (int32_t)QTR_PozisyonOku();
	int32_t hata = pos - PID_SET_VALUE;

	// 2) Integral biriktir (anti-windup ile sınırla)
	integral += hata;
	if (integral > INTEGRAL_SINIR) integral = INTEGRAL_SINIR;
	if (integral < -INTEGRAL_SINIR) integral = -INTEGRAL_SINIR;

	// 3) Türev = hata değişim hızı
	int32_t turev = hata - son_hata;
	son_hata = hata;

	// 4) PID çıktısı
	float duzeltme_f = Kp * (float)hata + Ki * (float)integral + Kd * (float)turev;

	int32_t duzeltme = (int32_t)duzeltme_f;

	// 5) Motor hızlarına uygula
	int32_t sol = PID_TABAN_HIZ + duzeltme;
	int32_t sag = PID_TABAN_HIZ - duzeltme;

	// 6) Sınırla (-999..+999)
	if (sol > PID_MAX_HIZ) sol = PID_MAX_HIZ;
	if (sol < -PID_MAX_HIZ) sol = -PID_MAX_HIZ;
	if (sag > PID_MAX_HIZ) sag = PID_MAX_HIZ;
	if (sag < -PID_MAX_HIZ) sag = -PID_MAX_HIZ;

	Motor_Sol((int16_t)sol);
	Motor_Sag((int16_t)sag);
}
