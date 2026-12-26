#ifndef _MOTOR_H_
#define _MOTOR_H_

#include <stdint.h>

#define ANGLE_MIN_LIMIT (60)
#define ANGLE_MAX_LIMIT (130)

void Motor_Init(void);
void Car_Forward(uint16_t Speed);
void Car_Backward(uint16_t Speed);
void Car_TurnLeft(uint16_t Speed);
void Car_TurnRight(uint16_t Speed);
void Car_TransLeft(uint16_t Speed);
void Car_TransRight(uint16_t Speed);
void Motor1_SetSpeed(uint8_t Dir, uint16_t Speed);
void Motor2_SetSpeed(uint8_t Dir, uint16_t Speed);
void Motor3_SetSpeed(uint8_t Dir, uint16_t Speed);
void Motor4_SetSpeed(uint8_t Dir, uint16_t Speed);
void Car_Stop(void);
void PWM_SetCompare1(uint16_t Compare);
void steer_by_angle(int16_t angle);
void steer_reset(void);
uint16_t get_steer_angle(void);
#endif
