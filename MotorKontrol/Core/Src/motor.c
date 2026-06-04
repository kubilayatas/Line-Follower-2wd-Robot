#include "motor.h"
#include <stdlib.h>

extern TIM_HandleTypeDef htim1;

static uint16_t hiz_sinirla(uint16_t h) {
	return (h > MAX_HIZ) ? MAX_HIZ : h;
}

void Motor_Init(void) {
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1); // ENA - sol
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2); // ENB - sağ
	Motor_Dur();
}

static void SolHiz(uint16_t h) {
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, hiz_sinirla(h));
}

static void SagHiz(uint16_t h) {
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, hiz_sinirla(h));
}

void Motor_Ileri(uint16_t hiz) {
	// Sol motor: IN1=1, IN2=0 → ileri
	HAL_GPIO_WritePin(Motor_Port, SOL_IN1_PIN, 1);
	HAL_GPIO_WritePin(Motor_Port, SOL_IN2_PIN, 0);
	// Sag motor: ayni sekilde
	HAL_GPIO_WritePin(Motor_Port, SAG_IN1_PIN, 1);
	HAL_GPIO_WritePin(Motor_Port, SAG_IN2_PIN, 0);
	SolHiz(hiz);
	SagHiz(hiz);
}

void Motor_Geri(uint16_t hiz) {
	// Sol motor: IN1=0, IN2=1 → geri
	HAL_GPIO_WritePin(Motor_Port, SOL_IN1_PIN, 0);
	HAL_GPIO_WritePin(Motor_Port, SOL_IN2_PIN, 1);
	// Sag motor: ayni sekilde
	HAL_GPIO_WritePin(Motor_Port, SAG_IN1_PIN, 0);
	HAL_GPIO_WritePin(Motor_Port, SAG_IN2_PIN, 1);
	SolHiz(hiz);
	SagHiz(hiz);
}

void Motor_Sag(uint16_t hiz) {
	// Sol motor: IN1=1, IN2=0 → ileri
	HAL_GPIO_WritePin(Motor_Port, SOL_IN1_PIN, 1);
	HAL_GPIO_WritePin(Motor_Port, SOL_IN2_PIN, 0);
	// Sag motor: IN1=0, IN2=0 → sabit
	HAL_GPIO_WritePin(Motor_Port, SAG_IN1_PIN, 0);
	HAL_GPIO_WritePin(Motor_Port, SAG_IN2_PIN, 0);
	SolHiz(hiz);
	SagHiz(hiz);
}

void Motor_Sol(uint16_t hiz) {
	// Sol motor: IN1=0, IN2=0 → sabit
	HAL_GPIO_WritePin(Motor_Port, SOL_IN1_PIN, 0);
	HAL_GPIO_WritePin(Motor_Port, SOL_IN2_PIN, 0);
	// Sag motor: IN1=1, IN2=0 → ileri
	HAL_GPIO_WritePin(Motor_Port, SAG_IN1_PIN, 1);
	HAL_GPIO_WritePin(Motor_Port, SAG_IN2_PIN, 0);
	SolHiz(hiz);
	SagHiz(hiz);
}

void Motor_Dur(void) {
	// Sol motor: IN1=0, IN2=0 → sabit
	HAL_GPIO_WritePin(Motor_Port, SOL_IN1_PIN, 0);
	HAL_GPIO_WritePin(Motor_Port, SOL_IN2_PIN, 0);
	// Sag motor: IN1=0, IN2=0 → sabit
	HAL_GPIO_WritePin(Motor_Port, SAG_IN1_PIN, 0);
	HAL_GPIO_WritePin(Motor_Port, SAG_IN2_PIN, 0);
}
