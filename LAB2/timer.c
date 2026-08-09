// timer.c
// Desenvolvido para a placa EK-TM4C1294XL

#include <stdint.h>
#include "tm4c1294ncpdt.h"


void mudaAngulo(uint16_t);

// --- Variáveis de Controle ---
int direcaoScan = 1;                // 1 = subindo o ângulo, -1 = descendo
int anguloScan = 0;                 // Ângulo atual do servo (0 a 180)
volatile uint32_t sysClock = 80000000; // Clock do sistema em 80 MHz
volatile uint16_t contadorPwm = 0;
volatile uint16_t ticksPwm = 20;


// Gera interrupção a cada 25us
void Timer2A_Init(void)
{
	SYSCTL_RCGCTIMER_R |= (1 << 2);       // Liga o clock do Timer 2
	while(!(SYSCTL_PRTIMER_R & 0x04)) { } // Espera o Timer 2 ligar
	TIMER2_CTL_R = 0x00;
	TIMER2_CFG_R = 0x00;
	TIMER2_TAMR_R = 0x02;                 // Modo Periódico
	TIMER2_TAILR_R = 2000 - 1;            // Estoura a cada 2000 ciclos 
	TIMER2_TAPR_R = 0x00;                 // Sem prescale
	TIMER2_ICR_R = 0x01;                  // Limpa flags de interrupção
	TIMER2_IMR_R = 0x01;                  // Habilita interrupção de timeout Timer A
	NVIC_PRI5_R = (NVIC_PRI5_R & 0x1FFFFFFF) | (4U << 29);
	NVIC_EN0_R = 1 << 23;                 
	TIMER2_CTL_R = 0x01;                  // Liga o Timer 2A
}


// Gera interrupção a cada 500ms
void Timer0A_Init(void)
{
	SYSCTL_RCGCTIMER_R |= (1 << 0);       // Liga o clock do Timer 0
	while(!(SYSCTL_PRTIMER_R & (1 << 0))); // Espera o Timer 0 ligar
	TIMER0_CTL_R &= ~0x01;                
	TIMER0_CFG_R = 0x00;                  
	TIMER0_TAMR_R = 0x02;                 // Modo Periódico
	TIMER0_TAILR_R = sysClock / 2;        //0.5 segundos
	TIMER0_TAPR_R = 0;                    // Sem prescaler
	TIMER0_ICR_R = 0x100;                 // Limpa flags
	TIMER0_IMR_R |= 0x01;                 // Habilita interrupção por timeout
	NVIC_PRI4_R = (NVIC_PRI4_R & 0x00FFFFFF) | (4U << 29);
	NVIC_EN0_R |= (1 << 19);              
	TIMER0_CTL_R |= 0x01;                 // Liga o Timer 0A
}


void altera_angulo(uint32_t angulo)
{
	ticksPwm = 20 + ((angulo * 80) / 180); // Mapeia proporcionalmente a largura do pulso
}

// Liga/Desliga o Timer 0
void enable_timer0(int flag)
{
	if (flag == 0x00)
		TIMER0_CTL_R &= ~0x01; // Para o Timer
	else
		TIMER0_CTL_R |= 0x01;  // Retoma o Timer
}


// Muda o ângulo a cada 500ms
void Timer0A_Handler(void)
{
	TIMER0_ICR_R = 0x01;            // Limpa interrupção
	anguloScan += 20 * direcaoScan; 

	if(anguloScan >= 180) { anguloScan = 180; direcaoScan = -1; }
	if(anguloScan <= 0)   { anguloScan = 0;   direcaoScan = 1;  }

	altera_angulo(anguloScan);
	mudaAngulo(anguloScan);
}


// modula o sinal PWM por software a cada 25us
void Timer2A_Handler(void)
{
	TIMER2_ICR_R = 0x01;      // Limpa flag de interrupção
	contadorPwm++;            // Incrementa a base de tempo

	if(contadorPwm == 1)
		GPIO_PORTL_DATA_R |= 0x10;  // Começo do período: Pino PL4 em HIGH

	if(contadorPwm >= ticksPwm)
		GPIO_PORTL_DATA_R &= ~0x10; // Deu o tempo do pulso: Pino PL4 em LOW

	if(contadorPwm >= 800)
		contadorPwm = 0;            // Fim do período (800 * 25us = 20ms), reseta a onda
}


// --- Configuração Geral do Hardware ---
void Timer_Init(void)
{
	SYSCTL_RCGCGPIO_R |= (1 << 10);        // Liga o clock do Port L
	while(!(SYSCTL_PRGPIO_R & (1 << 10))); // Espera o Port L ligar

	GPIO_PORTL_DIR_R |= 0x10;         // PL4 como Saída
	GPIO_PORTL_DEN_R |= 0x10;         // PL4 como Digital Habilitado
	GPIO_PORTL_AFSEL_R &= ~0x10;      // Desativa função alternativa (GPIO puro)
	GPIO_PORTL_AMSEL_R &= ~0x10;      // Desativa modo analógico
	GPIO_PORTL_PCTL_R &= ~0x000F0000; // Limpa mapeamento do pino PL4

	Timer0A_Init(); // Inicializa o temporizador de 500ms
	Timer2A_Init(); // Inicializa o gerador de PWM de 20ms
}
