// servo.c
// Desenvolvido para a placa EK-TM4C1294XL

#include <stdint.h>
#include "tm4c1294ncpdt.h"

void SysTick_Wait1us(uint32_t delay);

// PL4 - PWM Servo
#define GPIO_PORTL  (0x0400) //bit 10

void Servo_Init(void)
{
	//1a. Ativar o clock para a porta setando o bit correspondente no registrador RCGCGPIO
	SYSCTL_RCGCGPIO_R = GPIO_PORTL;
	//1b.   após isso verificar no PRGPIO se a porta está pronta para uso.
  while((SYSCTL_PRGPIO_R & GPIO_PORTL) != GPIO_PORTL ){};
	
	// 2. Limpar o AMSEL para desabilitar a analógica
	GPIO_PORTL_AMSEL_R = 0x00;
		
	// 3. Limpar PCTL para selecionar o GPIO
	GPIO_PORTL_PCTL_R = 0x00;

	// 4. DIR para 0 se for entrada, 1 se for saída
		// Configura o PL4 sem perder as outras configurações anteriores |= OR bit a bit
	GPIO_PORTL_DIR_R |= (1<<4); 					//###1 ####
		
	// 5. Limpar os bits AFSEL para 0 para selecionar GPIO sem função alternativa
	GPIO_PORTL_AFSEL_R = 0x00; 
		
	// 6. Setar os bits de DEN para habilitar I/O digital	
	GPIO_PORTL_DEN_R |= (1<<4); 		   	//0001 0000
	
	// 7. Habilitar resistor de pull-up interno, setar PUR para 1		
	// GPIO_PORTL_PUR_R = 0x0F;   //PL0-3	
}

void move_servo(int angulo) {
	//chama o timer PWM
}
