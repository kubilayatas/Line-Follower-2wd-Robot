#include "qtr.h"

extern ADC_HandleTypeDef hadc1;

// DMA tarafından sürekli güncellenen tampon
static volatile uint16_t adc_buffer[QTR_SENSOR_SAYISI];

// Kalibrasyon değerleri (sonra dolacak)
static uint16_t kalibre_min[QTR_SENSOR_SAYISI];
static uint16_t kalibre_max[QTR_SENSOR_SAYISI];

void QTR_Init(void) {
	HAL_ADCEx_Calibration_Start(&hadc1);
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_buffer, QTR_SENSOR_SAYISI);

	// Kalibrasyon dizilerini güvenli varsayılana yerleştir

	for (uint8_t i = 0; i < QTR_SENSOR_SAYISI; i++) {
		kalibre_min[i] = 4095; // çok yüksek başlat ki gerçek min onu yensin
		kalibre_max[i] = 0; // çok düşük başlat ki gerçek max onu yensin
	}
}

uint16_t QTR_HamOku(uint8_t i) {
	if (i >= QTR_SENSOR_SAYISI) return 0;
	return adc_buffer[i];
}

void QTR_Kalibrasyon(void) {
	// 400 örnek topla; her örnek arasında ~10 ms → toplam ~4 saniye
	const uint16_t ORNEK = 400;

	// Yerinde sağa-sola dönerek tüm sensörlerin çizgiyi taraması
	for (uint16_t k = 0; k < ORNEK; k++) {
		// 50 örnekte bir yön değiştir → robot zigzag yapar
		if ((k / 50) % 2 == 0) {
			SolMotor_Set(+250);
			SagMotor_Set(-250);
		}else {
			SolMotor_Set(-250);
			SagMotor_Set(+250);
		}
		// Her sensör için min/max güncelle
		for (uint8_t i = 0; i < QTR_SENSOR_SAYISI; i++) {
			uint16_t v = adc_buffer[i];
			if (v < kalibre_min[i]) kalibre_min[i] = v;
			if (v > kalibre_max[i]) kalibre_max[i] = v;
		}
		HAL_Delay(10);
	}
	SolMotor_Set(0);
	SagMotor_Set(0);
}

uint16_t QTR_KalibreOku(uint8_t i) {
	if (i >= QTR_SENSOR_SAYISI) return 0;
	uint16_t ham = adc_buffer[i];
	uint16_t mn = kalibre_min[i];
	uint16_t mx = kalibre_max[i];

	// Kalibrasyon aralığı çok darsa anlamsız değer üretmesin
	if (mx <= mn + 50) return 0;

	// mn → 0, mx → 1000 doğrusal eşleme
	if (ham <= mn) return 0;
	if (ham >= mx) return 1000;
	return (uint16_t)(((uint32_t)(ham - mn) * 1000) / (mx - mn));
}

static uint16_t son_pozisyon = 3500; // çizgi kayıp olursa son bilinen yön
static uint8_t cizgi_kayip = 0;

uint16_t QTR_PozisyonOku(void) {
	uint32_t toplam_agirlikli = 0;
	uint32_t toplam_deger = 0;
	uint8_t cizgide_sensor = 0;

	for (uint8_t i = 0; i < QTR_SENSOR_SAYISI; i++) {
		uint16_t v = QTR_KalibreOku(i);

		// Gürültü eşiği — çok düşük değerleri yok say
		if (v > 200) {
			cizgide_sensor++;
		}
		// Çok düşükleri formüle dahil etme ama tamamen sıfırlama
		if (v < 50) v = 0;
		toplam_agirlikli += (uint32_t)i * 1000 * v;
		toplam_deger += v;

	}
	if (toplam_deger == 0 || cizgide_sensor == 0) {
		// Hiçbir sensör çizgi görmüyor → çizgi kayıp
		cizgi_kayip = 1;
		return son_pozisyon; // son yönü hatırla

	}
	cizgi_kayip = 0;
	son_pozisyon = (uint16_t)(toplam_agirlikli / toplam_deger);
	return son_pozisyon;
}

uint8_t QTR_CizgiKayip(void) {
	return cizgi_kayip;
}
