#ifndef MOTOR_H
#define MOTOR_H

#include "main.h"

#define SOL_IN1_PORT GPIOB
#define SOL_IN1_PIN GPIO_PIN_12
#define SOL_IN2_PORT GPIOB
#define SOL_IN2_PIN GPIO_PIN_13
#define SAG_IN1_PORT GPIOB
#define SAG_IN1_PIN GPIO_PIN_14
#define SAG_IN2_PORT GPIOB
#define SAG_IN2_PIN GPIO_PIN_15

#define Motor_Port GPIOB

#define MAX_HIZ 999 // ARR degeri

void Motor_Init(void);

void Motor_Ileri(uint16_t hiz);
void Motor_Geri(uint16_t hiz);
void Motor_Sag(uint16_t hiz);
void Motor_Sol(uint16_t hiz);
void Motor_Dur(void);

#endif
