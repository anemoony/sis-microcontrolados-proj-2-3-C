// timer.c
// Desenvolvido para a placa EK-TM4C1294XL

#include <stdint.h>
#include "tm4c1294ncpdt.h"
#include <stdbool.h>

//O modo periódico é muito parecido com o one-shot.

//• A única diferença é que o timer não para
//depois de chegar a 0! Quando ele chega a 0, ele
//reinicia com o valor carregado no GPTMTnILR.
//• Para configurar o timer no modo periódico, mudar
//o passo 4 do modo one-shot:
//o Configurar o campo TnMR para 0x2 no registrador
//GPTMTnMR (Timer n Mode Register)

volatile uint32_t sysClock = 80000000; // Clock do sistema em 80 MHz
volatile bool flag_ler_adc_200ms = false;
volatile bool flag_uart_1s = false;


// Gera interrupção a cada 500ms
void Timer0A_Init(void)
{
	SYSCTL_RCGCTIMER_R |= (1 << 0);       // Liga o clock do Timer 0
	while(!(SYSCTL_PRTIMER_R & (1 << 0))); // Espera o Timer 0 ligar
	TIMER0_CTL_R &= ~0x01;                
	TIMER0_CFG_R = 0x00;                  
	TIMER0_TAMR_R = 0x02;                 // Modo Periódico
	TIMER0_TAILR_R = (uint32_t)(sysClock/5) - 1;        //0.2 segundos
	TIMER0_TAPR_R = 0;                    // Sem prescaler
	TIMER0_ICR_R = 0x01;                 // Limpa flags
	TIMER0_IMR_R |= 0x01;                 // Habilita interrupção por timeout
	NVIC_PRI4_R = (NVIC_PRI4_R & 0x00FFFFFF) | (4U << 29);
	NVIC_EN0_R |= (1 << 19);              
	TIMER0_CTL_R |= 0x01;                 // Liga o Timer 0A
}

// Liga/Desliga o Timer 0
void enable_timer0(int flag)
{
	if (flag == 0x00)
		TIMER0_CTL_R &= ~0x01; // Para o Timer
	else
		TIMER0_CTL_R |= 0x01;  // Retoma o Timer
}


void Timer0A_Handler(void)
{
	static uint8_t contador_1s = 0;

    // 1. Limpa a flag de interrupção 
    TIMER0_ICR_R = 0x01;            
    
    // 2. Dispara a flag de 200ms para a main ler o ADC e mover o motor
    flag_ler_adc_200ms = true;

    // 3. Gerador da base de tempo de 1 segundo:
    // Como a função roda a cada 200ms, se ela rodar 5 vezes terá passado exatamente 1s (5 * 200ms = 1000ms)
    contador_1s++;
    if (contador_1s >= 5)
    {
        flag_uart_1s = true;  // Dispara a flag para a main printar no terminal
        contador_1s = 0;      // Reseta o contador
    }
}

